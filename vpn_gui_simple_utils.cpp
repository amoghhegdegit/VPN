#include "vpn_gui_simple.h"
#include "vpn_client.h"
#include "logger.h"

#ifdef _WIN32

#include <fstream>
#include <sstream>
#include <iomanip>
#include <chrono>
#include <thread>
#include <algorithm>

// Continuation of SimpleVPNGui implementation

LRESULT CALLBACK SimpleVPNGui::ConfigDialogProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    SimpleVPNGui* pThis = nullptr;
    
    if (uMsg == WM_INITDIALOG) {
        pThis = reinterpret_cast<SimpleVPNGui*>(lParam);
        SetWindowLongPtr(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pThis));
        
        // Create configuration controls
        pThis->m_hConfigDialog = hwnd;
        
        // Server address
        CreateWindow(L"STATIC", L"Server Address:", 
            WS_VISIBLE | WS_CHILD | SS_LEFT,
            10, 10, 100, 20, hwnd, nullptr, pThis->m_hInstance, nullptr);
        
        pThis->m_hServerEdit = CreateWindow(L"EDIT", nullptr,
            WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
            120, 8, 150, 24, hwnd, (HMENU)ID_SERVER_EDIT, pThis->m_hInstance, nullptr);
        
        // Port
        CreateWindow(L"STATIC", L"Port:", 
            WS_VISIBLE | WS_CHILD | SS_LEFT,
            10, 40, 100, 20, hwnd, nullptr, pThis->m_hInstance, nullptr);
        
        pThis->m_hPortEdit = CreateWindow(L"EDIT", nullptr,
            WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL | ES_NUMBER,
            120, 38, 150, 24, hwnd, (HMENU)ID_PORT_EDIT, pThis->m_hInstance, nullptr);
        
        // Username
        CreateWindow(L"STATIC", L"Username:", 
            WS_VISIBLE | WS_CHILD | SS_LEFT,
            10, 70, 100, 20, hwnd, nullptr, pThis->m_hInstance, nullptr);
        
        pThis->m_hUsernameEdit = CreateWindow(L"EDIT", nullptr,
            WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
            120, 68, 150, 24, hwnd, (HMENU)ID_USERNAME_EDIT, pThis->m_hInstance, nullptr);
        
        // Password
        CreateWindow(L"STATIC", L"Password:", 
            WS_VISIBLE | WS_CHILD | SS_LEFT,
            10, 100, 100, 20, hwnd, nullptr, pThis->m_hInstance, nullptr);
        
        pThis->m_hPasswordEdit = CreateWindow(L"EDIT", nullptr,
            WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL | ES_PASSWORD,
            120, 98, 150, 24, hwnd, (HMENU)ID_PASSWORD_EDIT, pThis->m_hInstance, nullptr);
        
        // Buttons
        CreateWindow(L"BUTTON", L"Apply",
            WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
            50, 140, 60, 30, hwnd, (HMENU)ID_APPLY_CONFIG_BUTTON, pThis->m_hInstance, nullptr);
        
        CreateWindow(L"BUTTON", L"Save",
            WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
            120, 140, 60, 30, hwnd, (HMENU)ID_SAVE_CONFIG_BUTTON, pThis->m_hInstance, nullptr);
        
        CreateWindow(L"BUTTON", L"Cancel",
            WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
            190, 140, 60, 30, hwnd, (HMENU)IDCANCEL, pThis->m_hInstance, nullptr);
        
        // Populate with current values
        SimpleGuiUtils::SetWindowText(pThis->m_hServerEdit, pThis->m_serverAddress);
        SimpleGuiUtils::SetWindowText(pThis->m_hPortEdit, std::to_string(pThis->m_serverPort));
        SimpleGuiUtils::SetWindowText(pThis->m_hUsernameEdit, pThis->m_username);
        SimpleGuiUtils::SetWindowText(pThis->m_hPasswordEdit, pThis->m_password);
        
        return TRUE;
    } else {
        pThis = reinterpret_cast<SimpleVPNGui*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
    }
    
    if (pThis) {
        switch (uMsg) {
            case WM_COMMAND:
                switch (LOWORD(wParam)) {
                    case ID_APPLY_CONFIG_BUTTON:
                        pThis->OnApplyConfig();
                        EndDialog(hwnd, IDOK);
                        return TRUE;
                    case ID_SAVE_CONFIG_BUTTON:
                        pThis->OnSaveConfig();
                        EndDialog(hwnd, IDOK);
                        return TRUE;
                    case IDCANCEL:
                        EndDialog(hwnd, IDCANCEL);
                        return TRUE;
                }
                break;
        }
    }
    
    return FALSE;
}

