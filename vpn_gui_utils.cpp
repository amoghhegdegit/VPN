#include "vpn_gui.h"
#include "logger.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <chrono>
#include <thread>

// Continuation of VPNGuiApp implementation

void VPNGuiApp::SetupImGuiStyle() {
    ImGuiStyle& style = ImGui::GetStyle();
    
    // Modern dark theme
    ImGui::StyleColorsDark();
    
    // Customize colors
    ImVec4* colors = style.Colors;
    colors[ImGuiCol_WindowBg] = ImVec4(0.10f, 0.10f, 0.10f, 1.00f);
    colors[ImGuiCol_ChildBg] = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
    colors[ImGuiCol_PopupBg] = ImVec4(0.19f, 0.19f, 0.19f, 0.92f);
    colors[ImGuiCol_Border] = ImVec4(0.19f, 0.19f, 0.19f, 0.29f);
    colors[ImGuiCol_BorderShadow] = ImVec4(0.00f, 0.00f, 0.00f, 0.24f);
    colors[ImGuiCol_FrameBg] = ImVec4(0.05f, 0.05f, 0.05f, 0.54f);
    colors[ImGuiCol_FrameBgHovered] = ImVec4(0.19f, 0.19f, 0.19f, 0.54f);
    colors[ImGuiCol_FrameBgActive] = ImVec4(0.20f, 0.22f, 0.23f, 1.00f);
    colors[ImGuiCol_TitleBg] = ImVec4(0.00f, 0.00f, 0.00f, 1.00f);
    colors[ImGuiCol_TitleBgActive] = ImVec4(0.06f, 0.06f, 0.06f, 1.00f);
    colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.00f, 0.00f, 0.00f, 1.00f);
    colors[ImGuiCol_MenuBarBg] = ImVec4(0.14f, 0.14f, 0.14f, 1.00f);
    colors[ImGuiCol_ScrollbarBg] = ImVec4(0.05f, 0.05f, 0.05f, 0.54f);
    colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.34f, 0.34f, 0.34f, 0.54f);
    colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.40f, 0.40f, 0.40f, 0.54f);
    colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.56f, 0.56f, 0.56f, 0.54f);
    colors[ImGuiCol_CheckMark] = ImVec4(0.33f, 0.67f, 0.86f, 1.00f);
    colors[ImGuiCol_SliderGrab] = ImVec4(0.34f, 0.34f, 0.34f, 0.54f);
    colors[ImGuiCol_SliderGrabActive] = ImVec4(0.56f, 0.56f, 0.56f, 0.54f);
    colors[ImGuiCol_Button] = ImVec4(0.05f, 0.05f, 0.05f, 0.54f);
    colors[ImGuiCol_ButtonHovered] = ImVec4(0.19f, 0.19f, 0.19f, 0.54f);
    colors[ImGuiCol_ButtonActive] = ImVec4(0.20f, 0.22f, 0.23f, 1.00f);
    colors[ImGuiCol_Header] = ImVec4(0.00f, 0.00f, 0.00f, 0.52f);
    colors[ImGuiCol_HeaderHovered] = ImVec4(0.00f, 0.00f, 0.00f, 0.36f);
    colors[ImGuiCol_HeaderActive] = ImVec4(0.20f, 0.22f, 0.23f, 0.33f);
    colors[ImGuiCol_Separator] = ImVec4(0.28f, 0.28f, 0.28f, 0.29f);
    colors[ImGuiCol_SeparatorHovered] = ImVec4(0.44f, 0.44f, 0.44f, 0.29f);
    colors[ImGuiCol_SeparatorActive] = ImVec4(0.40f, 0.44f, 0.47f, 1.00f);
    colors[ImGuiCol_ResizeGrip] = ImVec4(0.28f, 0.28f, 0.28f, 0.29f);
    colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.44f, 0.44f, 0.44f, 0.29f);
    colors[ImGuiCol_ResizeGripActive] = ImVec4(0.40f, 0.44f, 0.47f, 1.00f);
    colors[ImGuiCol_Tab] = ImVec4(0.00f, 0.00f, 0.00f, 0.52f);
    colors[ImGuiCol_TabHovered] = ImVec4(0.14f, 0.14f, 0.14f, 1.00f);
    colors[ImGuiCol_TabActive] = ImVec4(0.20f, 0.20f, 0.20f, 0.36f);
    colors[ImGuiCol_TabUnfocused] = ImVec4(0.00f, 0.00f, 0.00f, 0.52f);
    colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.14f, 0.14f, 0.14f, 1.00f);
    colors[ImGuiCol_DockingPreview] = ImVec4(0.33f, 0.67f, 0.86f, 1.00f);
    colors[ImGuiCol_DockingEmptyBg] = ImVec4(1.00f, 0.00f, 0.00f, 1.00f);
    colors[ImGuiCol_PlotLines] = ImVec4(1.00f, 0.00f, 1.00f, 1.00f);
    colors[ImGuiCol_PlotLinesHovered] = ImVec4(1.00f, 0.43f, 0.35f, 1.00f);
    colors[ImGuiCol_PlotHistogram] = ImVec4(0.90f, 0.70f, 0.00f, 1.00f);
    colors[ImGuiCol_PlotHistogramHovered] = ImVec4(1.00f, 0.60f, 0.00f, 1.00f);
    colors[ImGuiCol_TextSelectedBg] = ImVec4(0.20f, 0.22f, 0.23f, 1.00f);
    colors[ImGuiCol_DragDropTarget] = ImVec4(0.33f, 0.67f, 0.86f, 1.00f);
    colors[ImGuiCol_NavHighlight] = ImVec4(1.00f, 0.00f, 0.00f, 1.00f);
    colors[ImGuiCol_NavWindowingHighlight] = ImVec4(1.00f, 0.00f, 0.00f, 0.70f);
    colors[ImGuiCol_NavWindowingDimBg] = ImVec4(1.00f, 0.00f, 0.00f, 0.20f);
    colors[ImGuiCol_ModalWindowDimBg] = ImVec4(1.00f, 0.00f, 0.00f, 0.35f);
    
    // Style settings
    style.WindowPadding = ImVec2(8.00f, 8.00f);
    style.FramePadding = ImVec2(5.00f, 2.00f);
    style.CellPadding = ImVec2(6.00f, 6.00f);
    style.ItemSpacing = ImVec2(6.00f, 6.00f);
    style.ItemInnerSpacing = ImVec2(6.00f, 6.00f);
    style.TouchExtraPadding = ImVec2(0.00f, 0.00f);
    style.IndentSpacing = 25;
    style.ScrollbarSize = 15;
    style.GrabMinSize = 10;
    style.WindowBorderSize = 1;
    style.ChildBorderSize = 1;
    style.PopupBorderSize = 1;
    style.FrameBorderSize = 1;
    style.TabBorderSize = 1;
    style.WindowRounding = 7;
    style.ChildRounding = 4;
    style.FrameRounding = 3;
    style.PopupRounding = 4;
    style.ScrollbarRounding = 9;
    style.GrabRounding = 3;
    style.LogSliderDeadzone = 4;
    style.TabRounding = 4;
}

