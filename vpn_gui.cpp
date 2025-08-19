#include "vpn_gui.h"
#include "vpn_client.h"
#include "vpn_config.h"
#include "logger.h"

// Dear ImGui includes
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

// GLFW and OpenGL includes
#include <GLFW/glfw3.h>
#include <GL/gl3w.h>

#include <iostream>
#include <sstream>
#include <iomanip>
#include <chrono>
#include <algorithm>

// Global application instance
std::unique_ptr<VPNGuiApp> g_vpnApp;

// GLFW Error Callback
static void glfw_error_callback(int error, const char* description) {
    Logger::getInstance().error(VPNError::SYSTEM_ERROR, 
        "GLFW Error " + std::to_string(error) + ": " + description);
}

VPNGuiApp::VPNGuiApp() 
    : m_window(nullptr)
    , m_imguiContext(nullptr)
    , m_shouldClose(false)
    , m_connectionStatus(ConnectionStatus::DISCONNECTED)
    , m_selectedServerIndex(0)
    , m_autoReconnect(true)
    , m_startMinimized(false)
    , m_enableNotifications(true)
    , m_vpnThreadRunning(false)
    , m_autoScrollLog(true)
    , m_showConfigWindow(false)
    , m_showLogWindow(true)
    , m_showAboutWindow(false)
    , m_showStatsWindow(true)
    , m_serverPort(8080)
    , m_encryptionType(0)
    , m_enableLogging(true)
    , m_logLevel(static_cast<int>(LogLevel::INFO))
    , m_statsUpdateTimer(0.0f) {
    
    // Initialize configuration strings
    strcpy_s(m_serverAddress, sizeof(m_serverAddress), "127.0.0.1");
    strcpy_s(m_username, sizeof(m_username), "user");
    strcpy_s(m_password, sizeof(m_password), "");
    
    // Initialize default stats
    m_currentStats = {};
    
    LoadServerList();
    LoadConfiguration();
}

VPNGuiApp::~VPNGuiApp() {
    Shutdown();
}

bool VPNGuiApp::Initialize() {
    // Setup GLFW
    glfwSetErrorCallback(glfw_error_callback);
    if (!glfwInit()) {
        Logger::getInstance().error(VPNError::SYSTEM_ERROR, "Failed to initialize GLFW");
        return false;
    }

    // GL 3.0 + GLSL 130
    const char* glsl_version = "#version 130";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);

    // Create window
    m_window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_TITLE, nullptr, nullptr);
    if (m_window == nullptr) {
        Logger::getInstance().error(VPNError::SYSTEM_ERROR, "Failed to create GLFW window");
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(m_window);
    glfwSwapInterval(1); // Enable vsync

    // Initialize OpenGL loader
    if (gl3wInit() != 0) {
        Logger::getInstance().error(VPNError::SYSTEM_ERROR, "Failed to initialize OpenGL loader");
        return false;
    }

    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    m_imguiContext = ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;

    // Setup Dear ImGui style
    SetupImGuiStyle();

    // Setup Platform/Renderer backends
    ImGui_ImplGlfw_InitForOpenGL(m_window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);

    Logger::getInstance().info(VPNError::NONE, "GUI initialized successfully");
    return true;
}

