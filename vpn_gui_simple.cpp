#include "vpn_gui_simple.h"
#include "vpn_client.h"
#include "vpn_config.h"
#include "logger.h"

#ifdef _WIN32

#include <sstream>
#include <iomanip>
#include <chrono>
#include <fstream>
#include <algorithm>
#include <windowsx.h>

// Global application instance
std::unique_ptr<SimpleVPNGui> g_simpleVpnApp;

// Window class name
const wchar_t* WINDOW_CLASS_NAME = L"SimpleVPNGuiWindow";
const wchar_t* WINDOW_TITLE = L"VPN Client - Simple GUI";

SimpleVPNGui::SimpleVPNGui()
    : m_hMainWindow(nullptr)
    , m_hConnectButton(nullptr)
    , m_hDisconnectButton(nullptr)
    , m_hServerCombo(nullptr)
    , m_hStatusText(nullptr)
    , m_hLogListBox(nullptr)
    , m_hStatsListBox(nullptr)
    , m_hConfigButton(nullptr)
    , m_hClearLogButton(nullptr)
    , m_hConfigDialog(nullptr)
    , m_hServerEdit(nullptr)
    , m_hPortEdit(nullptr)
    , m_hUsernameEdit(nullptr)
    , m_hPasswordEdit(nullptr)
    , m_hInstance(nullptr)
    , m_connectionStatus(SimpleConnectionStatus::DISCONNECTED)
    , m_selectedServerIndex(0)
    , m_serverAddress("127.0.0.1")
    , m_serverPort(8080)
    , m_username("user")
    , m_password("")
    , m_encryptionType("XOR")
    , m_autoReconnect(true)
    , m_vpnThreadRunning(false)
    , m_shouldExit(false)
    , m_updateTimerId(0) {
    
    // Initialize current stats
    m_currentStats = {};
    
    LoadServerList();
    LoadConfiguration();
}

SimpleVPNGui::~SimpleVPNGui() {
    Shutdown();
}

bool SimpleVPNGui::Initialize(HINSTANCE hInstance) {
    m_hInstance = hInstance;
    
    // Initialize common controls
    INITCOMMONCONTROLSEX icex;
    icex.dwSize = sizeof(INITCOMMONCONTROLSEX);
    icex.dwICC = ICC_LISTVIEW_CLASSES | ICC_TREEVIEW_CLASSES | ICC_BAR_CLASSES | ICC_TAB_CLASSES;
    InitCommonControlsEx(&icex);
    
    // Create main window
    if (!CreateMainWindow(hInstance)) {
        return false;
    }
    
    // Create controls
    CreateControls();
    
    // Set up update timer
    m_updateTimerId = SetTimer(m_hMainWindow, 1, UPDATE_INTERVAL_MS, nullptr);
    
    // Show window
    ShowWindow(m_hMainWindow, SW_SHOW);
    UpdateWindow(m_hMainWindow);
    
    AddLogEntry("INFO", "GUI initialized successfully");
    return true;
}