void VPNGuiApp::OnConnectButtonClicked() {
    if (m_connectionStatus != ConnectionStatus::DISCONNECTED) {
        return;
    }
    
    Logger::getInstance().info(VPNError::NONE, "Attempting to connect to VPN server");
    
    // Update status
    m_connectionStatus = ConnectionStatus::CONNECTING;
    
    // Start VPN client in separate thread
    StartVPNClient();
}

void VPNGuiApp::OnDisconnectButtonClicked() {
    if (m_connectionStatus != ConnectionStatus::CONNECTED) {
        return;
    }
    
    Logger::getInstance().info(VPNError::NONE, "Disconnecting from VPN server");
    
    // Update status
    m_connectionStatus = ConnectionStatus::DISCONNECTING;
    
    // Stop VPN client
    StopVPNClient();
    
    // Reset stats
    {
        std::lock_guard<std::mutex> lock(m_statsMutex);
        m_currentStats = {};
    }
    
    m_connectionStatus = ConnectionStatus::DISCONNECTED;
}

void VPNGuiApp::OnServerSelected(int index) {
    if (index >= 0 && index < m_serverList.size()) {
        m_selectedServerIndex = index;
        const auto& server = m_serverList[index];
        
        // Update server settings
        strcpy_s(m_serverAddress, sizeof(m_serverAddress), server.address.c_str());
        m_serverPort = server.port;
        
        Logger::getInstance().info(VPNError::NONE, 
            "Selected server: " + server.name + " (" + server.address + ":" + std::to_string(server.port) + ")");
    }
}

