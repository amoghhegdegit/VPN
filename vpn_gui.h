#ifndef VPN_GUI_H
#define VPN_GUI_H

#include <string>
#include <vector>
#include <memory>
#include <thread>
#include <atomic>
#include <mutex>
#include "vpn_config.h"
#include "logger.h"

// Forward declarations for ImGui
struct ImGuiContext;
struct GLFWwindow;

// VPN Connection Status
enum class ConnectionStatus {
    DISCONNECTED,
    CONNECTING,
    CONNECTED,
    RECONNECTING,
    ERROR_STATE
};

// GUI Statistics Structure
struct VPNStats {
    uint64_t bytesReceived = 0;
    uint64_t bytesSent = 0;
    uint32_t packetsReceived = 0;
    uint32_t packetsSent = 0;
    uint32_t connectionTime = 0; // seconds
    float latency = 0.0f; // milliseconds
    std::string serverIP;
    uint16_t serverPort = 0;
    std::string encryptionType;
};

// Server Information
struct ServerInfo {
    std::string name;
    std::string address;
    uint16_t port;
    std::string location;
    float ping = 0.0f;
    bool isOnline = false;
};

// GUI Application Class
class VPNGuiApp {
public:
    VPNGuiApp();
    ~VPNGuiApp();

    // Main application lifecycle
    bool Initialize();
    void Run();
    void Shutdown();

    // VPN Control Methods
    void ConnectToVPN();
    void DisconnectFromVPN();
    void ReconnectVPN();
    
    // Configuration Methods
    void LoadConfiguration();
    void SaveConfiguration();
    void ResetToDefaults();

    // Status Updates (called from VPN client thread)
    void UpdateConnectionStatus(ConnectionStatus status);
    void UpdateStatistics(const VPNStats& stats);
    void AddLogMessage(const std::string& message, LogLevel level);

private:
    // GUI Rendering Methods
    void RenderMainWindow();
    void RenderConnectionPanel();
    void RenderServerSelection();
    void RenderStatisticsPanel();
    void RenderConfigurationPanel();
    void RenderLogPanel();
    void RenderMenuBar();
    void RenderStatusBar();
    
    // Helper Methods
    void SetupImGuiStyle();
    void LoadServerList();
    void UpdateServerPings();
    std::string FormatBytes(uint64_t bytes);
    std::string FormatTime(uint32_t seconds);
    const char* GetStatusText(ConnectionStatus status);
    ImVec4 GetStatusColor(ConnectionStatus status);
    
    // Event Handlers
    void OnConnectButtonClicked();
    void OnDisconnectButtonClicked();
    void OnServerSelected(int serverIndex);
    void OnConfigurationChanged();
    
    // VPN Client Integration
    void StartVPNClient();
    void StopVPNClient();
    void VPNClientThread();
    
    // Window and Rendering
    GLFWwindow* m_window;
    ImGuiContext* m_imguiContext;
    bool m_shouldClose;
    
    // VPN State
    std::atomic<ConnectionStatus> m_connectionStatus;
    VPNStats m_currentStats;
    std::mutex m_statsMutex;
    
    // Configuration
    ClientConfig m_clientConfig;
    std::vector<ServerInfo> m_serverList;
    int m_selectedServerIndex;
    bool m_autoReconnect;
    bool m_startMinimized;
    bool m_enableNotifications;
    
    // VPN Client Thread
    std::unique_ptr<std::thread> m_vpnThread;
    std::atomic<bool> m_vpnThreadRunning;
    
    // Logging
    struct LogEntry {
        std::string message;
        LogLevel level;
        std::string timestamp;
    };
    std::vector<LogEntry> m_logEntries;
    std::mutex m_logMutex;
    bool m_autoScrollLog;
    
    // GUI State
    bool m_showConfigWindow;
    bool m_showLogWindow;
    bool m_showAboutWindow;
    bool m_showStatsWindow;
    
    // Configuration Panel State
    char m_serverAddress[256];
    int m_serverPort;
    char m_username[128];
    char m_password[128];
    int m_encryptionType;
    bool m_enableLogging;
    int m_logLevel;
    
    // Statistics Update Timer
    float m_statsUpdateTimer;
    static constexpr float STATS_UPDATE_INTERVAL = 1.0f; // seconds
    
    // Window Properties
    static constexpr int WINDOW_WIDTH = 800;
    static constexpr int WINDOW_HEIGHT = 600;
    static constexpr const char* WINDOW_TITLE = "VPN Client - Modern Interface";
};

// Global GUI Application Instance
extern std::unique_ptr<VPNGuiApp> g_vpnApp;

// Utility Functions
namespace GuiUtils {
    void ShowHelpMarker(const char* desc);
    void ShowTooltip(const char* text);
    bool ButtonWithIcon(const char* label, bool enabled = true);
    void ProgressBarWithText(float fraction, const char* overlay = nullptr);
    void StatusIndicator(bool isActive, const char* activeText, const char* inactiveText);
}

#endif // VPN_GUI_H