void VPNGuiApp::Run() {
    while (!glfwWindowShouldClose(m_window) && !m_shouldClose) {
        glfwPollEvents();

        // Start the Dear ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // Update statistics timer
        ImGuiIO& io = ImGui::GetIO();
        m_statsUpdateTimer += io.DeltaTime;
        if (m_statsUpdateTimer >= STATS_UPDATE_INTERVAL) {
            m_statsUpdateTimer = 0.0f;
            // Update connection time if connected
            if (m_connectionStatus == ConnectionStatus::CONNECTED) {
                std::lock_guard<std::mutex> lock(m_statsMutex);
                m_currentStats.connectionTime++;
            }
        }

        // Render GUI
        RenderMainWindow();

        // Rendering
        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(m_window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(0.45f, 0.55f, 0.60f, 1.00f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        // Update and Render additional Platform Windows
        if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable) {
            GLFWwindow* backup_current_context = glfwGetCurrentContext();
            ImGui::UpdatePlatformWindows();
            ImGui::RenderPlatformWindowsDefault();
            glfwMakeContextCurrent(backup_current_context);
        }

        glfwSwapBuffers(m_window);
    }
}

void VPNGuiApp::Shutdown() {
    // Stop VPN client if running
    StopVPNClient();

    // Cleanup ImGui
    if (m_imguiContext) {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext(m_imguiContext);
        m_imguiContext = nullptr;
    }

    // Cleanup GLFW
    if (m_window) {
        glfwDestroyWindow(m_window);
        m_window = nullptr;
    }
    glfwTerminate();

    Logger::getInstance().info(VPNError::NONE, "GUI shutdown completed");
}

void VPNGuiApp::RenderMainWindow() {
    // Create main dockspace
    ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->Pos);
    ImGui::SetNextWindowSize(viewport->Size);
    ImGui::SetNextWindowViewport(viewport->ID);
    
    ImGuiWindowFlags window_flags = ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_NoDocking;
    window_flags |= ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse;
    window_flags |= ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove;
    window_flags |= ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus;

    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
    
    ImGui::Begin("DockSpace", nullptr, window_flags);
    ImGui::PopStyleVar(3);

    // Create dockspace
    ImGuiID dockspace_id = ImGui::GetID("MainDockSpace");
    ImGui::DockSpace(dockspace_id, ImVec2(0.0f, 0.0f), ImGuiDockNodeFlags_None);

    // Render menu bar
    RenderMenuBar();

    ImGui::End();

    // Render individual panels
    RenderConnectionPanel();
    if (m_showStatsWindow) RenderStatisticsPanel();
    if (m_showLogWindow) RenderLogPanel();
    if (m_showConfigWindow) RenderConfigurationPanel();
    
    // Render status bar
    RenderStatusBar();

    // Show about window if requested
    if (m_showAboutWindow) {
        ImGui::Begin("About VPN Client", &m_showAboutWindow);
        ImGui::Text("Modern VPN Client v1.0");
        ImGui::Text("Built with Dear ImGui and C++17");
        ImGui::Separator();
        ImGui::Text("Features:");
        ImGui::BulletText("Secure VPN connections");
        ImGui::BulletText("Multiple encryption algorithms");
        ImGui::BulletText("Real-time statistics");
        ImGui::BulletText("Comprehensive logging");
        ImGui::End();
    }
}

void VPNGuiApp::RenderMenuBar() {
    if (ImGui::BeginMenuBar()) {
        if (ImGui::BeginMenu("File")) {
            if (ImGui::MenuItem("Load Config")) {
                LoadConfiguration();
            }
            if (ImGui::MenuItem("Save Config")) {
                SaveConfiguration();
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Exit")) {
                m_shouldClose = true;
            }
            ImGui::EndMenu();
        }
        
        if (ImGui::BeginMenu("View")) {
            ImGui::MenuItem("Connection Panel", nullptr, nullptr, false); // Always visible
            ImGui::MenuItem("Statistics", nullptr, &m_showStatsWindow);
            ImGui::MenuItem("Logs", nullptr, &m_showLogWindow);
            ImGui::MenuItem("Configuration", nullptr, &m_showConfigWindow);
            ImGui::EndMenu();
        }
        
        if (ImGui::BeginMenu("Help")) {
            if (ImGui::MenuItem("About")) {
                m_showAboutWindow = true;
            }
            ImGui::EndMenu();
        }
        
        ImGui::EndMenuBar();
    }
}