void SimpleVPNGui::OnApplyConfig() {
    // Get values from edit controls
    std::string serverAddr, portStr, username, password;
    
    SimpleGuiUtils::GetWindowText(m_hServerEdit, serverAddr);
    SimpleGuiUtils::GetWindowText(m_hPortEdit, portStr);
    SimpleGuiUtils::GetWindowText(m_hUsernameEdit, username);
    SimpleGuiUtils::GetWindowText(m_hPasswordEdit, password);
    
    // Update configuration
    m_serverAddress = serverAddr;
    m_serverPort = std::stoi(portStr);
    m_username = username;
    m_password = password;
    
    AddLogEntry("INFO", "Configuration updated");
}

void SimpleVPNGui::OnSaveConfig() {
    OnApplyConfig();
    SaveConfiguration();
}

void SimpleVPNGui::OnLoadConfig() {
    LoadConfiguration();
    AddLogEntry("INFO", "Configuration loaded");
}

void SimpleVPNGui::StartVPNConnection() {
    if (m_vpnThreadRunning) {
        return;
    }
    
    m_vpnThreadRunning = true;
    
    m_vpnThread = std::thread([this]() {
        try {
            // Create VPN client configuration
            VPNConfig config;
            config.serverAddress = m_serverAddress;
            config.serverPort = m_serverPort;
            config.encryptionType = m_encryptionType;
            config.username = m_username;
            config.password = m_password;
            
            // Simulate VPN client operations
            AddLogEntry("INFO", "Connecting to " + m_serverAddress + ":" + std::to_string(m_serverPort));
            
            // Simulate connection delay
            std::this_thread::sleep_for(std::chrono::seconds(2));
            
            if (!m_vpnThreadRunning) {
                return; // Connection was cancelled
            }
            
            // Update connection status
            m_connectionStatus = SimpleConnectionStatus::CONNECTED;
            
            // Update stats
            {
                std::lock_guard<std::mutex> lock(m_statsMutex);
                m_currentStats.serverIP = m_serverAddress;
                m_currentStats.serverPort = m_serverPort;
                m_currentStats.encryptionType = m_encryptionType;
                m_currentStats.connectionTime = 0;
                m_currentStats.bytesReceived = 0;
                m_currentStats.bytesSent = 0;
                m_currentStats.packetsReceived = 0;
                m_currentStats.packetsSent = 0;
                m_currentStats.latency = 25.0f;
            }
            
            AddLogEntry("INFO", "Connected to VPN server successfully");
            
            // Main connection loop
            auto lastUpdate = std::chrono::steady_clock::now();
            
            while (m_vpnThreadRunning && m_connectionStatus == SimpleConnectionStatus::CONNECTED) {
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
                
                auto now = std::chrono::steady_clock::now();
                auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(now - lastUpdate);
                
                if (elapsed.count() >= 1) {
                    // Update statistics (simulated)
                    {
                        std::lock_guard<std::mutex> lock(m_statsMutex);
                        m_currentStats.connectionTime++;
                        m_currentStats.bytesReceived += 1024 + (rand() % 2048); // Simulated
                        m_currentStats.bytesSent += 512 + (rand() % 1024);      // Simulated
                        m_currentStats.packetsReceived += 1 + (rand() % 3);
                        m_currentStats.packetsSent += 1 + (rand() % 2);
                        m_currentStats.latency = 20.0f + (rand() % 30); // Simulated latency
                    }
                    
                    lastUpdate = now;
                }
            }
            
        } catch (const std::exception& e) {
            AddLogEntry("ERROR", "VPN connection failed: " + std::string(e.what()));
            m_connectionStatus = SimpleConnectionStatus::DISCONNECTED;
        }
        
        m_vpnThreadRunning = false;
    });
}