int SimpleVPNGui::Run() {
    MSG msg = {};
    
    while (!m_shouldExit && GetMessage(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    
    return static_cast<int>(msg.wParam);
}

void SimpleVPNGui::Shutdown() {
    // Stop VPN connection
    StopVPNConnection();
    
    // Kill timer
    if (m_updateTimerId) {
        KillTimer(m_hMainWindow, 1);
        m_updateTimerId = 0;
    }
    
    // Destroy windows
    if (m_hConfigDialog) {
        DestroyWindow(m_hConfigDialog);
        m_hConfigDialog = nullptr;
    }
    
    if (m_hMainWindow) {
        DestroyWindow(m_hMainWindow);
        m_hMainWindow = nullptr;
    }
    
    AddLogEntry("INFO", "GUI shutdown completed");
}

bool SimpleVPNGui::CreateMainWindow(HINSTANCE hInstance) {
    // Register window class
    WNDCLASSEX wc = {};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = WINDOW_CLASS_NAME;
    wc.hIconSm = LoadIcon(nullptr, IDI_APPLICATION);
    
    if (!RegisterClassEx(&wc)) {
        return false;
    }
    
    // Create window
    m_hMainWindow = CreateWindowEx(
        0,
        WINDOW_CLASS_NAME,
        WINDOW_TITLE,
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        WINDOW_WIDTH, WINDOW_HEIGHT,
        nullptr, nullptr, hInstance, this
    );
    
    return m_hMainWindow != nullptr;
}

void SimpleVPNGui::CreateControls() {
    // Connection section
    CreateWindow(L"STATIC", L"VPN Connection", 
        WS_VISIBLE | WS_CHILD | SS_LEFT,
        10, 10, 200, 20, m_hMainWindow, nullptr, m_hInstance, nullptr);
    
    // Server selection
    CreateWindow(L"STATIC", L"Server:", 
        WS_VISIBLE | WS_CHILD | SS_LEFT,
        10, 40, 60, 20, m_hMainWindow, nullptr, m_hInstance, nullptr);
    
    m_hServerCombo = CreateWindow(L"COMBOBOX", nullptr,
        WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST | WS_VSCROLL,
        80, 38, 200, 200, m_hMainWindow, (HMENU)ID_SERVER_COMBO, m_hInstance, nullptr);
    
    // Populate server combo
    for (const auto& server : m_serverList) {
        std::wstring serverName = SimpleGuiUtils::StringToWString(server.name);
        ComboBox_AddString(m_hServerCombo, serverName.c_str());
    }
    ComboBox_SetCurSel(m_hServerCombo, 0);
    
    // Connection buttons
    m_hConnectButton = CreateWindow(L"BUTTON", L"Connect",
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        10, 70, 80, 30, m_hMainWindow, (HMENU)ID_CONNECT_BUTTON, m_hInstance, nullptr);
    
    m_hDisconnectButton = CreateWindow(L"BUTTON", L"Disconnect",
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        100, 70, 80, 30, m_hMainWindow, (HMENU)ID_DISCONNECT_BUTTON, m_hInstance, nullptr);
    
    // Configuration button
    m_hConfigButton = CreateWindow(L"BUTTON", L"Configuration",
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        190, 70, 100, 30, m_hMainWindow, (HMENU)ID_CONFIG_BUTTON, m_hInstance, nullptr);
    
    // Status display
    CreateWindow(L"STATIC", L"Status:", 
        WS_VISIBLE | WS_CHILD | SS_LEFT,
        10, 110, 60, 20, m_hMainWindow, nullptr, m_hInstance, nullptr);
    
    m_hStatusText = CreateWindow(L"STATIC", L"Disconnected",
        WS_VISIBLE | WS_CHILD | SS_LEFT,
        80, 110, 200, 20, m_hMainWindow, (HMENU)ID_STATUS_TEXT, m_hInstance, nullptr);
    
    // Statistics section
    CreateWindow(L"STATIC", L"Statistics", 
        WS_VISIBLE | WS_CHILD | SS_LEFT,
        10, 140, 200, 20, m_hMainWindow, nullptr, m_hInstance, nullptr);
    
    m_hStatsListBox = CreateWindow(L"LISTBOX", nullptr,
        WS_VISIBLE | WS_CHILD | WS_BORDER | WS_VSCROLL | LBS_NOINTEGRALHEIGHT,
        10, 165, 360, 150, m_hMainWindow, (HMENU)ID_STATS_LISTBOX, m_hInstance, nullptr);
    
    // Log section
    CreateWindow(L"STATIC", L"Logs", 
        WS_VISIBLE | WS_CHILD | SS_LEFT,
        10, 325, 200, 20, m_hMainWindow, nullptr, m_hInstance, nullptr);
    
    m_hClearLogButton = CreateWindow(L"BUTTON", L"Clear",
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        320, 322, 50, 25, m_hMainWindow, (HMENU)ID_CLEAR_LOG_BUTTON, m_hInstance, nullptr);
    
    m_hLogListBox = CreateWindow(L"LISTBOX", nullptr,
        WS_VISIBLE | WS_CHILD | WS_BORDER | WS_VSCROLL | LBS_NOINTEGRALHEIGHT,
        10, 350, 360, 200, m_hMainWindow, (HMENU)ID_LOG_LISTBOX, m_hInstance, nullptr);
    
    // Initially disable disconnect button
    EnableWindow(m_hDisconnectButton, FALSE);
}

void SimpleVPNGui::UpdateLayout() {
    RECT clientRect;
    GetClientRect(m_hMainWindow, &clientRect);
    
    int width = clientRect.right - clientRect.left;
    int height = clientRect.bottom - clientRect.top;
    
    // Resize controls based on window size
    if (m_hStatsListBox) {
        SetWindowPos(m_hStatsListBox, nullptr, 10, 165, width - 40, 150, SWP_NOZORDER);
    }
    
    if (m_hLogListBox) {
        SetWindowPos(m_hLogListBox, nullptr, 10, 350, width - 40, height - 370, SWP_NOZORDER);
    }
    
    if (m_hClearLogButton) {
        SetWindowPos(m_hClearLogButton, nullptr, width - 70, 322, 50, 25, SWP_NOZORDER);
    }
}

void SimpleVPNGui::UpdateStatus() {
    std::string statusText = GetStatusText(m_connectionStatus);
    SimpleGuiUtils::SetWindowText(m_hStatusText, statusText);
    
    // Update button states
    bool isConnected = (m_connectionStatus == SimpleConnectionStatus::CONNECTED);
    bool isConnecting = (m_connectionStatus == SimpleConnectionStatus::CONNECTING || 
                        m_connectionStatus == SimpleConnectionStatus::RECONNECTING);
    
    EnableWindow(m_hConnectButton, !isConnected && !isConnecting);
    EnableWindow(m_hDisconnectButton, isConnected);
    EnableWindow(m_hServerCombo, !isConnected && !isConnecting);
}

void SimpleVPNGui::UpdateStatistics() {
    if (!m_hStatsListBox) return;
    
    // Clear current stats
    ListBox_ResetContent(m_hStatsListBox);
    
    std::lock_guard<std::mutex> lock(m_statsMutex);
    
    // Add statistics entries
    std::vector<std::string> statsEntries = {
        "Server: " + m_currentStats.serverIP + ":" + std::to_string(m_currentStats.serverPort),
        "Encryption: " + m_currentStats.encryptionType,
        "Connection Time: " + FormatTime(m_currentStats.connectionTime),
        "Latency: " + std::to_string(static_cast<int>(m_currentStats.latency)) + " ms",
        "Data Received: " + FormatBytes(m_currentStats.bytesReceived),
        "Data Sent: " + FormatBytes(m_currentStats.bytesSent),
        "Packets Received: " + std::to_string(m_currentStats.packetsReceived),
        "Packets Sent: " + std::to_string(m_currentStats.packetsSent)
    };
    
    for (const auto& entry : statsEntries) {
        std::wstring wentry = SimpleGuiUtils::StringToWString(entry);
        ListBox_AddString(m_hStatsListBox, wentry.c_str());
    }
}

void SimpleVPNGui::UpdateLogDisplay() {
    if (!m_hLogListBox) return;
    
    std::lock_guard<std::mutex> lock(m_logMutex);
    
    // Get current selection to maintain scroll position
    int currentCount = ListBox_GetCount(m_hLogListBox);
    int newCount = static_cast<int>(m_logEntries.size());
    
    if (newCount > currentCount) {
        // Add new entries
        for (int i = currentCount; i < newCount; i++) {
            const auto& entry = m_logEntries[i];
            std::string logText = "[" + entry.timestamp + "] " + entry.level + ": " + entry.message;
            std::wstring wlogText = SimpleGuiUtils::StringToWString(logText);
            ListBox_AddString(m_hLogListBox, wlogText.c_str());
        }
        
        // Auto-scroll to bottom
        ListBox_SetCurSel(m_hLogListBox, newCount - 1);
    }
}

LRESULT CALLBACK SimpleVPNGui::WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    SimpleVPNGui* pThis = nullptr;
    
    if (uMsg == WM_NCCREATE) {
        CREATESTRUCT* pCreate = reinterpret_cast<CREATESTRUCT*>(lParam);
        pThis = reinterpret_cast<SimpleVPNGui*>(pCreate->lpCreateParams);
        SetWindowLongPtr(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pThis));
    } else {
        pThis = reinterpret_cast<SimpleVPNGui*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
    }
    
    if (pThis) {
        switch (uMsg) {
            case WM_COMMAND:
                switch (LOWORD(wParam)) {
                    case ID_CONNECT_BUTTON:
                        pThis->OnConnectButton();
                        break;
                    case ID_DISCONNECT_BUTTON:
                        pThis->OnDisconnectButton();
                        break;
                    case ID_CONFIG_BUTTON:
                        pThis->OnConfigButton();
                        break;
                    case ID_CLEAR_LOG_BUTTON:
                        pThis->OnClearLogButton();
                        break;
                    case ID_SERVER_COMBO:
                        if (HIWORD(wParam) == CBN_SELCHANGE) {
                            pThis->OnServerSelectionChanged();
                        }
                        break;
                }
                break;
                
            case WM_TIMER:
                pThis->UpdateStatus();
                pThis->UpdateStatistics();
                pThis->UpdateLogDisplay();
                break;
                
            case WM_SIZE:
                pThis->UpdateLayout();
                break;
                
            case WM_CLOSE:
                pThis->m_shouldExit = true;
                DestroyWindow(hwnd);
                break;
                
            case WM_DESTROY:
                PostQuitMessage(0);
                break;
        }
    }
    
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

void SimpleVPNGui::OnConnectButton() {
    if (m_connectionStatus != SimpleConnectionStatus::DISCONNECTED) {
        return;
    }
    
    AddLogEntry("INFO", "Attempting to connect to VPN server");
    m_connectionStatus = SimpleConnectionStatus::CONNECTING;
    StartVPNConnection();
}

void SimpleVPNGui::OnDisconnectButton() {
    if (m_connectionStatus != SimpleConnectionStatus::CONNECTED) {
        return;
    }
    
    AddLogEntry("INFO", "Disconnecting from VPN server");
    m_connectionStatus = SimpleConnectionStatus::DISCONNECTING;
    StopVPNConnection();
}

void SimpleVPNGui::OnServerSelectionChanged() {
    int selection = ComboBox_GetCurSel(m_hServerCombo);
    if (selection >= 0 && selection < m_serverList.size()) {
        m_selectedServerIndex = selection;
        const auto& server = m_serverList[selection];
        m_serverAddress = server.address;
        m_serverPort = server.port;
        
        AddLogEntry("INFO", "Selected server: " + server.name + " (" + server.address + ":" + std::to_string(server.port) + ")");
    }
}

void SimpleVPNGui::OnConfigButton() {
    // Create configuration dialog
    DialogBoxParam(m_hInstance, MAKEINTRESOURCE(IDD_CONFIG), m_hMainWindow, ConfigDialogProc, reinterpret_cast<LPARAM>(this));
}

void SimpleVPNGui::OnClearLogButton() {
    std::lock_guard<std::mutex> lock(m_logMutex);
    m_logEntries.clear();
    ListBox_ResetContent(m_hLogListBox);
}

// Implementation continues in next part due to length...