void VPNGuiApp::RenderConnectionPanel() {
    ImGui::Begin("VPN Connection");
    
    // Connection status indicator
    ImVec4 statusColor = GetStatusColor(m_connectionStatus);
    ImGui::PushStyleColor(ImGuiCol_Text, statusColor);
    ImGui::Text("Status: %s", GetStatusText(m_connectionStatus));
    ImGui::PopStyleColor();
    
    ImGui::Separator();
    
    // Server selection
    if (ImGui::BeginCombo("Server", m_serverList.empty() ? "No servers" : m_serverList[m_selectedServerIndex].name.c_str())) {
        for (int i = 0; i < m_serverList.size(); i++) {
            bool isSelected = (m_selectedServerIndex == i);
            if (ImGui::Selectable(m_serverList[i].name.c_str(), isSelected)) {
                OnServerSelected(i);
            }
            if (isSelected) {
                ImGui::SetItemDefaultFocus();
            }
        }
        ImGui::EndCombo();
    }
    
    // Connection buttons
    ImGui::Spacing();
    bool isConnected = (m_connectionStatus == ConnectionStatus::CONNECTED);
    bool isConnecting = (m_connectionStatus == ConnectionStatus::CONNECTING || 
                        m_connectionStatus == ConnectionStatus::RECONNECTING);
    
    if (!isConnected && !isConnecting) {
        if (GuiUtils::ButtonWithIcon("Connect")) {
            OnConnectButtonClicked();
        }
    } else if (isConnected) {
        if (GuiUtils::ButtonWithIcon("Disconnect")) {
            OnDisconnectButtonClicked();
        }
    } else {
        ImGui::PushStyleVar(ImGuiStyleVar_Alpha, 0.6f);
        GuiUtils::ButtonWithIcon("Connecting...", false);
        ImGui::PopStyleVar();
    }
    
    ImGui::SameLine();
    if (GuiUtils::ButtonWithIcon("Reconnect", isConnected)) {
        ReconnectVPN();
    }
    
    // Quick settings
    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Text("Quick Settings:");
    ImGui::Checkbox("Auto-reconnect", &m_autoReconnect);
    ImGui::Checkbox("Enable notifications", &m_enableNotifications);
    
    ImGui::End();
}

void VPNGuiApp::RenderStatisticsPanel() {
    ImGui::Begin("Statistics", &m_showStatsWindow);
    
    std::lock_guard<std::mutex> lock(m_statsMutex);
    
    // Connection info
    ImGui::Text("Server: %s:%d", m_currentStats.serverIP.c_str(), m_currentStats.serverPort);
    ImGui::Text("Encryption: %s", m_currentStats.encryptionType.c_str());
    ImGui::Text("Connection Time: %s", FormatTime(m_currentStats.connectionTime).c_str());
    ImGui::Text("Latency: %.1f ms", m_currentStats.latency);
    
    ImGui::Separator();
    
    // Data transfer
    ImGui::Text("Data Received: %s", FormatBytes(m_currentStats.bytesReceived).c_str());
    ImGui::Text("Data Sent: %s", FormatBytes(m_currentStats.bytesSent).c_str());
    ImGui::Text("Packets Received: %u", m_currentStats.packetsReceived);
    ImGui::Text("Packets Sent: %u", m_currentStats.packetsSent);
    
    // Progress bars for visual representation
    ImGui::Spacing();
    float receivedMB = m_currentStats.bytesReceived / (1024.0f * 1024.0f);
    float sentMB = m_currentStats.bytesSent / (1024.0f * 1024.0f);
    
    GuiUtils::ProgressBarWithText(std::min(receivedMB / 100.0f, 1.0f), 
        ("RX: " + FormatBytes(m_currentStats.bytesReceived)).c_str());
    GuiUtils::ProgressBarWithText(std::min(sentMB / 100.0f, 1.0f), 
        ("TX: " + FormatBytes(m_currentStats.bytesSent)).c_str());
    
    ImGui::End();
}