void VPNGuiApp::OnConfigurationChanged() {
    Logger::getInstance().info(VPNError::NONE, "Configuration updated");
    
    // Apply configuration changes
    SaveConfiguration();
    
    // If connected, may need to reconnect for some settings
    if (m_connectionStatus == ConnectionStatus::CONNECTED) {
        // Show notification that reconnection may be needed
        AddLogEntry(LogLevel::WARN, "Some configuration changes may require reconnection");
    }
}

void VPNGuiApp::StartVPNClient() {
    if (m_vpnThreadRunning) {
        return;
    }
    
    m_vpnThreadRunning = true;
    
    // Start VPN client thread
    m_vpnThread = std::thread([this]() {
        try {
            // Create VPN client configuration
            VPNConfig config;
            config.serverAddress = m_serverAddress;
            config.serverPort = m_serverPort;
            config.encryptionType = (m_encryptionType == 0) ? "XOR" : "AES";
            config.username = m_username;
            config.password = m_password;
            
            // Create and start VPN client
            VPNClient client(config);
            
            // Update connection status
            m_connectionStatus = ConnectionStatus::CONNECTED;
            
            // Update stats
            {
                std::lock_guard<std::mutex> lock(m_statsMutex);
                m_currentStats.serverIP = m_serverAddress;
                m_currentStats.serverPort = m_serverPort;
                m_currentStats.encryptionType = config.encryptionType;
                m_currentStats.connectionTime = 0;
            }
            
            AddLogEntry(LogLevel::INFO, "Connected to VPN server successfully");
            
            // Main client loop
            while (m_vpnThreadRunning && m_connectionStatus == ConnectionStatus::CONNECTED) {
                // Simulate VPN client operations
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
                
                // Update statistics (simulated)
                {
                    std::lock_guard<std::mutex> lock(m_statsMutex);
                    m_currentStats.bytesReceived += 1024; // Simulated
                    m_currentStats.bytesSent += 512;      // Simulated
                    m_currentStats.packetsReceived++;
                    m_currentStats.packetsSent++;
                    m_currentStats.latency = 25.0f + (rand() % 20); // Simulated latency
                }
            }
            
        } catch (const std::exception& e) {
            AddLogEntry(LogLevel::ERROR_LEVEL, "VPN connection failed: " + std::string(e.what()));
            m_connectionStatus = ConnectionStatus::DISCONNECTED;
        }
        
        m_vpnThreadRunning = false;
    });
}

void VPNGuiApp::StopVPNClient() {
    if (!m_vpnThreadRunning) {
        return;
    }
    
    m_vpnThreadRunning = false;
    
    if (m_vpnThread.joinable()) {
        m_vpnThread.join();
    }
    
    AddLogEntry(LogLevel::INFO, "VPN client stopped");
}

void VPNGuiApp::ReconnectVPN() {
    if (m_connectionStatus == ConnectionStatus::CONNECTED) {
        OnDisconnectButtonClicked();
        
        // Wait a moment before reconnecting
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        
        OnConnectButtonClicked();
    }
}