void SimpleVPNGui::StopVPNConnection() {
    if (!m_vpnThreadRunning) {
        return;
    }
    
    m_vpnThreadRunning = false;
    
    if (m_vpnThread.joinable()) {
        m_vpnThread.join();
    }
    
    // Reset stats
    {
        std::lock_guard<std::mutex> lock(m_statsMutex);
        m_currentStats = {};
    }
    
    m_connectionStatus = SimpleConnectionStatus::DISCONNECTED;
    AddLogEntry("INFO", "VPN connection stopped");
}

void SimpleVPNGui::ReconnectVPN() {
    if (m_connectionStatus == SimpleConnectionStatus::CONNECTED) {
        StopVPNConnection();
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        StartVPNConnection();
    }
}

void SimpleVPNGui::LoadServerList() {
    m_serverList.clear();
    
    SimpleServerInfo localServer;
    localServer.name = "Local Test Server";
    localServer.address = "127.0.0.1";
    localServer.port = 8080;
    localServer.location = "Local";
    m_serverList.push_back(localServer);
    
    SimpleServerInfo demoServer;
    demoServer.name = "Demo Server";
    demoServer.address = "demo.vpn.com";
    demoServer.port = 443;
    demoServer.location = "US East";
    m_serverList.push_back(demoServer);
    
    SimpleServerInfo testServer;
    testServer.name = "Test Server";
    testServer.address = "test.example.com";
    testServer.port = 1194;
    testServer.location = "EU West";
    m_serverList.push_back(testServer);
}

void SimpleVPNGui::LoadConfiguration() {
    std::ifstream configFile("vpn_simple_config.ini");
    if (!configFile.is_open()) {
        AddLogEntry("WARN", "Could not load configuration file, using defaults");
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
                m_serverAddress = value;
            } else if (key == "server_port") {
                m_serverPort = std::stoi(value);
            } else if (key == "username") {
                m_username = value;
            } else if (key == "password") {
                m_password = value;
            } else if (key == "encryption_type") {
                m_encryptionType = value;
            } else if (key == "auto_reconnect") {
                m_autoReconnect = (value == "true");
            }
        }
    }
    
    configFile.close();
    AddLogEntry("INFO", "Configuration loaded successfully");
}

void SimpleVPNGui::SaveConfiguration() {
    std::ofstream configFile("vpn_simple_config.ini");
    if (!configFile.is_open()) {
        AddLogEntry("ERROR", "Could not save configuration file");
        return;
    }
    
    configFile << "# Simple VPN GUI Configuration\n";
    configFile << "server_address=" << m_serverAddress << "\n";
    configFile << "server_port=" << m_serverPort << "\n";
    configFile << "username=" << m_username << "\n";
    configFile << "password=" << m_password << "\n";
    configFile << "encryption_type=" << m_encryptionType << "\n";
    configFile << "auto_reconnect=" << (m_autoReconnect ? "true" : "false") << "\n";
    
    configFile.close();
    AddLogEntry("INFO", "Configuration saved successfully");
}

void SimpleVPNGui::AddLogEntry(const std::string& level, const std::string& message) {
    std::lock_guard<std::mutex> lock(m_logMutex);
    
    SimpleLogEntry entry;
    entry.level = level;
    entry.message = message;
    entry.timestamp = GetCurrentTimestamp();
    
    m_logEntries.push_back(entry);
    
    // Limit log entries to prevent memory issues
    if (m_logEntries.size() > MAX_LOG_ENTRIES) {
        m_logEntries.erase(m_logEntries.begin());
    }
    
    // Also log to the Logger system
    if (level == "ERROR") {
        Logger::getInstance().error(VPNError::SYSTEM_ERROR, message);
    } else if (level == "WARN") {
        Logger::getInstance().warn(VPNError::SYSTEM_ERROR, message);
    } else {
        Logger::getInstance().info(VPNError::NONE, message);
    }
}

std::string SimpleVPNGui::GetCurrentTimestamp() {
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()) % 1000;
    
    std::stringstream ss;
    ss << std::put_time(std::localtime(&time_t), "%H:%M:%S");
    ss << '.' << std::setfill('0') << std::setw(3) << ms.count();
    return ss.str();
}