void VPNGuiApp::RenderLogPanel() {
    ImGui::Begin("Logs", &m_showLogWindow);
    
    // Log controls
    if (ImGui::Button("Clear")) {
        std::lock_guard<std::mutex> lock(m_logMutex);
        m_logEntries.clear();
    }
    ImGui::SameLine();
    ImGui::Checkbox("Auto-scroll", &m_autoScrollLog);
    
    ImGui::Separator();
    
    // Log display
    ImGui::BeginChild("LogScrolling", ImVec2(0, 0), false, ImGuiWindowFlags_HorizontalScrollbar);
    
    {
        std::lock_guard<std::mutex> lock(m_logMutex);
        for (const auto& entry : m_logEntries) {
            ImVec4 color = ImVec4(1.0f, 1.0f, 1.0f, 1.0f); // Default white
            switch (entry.level) {
                case LogLevel::ERROR_LEVEL:
                case LogLevel::FATAL:
                    color = ImVec4(1.0f, 0.4f, 0.4f, 1.0f); // Red
                    break;
                case LogLevel::WARN:
                    color = ImVec4(1.0f, 1.0f, 0.4f, 1.0f); // Yellow
                    break;
                case LogLevel::INFO:
                    color = ImVec4(0.4f, 1.0f, 0.4f, 1.0f); // Green
                    break;
                case LogLevel::DEBUG:
                    color = ImVec4(0.7f, 0.7f, 0.7f, 1.0f); // Gray
                    break;
            }
            
            ImGui::PushStyleColor(ImGuiCol_Text, color);
            ImGui::TextWrapped("[%s] %s", entry.timestamp.c_str(), entry.message.c_str());
            ImGui::PopStyleColor();
        }
    }
    
    if (m_autoScrollLog && ImGui::GetScrollY() >= ImGui::GetScrollMaxY()) {
        ImGui::SetScrollHereY(1.0f);
    }
    
    ImGui::EndChild();
    ImGui::End();
}

void VPNGuiApp::RenderConfigurationPanel() {
    ImGui::Begin("Configuration", &m_showConfigWindow);
    
    if (ImGui::CollapsingHeader("Server Settings", ImGuiTreeNodeFlags_DefaultOpen)) {
        ImGui::InputText("Server Address", m_serverAddress, sizeof(m_serverAddress));
        ImGui::InputInt("Port", &m_serverPort);
        
        const char* encryptionTypes[] = { "XOR", "Simple AES" };
        ImGui::Combo("Encryption", &m_encryptionType, encryptionTypes, IM_ARRAYSIZE(encryptionTypes));
    }
    
    if (ImGui::CollapsingHeader("Authentication")) {
        ImGui::InputText("Username", m_username, sizeof(m_username));
        ImGui::InputText("Password", m_password, sizeof(m_password), ImGuiInputTextFlags_Password);
    }
    
    if (ImGui::CollapsingHeader("Logging")) {
        ImGui::Checkbox("Enable Logging", &m_enableLogging);
        
        const char* logLevels[] = { "TRACE", "DEBUG", "INFO", "WARN", "ERROR", "FATAL" };
        ImGui::Combo("Log Level", &m_logLevel, logLevels, IM_ARRAYSIZE(logLevels));
    }
    
    ImGui::Spacing();
    ImGui::Separator();
    
    if (ImGui::Button("Apply")) {
        OnConfigurationChanged();
    }
    ImGui::SameLine();
    if (ImGui::Button("Reset to Defaults")) {
        ResetToDefaults();
    }
    
    ImGui::End();
}

void VPNGuiApp::RenderStatusBar() {
    ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(ImVec2(viewport->Pos.x, viewport->Pos.y + viewport->Size.y - 25));
    ImGui::SetNextWindowSize(ImVec2(viewport->Size.x, 25));
    
    ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | 
                                   ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings;
    
    ImGui::Begin("StatusBar", nullptr, window_flags);
    
    // Status text
    ImGui::Text("VPN Client Ready");
    
    // Right-aligned elements
    ImGui::SameLine(ImGui::GetWindowWidth() - 200);
    if (m_connectionStatus == ConnectionStatus::CONNECTED) {
        ImGui::Text("Connected to %s", m_currentStats.serverIP.c_str());
    } else {
        ImGui::Text("Disconnected");
    }
    
    ImGui::End();
}

// Implementation continues in next part due to length...