void VPNGuiApp::LoadServerList() {
    // Load default server list
    m_serverList.clear();
    
    ServerInfo localServer;
    localServer.name = "Local Test Server";
    localServer.address = "127.0.0.1";
    localServer.port = 8080;
    localServer.location = "Local";
    m_serverList.push_back(localServer);
    
    ServerInfo demoServer;
    demoServer.name = "Demo Server";
    demoServer.address = "demo.vpn.com";
    demoServer.port = 443;
    demoServer.location = "US East";
    m_serverList.push_back(demoServer);
    
    Logger::getInstance().info(VPNError::NONE, "Loaded " + std::to_string(m_serverList.size()) + " servers");
}

void VPNGuiApp::LoadConfiguration() {
    std::ifstream configFile("vpn_gui_config.ini");
    if (!configFile.is_open()) {
        Logger::getInstance().warn(VPNError::CONFIG_ERROR, "Could not load configuration file, using defaults");
        return;
    }
    
    std::string line;
    while (std::getline(configFile, line)) {
        if (line.empty() || line[0] == '#') continue;
        
        size_t pos = line.find('=');
        if (pos != std::string::npos) {
            std::string key = line.substr(0, pos);
            std::string value = line.substr(pos + 1);
            
            if (key == "server_address") {
                strcpy_s(m_serverAddress, sizeof(m_serverAddress), value.c_str());
            } else if (key == "server_port") {
                m_serverPort = std::stoi(value);
            } else if (key == "username") {
                strcpy_s(m_username, sizeof(m_username), value.c_str());
            } else if (key == "auto_reconnect") {
                m_autoReconnect = (value == "true");
            } else if (key == "enable_notifications") {
                m_enableNotifications = (value == "true");
            } else if (key == "encryption_type") {
                m_encryptionType = std::stoi(value);
            } else if (key == "log_level") {
                m_logLevel = std::stoi(value);
            }
        }
    }
    
    configFile.close();
    Logger::getInstance().info(VPNError::NONE, "Configuration loaded successfully");
}

void VPNGuiApp::SaveConfiguration() {
    std::ofstream configFile("vpn_gui_config.ini");
    if (!configFile.is_open()) {
        Logger::getInstance().error(VPNError::CONFIG_ERROR, "Could not save configuration file");
        return;
    }
    
    configFile << "# VPN GUI Configuration\n";
    configFile << "server_address=" << m_serverAddress << "\n";
    configFile << "server_port=" << m_serverPort << "\n";
    configFile << "username=" << m_username << "\n";
    configFile << "auto_reconnect=" << (m_autoReconnect ? "true" : "false") << "\n";
    configFile << "enable_notifications=" << (m_enableNotifications ? "true" : "false") << "\n";
    configFile << "encryption_type=" << m_encryptionType << "\n";
    configFile << "log_level=" << m_logLevel << "\n";
    
    configFile.close();
    Logger::getInstance().info(VPNError::NONE, "Configuration saved successfully");
}

void VPNGuiApp::ResetToDefaults() {
    strcpy_s(m_serverAddress, sizeof(m_serverAddress), "127.0.0.1");
    m_serverPort = 8080;
    strcpy_s(m_username, sizeof(m_username), "user");
    strcpy_s(m_password, sizeof(m_password), "");
    m_autoReconnect = true;
    m_enableNotifications = true;
    m_encryptionType = 0;
    m_logLevel = static_cast<int>(LogLevel::INFO);
    
    Logger::getInstance().info(VPNError::NONE, "Configuration reset to defaults");
}

void VPNGuiApp::AddLogEntry(LogLevel level, const std::string& message) {
    std::lock_guard<std::mutex> lock(m_logMutex);
    
    LogEntry entry;
    entry.level = level;
    entry.message = message;
    
    // Format timestamp
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()) % 1000;
    
    std::stringstream ss;
    ss << std::put_time(std::localtime(&time_t), "%H:%M:%S");
    ss << '.' << std::setfill('0') << std::setw(3) << ms.count();
    entry.timestamp = ss.str();
    
    m_logEntries.push_back(entry);
    
    // Limit log entries to prevent memory issues
    if (m_logEntries.size() > MAX_LOG_ENTRIES) {
        m_logEntries.erase(m_logEntries.begin());
    }
}

