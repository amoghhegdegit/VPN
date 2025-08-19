#pragma once

// Simple Windows GUI for VPN Client
// Uses native Windows API for easier compilation without external dependencies

#ifdef _WIN32
#include <windows.h>
#include <commctrl.h>
#include <string>
#include <vector>
#include <memory>
#include <thread>
#include <mutex>
#include <atomic>

// Link required libraries
#pragma comment(lib, "comctl32.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "ws2_32.lib")

// Window dimensions
const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;

// Control IDs
enum ControlIDs {
    ID_CONNECT_BUTTON = 1001,
    ID_DISCONNECT_BUTTON = 1002,
    ID_SERVER_COMBO = 1003,
    ID_STATUS_TEXT = 1004,
    ID_LOG_LISTBOX = 1005,
    ID_STATS_LISTBOX = 1006,
    ID_CONFIG_BUTTON = 1007,
    ID_CLEAR_LOG_BUTTON = 1008,
    ID_SERVER_EDIT = 1009,
    ID_PORT_EDIT = 1010,
    ID_USERNAME_EDIT = 1011,
    ID_PASSWORD_EDIT = 1012,
    ID_APPLY_CONFIG_BUTTON = 1013,
    ID_SAVE_CONFIG_BUTTON = 1014,
    ID_LOAD_CONFIG_BUTTON = 1015
};

// Connection status
enum class SimpleConnectionStatus {
    DISCONNECTED,
    CONNECTING,
    CONNECTED,
    DISCONNECTING,
    RECONNECTING
};

// Log entry structure
struct SimpleLogEntry {
    std::string timestamp;
    std::string level;
    std::string message;
};

// Statistics structure
struct SimpleVPNStats {
    std::string serverIP;
    int serverPort = 0;
    std::string encryptionType;
    uint32_t connectionTime = 0;
    uint64_t bytesReceived = 0;
    uint64_t bytesSent = 0;
    uint32_t packetsReceived = 0;
    uint32_t packetsSent = 0;
    float latency = 0.0f;
};

// Server info structure
struct SimpleServerInfo {
    std::string name;
    std::string address;
    int port;
    std::string location;
};

// Main GUI application class
class SimpleVPNGui {
public:
    SimpleVPNGui();
    ~SimpleVPNGui();
    
    bool Initialize(HINSTANCE hInstance);
    int Run();
    void Shutdown();
    
private:
    // Window management
    static LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
    static LRESULT CALLBACK ConfigDialogProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
    
    // GUI creation and management
    bool CreateMainWindow(HINSTANCE hInstance);
    void CreateControls();
    void UpdateLayout();
    void UpdateStatus();
    void UpdateStatistics();
    void UpdateLogDisplay();
    
    // Event handlers
    void OnConnectButton();
    void OnDisconnectButton();
    void OnServerSelectionChanged();
    void OnConfigButton();
    void OnClearLogButton();
    void OnApplyConfig();
    void OnSaveConfig();
    void OnLoadConfig();
    
    // VPN operations
    void StartVPNConnection();
    void StopVPNConnection();
    void ReconnectVPN();
    
    // Configuration management
    void LoadConfiguration();
    void SaveConfiguration();
    void LoadServerList();
    
    // Logging
    void AddLogEntry(const std::string& level, const std::string& message);
    
    // Utility functions
    std::string GetCurrentTimestamp();
    std::string FormatBytes(uint64_t bytes);
    std::string FormatTime(uint32_t seconds);
    COLORREF GetStatusColor(SimpleConnectionStatus status);
    std::string GetStatusText(SimpleConnectionStatus status);
    
    // Window handles
    HWND m_hMainWindow;
    HWND m_hConnectButton;
    HWND m_hDisconnectButton;
    HWND m_hServerCombo;
    HWND m_hStatusText;
    HWND m_hLogListBox;
    HWND m_hStatsListBox;
    HWND m_hConfigButton;
    HWND m_hClearLogButton;
    
    // Configuration dialog handles
    HWND m_hConfigDialog;
    HWND m_hServerEdit;
    HWND m_hPortEdit;
    HWND m_hUsernameEdit;
    HWND m_hPasswordEdit;
    
    // Application state
    HINSTANCE m_hInstance;
    std::atomic<SimpleConnectionStatus> m_connectionStatus;
    std::vector<SimpleServerInfo> m_serverList;
    int m_selectedServerIndex;
    
    // Configuration
    std::string m_serverAddress;
    int m_serverPort;
    std::string m_username;
    std::string m_password;
    std::string m_encryptionType;
    bool m_autoReconnect;
    
    // Statistics and logging
    SimpleVPNStats m_currentStats;
    std::vector<SimpleLogEntry> m_logEntries;
    std::mutex m_logMutex;
    std::mutex m_statsMutex;
    
    // VPN thread management
    std::thread m_vpnThread;
    std::atomic<bool> m_vpnThreadRunning;
    std::atomic<bool> m_shouldExit;
    
    // Update timer
    UINT_PTR m_updateTimerId;
    
    // Constants
    static const int MAX_LOG_ENTRIES = 1000;
    static const int UPDATE_INTERVAL_MS = 1000;
};

// Global application instance
extern std::unique_ptr<SimpleVPNGui> g_simpleVpnApp;

// Utility functions
namespace SimpleGuiUtils {
    std::string WStringToString(const std::wstring& wstr);
    std::wstring StringToWString(const std::string& str);
    void ShowErrorMessage(HWND parent, const std::string& message);
    void ShowInfoMessage(HWND parent, const std::string& message);
    bool GetWindowText(HWND hwnd, std::string& text);
    void SetWindowText(HWND hwnd, const std::string& text);
}

#endif // _WIN32