std::string SimpleVPNGui::FormatBytes(uint64_t bytes) {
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

std::string SimpleVPNGui::FormatTime(uint32_t seconds) {
    uint32_t hours = seconds / 3600;
    uint32_t minutes = (seconds % 3600) / 60;
    uint32_t secs = seconds % 60;
    
    std::stringstream ss;
    ss << std::setfill('0') << std::setw(2) << hours << ":"
       << std::setfill('0') << std::setw(2) << minutes << ":"
       << std::setfill('0') << std::setw(2) << secs;
    return ss.str();
}

COLORREF SimpleVPNGui::GetStatusColor(SimpleConnectionStatus status) {
    switch (status) {
        case SimpleConnectionStatus::CONNECTED:
            return RGB(0, 255, 0); // Green
        case SimpleConnectionStatus::CONNECTING:
        case SimpleConnectionStatus::RECONNECTING:
            return RGB(255, 255, 0); // Yellow
        case SimpleConnectionStatus::DISCONNECTING:
            return RGB(255, 128, 0); // Orange
        case SimpleConnectionStatus::DISCONNECTED:
        default:
            return RGB(255, 0, 0); // Red
    }
}

std::string SimpleVPNGui::GetStatusText(SimpleConnectionStatus status) {
    switch (status) {
        case SimpleConnectionStatus::CONNECTED: return "Connected";
        case SimpleConnectionStatus::CONNECTING: return "Connecting...";
        case SimpleConnectionStatus::RECONNECTING: return "Reconnecting...";
        case SimpleConnectionStatus::DISCONNECTING: return "Disconnecting...";
        case SimpleConnectionStatus::DISCONNECTED:
        default: return "Disconnected";
    }
}

// Utility functions implementation
namespace SimpleGuiUtils {
    std::string WStringToString(const std::wstring& wstr) {
        if (wstr.empty()) return std::string();
        
        int size_needed = WideCharToMultiByte(CP_UTF8, 0, &wstr[0], (int)wstr.size(), nullptr, 0, nullptr, nullptr);
        std::string strTo(size_needed, 0);
        WideCharToMultiByte(CP_UTF8, 0, &wstr[0], (int)wstr.size(), &strTo[0], size_needed, nullptr, nullptr);
        return strTo;
    }
    
    std::wstring StringToWString(const std::string& str) {
        if (str.empty()) return std::wstring();
        
        int size_needed = MultiByteToWideChar(CP_UTF8, 0, &str[0], (int)str.size(), nullptr, 0);
        std::wstring wstrTo(size_needed, 0);
        MultiByteToWideChar(CP_UTF8, 0, &str[0], (int)str.size(), &wstrTo[0], size_needed);
        return wstrTo;
    }
    
    void ShowErrorMessage(HWND parent, const std::string& message) {
        std::wstring wmessage = StringToWString(message);
        MessageBox(parent, wmessage.c_str(), L"Error", MB_OK | MB_ICONERROR);
    }
    
    void ShowInfoMessage(HWND parent, const std::string& message) {
        std::wstring wmessage = StringToWString(message);
        MessageBox(parent, wmessage.c_str(), L"Information", MB_OK | MB_ICONINFORMATION);
    }
    
    bool GetWindowText(HWND hwnd, std::string& text) {
        int length = ::GetWindowTextLength(hwnd);
        if (length == 0) {
            text.clear();
            return true;
        }
        
        std::vector<wchar_t> buffer(length + 1);
        ::GetWindowText(hwnd, buffer.data(), length + 1);
        text = WStringToString(std::wstring(buffer.data()));
        return true;
    }
    
    void SetWindowText(HWND hwnd, const std::string& text) {
        std::wstring wtext = StringToWString(text);
        ::SetWindowText(hwnd, wtext.c_str());
    }
}

// Main application entry point
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);
    UNREFERENCED_PARAMETER(nCmdShow);
    
    // Initialize logger
    Logger::getInstance().info(VPNError::NONE, "Starting Simple VPN GUI Application");
    
    // Create and initialize application
    g_simpleVpnApp = std::make_unique<SimpleVPNGui>();
    
    if (!g_simpleVpnApp->Initialize(hInstance)) {
        Logger::getInstance().error(VPNError::SYSTEM_ERROR, "Failed to initialize Simple GUI application");
        SimpleGuiUtils::ShowErrorMessage(nullptr, "Failed to initialize application");
        return -1;
    }
    
    // Run main loop
    int result = g_simpleVpnApp->Run();
    
    // Cleanup
    g_simpleVpnApp->Shutdown();
    g_simpleVpnApp.reset();
    
    Logger::getInstance().info(VPNError::NONE, "Simple VPN GUI Application terminated");
    return result;
}

#endif // _WIN32