ImVec4 VPNGuiApp::GetStatusColor(ConnectionStatus status) {
    switch (status) {
        case ConnectionStatus::CONNECTED:
            return ImVec4(0.0f, 1.0f, 0.0f, 1.0f); // Green
        case ConnectionStatus::CONNECTING:
        case ConnectionStatus::RECONNECTING:
            return ImVec4(1.0f, 1.0f, 0.0f, 1.0f); // Yellow
        case ConnectionStatus::DISCONNECTING:
            return ImVec4(1.0f, 0.5f, 0.0f, 1.0f); // Orange
        case ConnectionStatus::DISCONNECTED:
        default:
            return ImVec4(1.0f, 0.0f, 0.0f, 1.0f); // Red
    }
}

const char* VPNGuiApp::GetStatusText(ConnectionStatus status) {
    switch (status) {
        case ConnectionStatus::CONNECTED: return "Connected";
        case ConnectionStatus::CONNECTING: return "Connecting...";
        case ConnectionStatus::RECONNECTING: return "Reconnecting...";
        case ConnectionStatus::DISCONNECTING: return "Disconnecting...";
        case ConnectionStatus::DISCONNECTED:
        default: return "Disconnected";
    }
}

std::string VPNGuiApp::FormatBytes(uint64_t bytes) {
    const char* units[] = { "B", "KB", "MB", "GB", "TB" };
    int unit = 0;
    double size = static_cast<double>(bytes);
    
    while (size >= 1024.0 && unit < 4) {
        size /= 1024.0;
        unit++;
    }
    
    std::stringstream ss;
    ss << std::fixed << std::setprecision(2) << size << " " << units[unit];
    return ss.str();
}

std::string VPNGuiApp::FormatTime(uint32_t seconds) {
    uint32_t hours = seconds / 3600;
    uint32_t minutes = (seconds % 3600) / 60;
    uint32_t secs = seconds % 60;
    
    std::stringstream ss;
    ss << std::setfill('0') << std::setw(2) << hours << ":"
       << std::setfill('0') << std::setw(2) << minutes << ":"
       << std::setfill('0') << std::setw(2) << secs;
    return ss.str();
}

// GUI Utility functions
namespace GuiUtils {
    bool ButtonWithIcon(const char* label, bool enabled) {
        if (!enabled) {
            ImGui::PushStyleVar(ImGuiStyleVar_Alpha, 0.6f);
        }
        
        bool result = enabled ? ImGui::Button(label) : false;
        
        if (!enabled) {
            ImGui::PopStyleVar();
        }
        
        return result;
    }
    
    void ProgressBarWithText(float fraction, const char* text) {
        ImGui::ProgressBar(fraction, ImVec2(-1, 0), text);
    }
    
    void HelpMarker(const char* desc) {
        ImGui::TextDisabled("(?)");
        if (ImGui::IsItemHovered()) {
            ImGui::BeginTooltip();
            ImGui::PushTextWrapPos(ImGui::GetFontSize() * 35.0f);
            ImGui::TextUnformatted(desc);
            ImGui::PopTextWrapPos();
            ImGui::EndTooltip();
        }
    }
}

// Main application entry point
int main(int argc, char* argv[]) {
    // Initialize logger
    Logger::getInstance().info(VPNError::NONE, "Starting VPN GUI Application");
    
    // Create and initialize application
    g_vpnApp = std::make_unique<VPNGuiApp>();
    
    if (!g_vpnApp->Initialize()) {
        Logger::getInstance().error(VPNError::SYSTEM_ERROR, "Failed to initialize GUI application");
        return -1;
    }
    
    // Run main loop
    g_vpnApp->Run();
    
    // Cleanup
    g_vpnApp->Shutdown();
    g_vpnApp.reset();
    
    Logger::getInstance().info(VPNError::NONE, "VPN GUI Application terminated");
    return 0;
}