#ifndef VPN_CONFIG_H
#define VPN_CONFIG_H

#include <string>
#include <map>
#include <vector>
#include <fstream>
#include <sstream>
#include <iostream>

// Default configuration values
namespace VPNDefaults {
    const int SERVER_PORT = 8080;
    const std::string SERVER_IP = "0.0.0.0";
    const int MAX_CLIENTS = 100;
    const int KEEPALIVE_INTERVAL = 30; // seconds
    const int CONNECTION_TIMEOUT = 300; // seconds
    const std::string ENCRYPTION_KEY = "default_vpn_key_2024";
    const bool ENABLE_LOGGING = true;
    const std::string LOG_FILE = "vpn.log";
    const bool ENABLE_COMPRESSION = false;
    const int BUFFER_SIZE = 4096;
    const std::string VIRTUAL_NETWORK = "10.8.0.0";
    const std::string VIRTUAL_NETMASK = "255.255.255.0";
    const std::string DNS_SERVER = "8.8.8.8";
}

// Configuration structure for VPN server
struct VPNServerConfig {
    std::string server_ip;
    int server_port;
    int max_clients;
    int keepalive_interval;
    int connection_timeout;
    std::string encryption_key;
    bool enable_logging;
    std::string log_file;
    bool enable_compression;
    int buffer_size;
    std::string virtual_network;
    std::string virtual_netmask;
    std::string dns_server;
    bool enable_firewall;
    std::vector<std::string> allowed_ips;
    std::vector<std::string> blocked_ips;
    
    // Constructor with defaults
    VPNServerConfig() {
        server_ip = VPNDefaults::SERVER_IP;
        server_port = VPNDefaults::SERVER_PORT;
        max_clients = VPNDefaults::MAX_CLIENTS;
        keepalive_interval = VPNDefaults::KEEPALIVE_INTERVAL;
        connection_timeout = VPNDefaults::CONNECTION_TIMEOUT;
        encryption_key = VPNDefaults::ENCRYPTION_KEY;
        enable_logging = VPNDefaults::ENABLE_LOGGING;
        log_file = VPNDefaults::LOG_FILE;
        enable_compression = VPNDefaults::ENABLE_COMPRESSION;
        buffer_size = VPNDefaults::BUFFER_SIZE;
        virtual_network = VPNDefaults::VIRTUAL_NETWORK;
        virtual_netmask = VPNDefaults::VIRTUAL_NETMASK;
        dns_server = VPNDefaults::DNS_SERVER;
        enable_firewall = false;
    }
};

// Configuration structure for VPN client
struct VPNClientConfig {
    std::string server_ip;
    int server_port;
    std::string encryption_key;
    bool enable_logging;
    std::string log_file;
    bool enable_compression;
    int buffer_size;
    int reconnect_attempts;
    int reconnect_delay;
    bool auto_reconnect;
    std::string virtual_ip;
    std::string dns_server;
    
    // Constructor with defaults
    VPNClientConfig() {
        server_ip = "127.0.0.1";
        server_port = VPNDefaults::SERVER_PORT;
        encryption_key = VPNDefaults::ENCRYPTION_KEY;
        enable_logging = VPNDefaults::ENABLE_LOGGING;
        log_file = "vpn_client.log";
        enable_compression = VPNDefaults::ENABLE_COMPRESSION;
        buffer_size = VPNDefaults::BUFFER_SIZE;
        reconnect_attempts = 5;
        reconnect_delay = 10; // seconds
        auto_reconnect = true;
        virtual_ip = "10.8.0.2";
        dns_server = VPNDefaults::DNS_SERVER;
    }
};

// Configuration manager class
class ConfigManager {
public:
    // Load server configuration from file
    static bool loadServerConfig(const std::string& filename, VPNServerConfig& config);
    
    // Save server configuration to file
    static bool saveServerConfig(const std::string& filename, const VPNServerConfig& config);
    
    // Load client configuration from file
    static bool loadClientConfig(const std::string& filename, VPNClientConfig& config);
    
    // Save client configuration to file
    static bool saveClientConfig(const std::string& filename, const VPNClientConfig& config);
    
    // Validate configuration values
    static bool validateServerConfig(const VPNServerConfig& config);
    static bool validateClientConfig(const VPNClientConfig& config);
    
    // Print configuration (for debugging)
    static void printServerConfig(const VPNServerConfig& config);
    static void printClientConfig(const VPNClientConfig& config);
    
private:
    // Helper functions for parsing
    static std::map<std::string, std::string> parseConfigFile(const std::string& filename);
    static void writeConfigFile(const std::string& filename, const std::map<std::string, std::string>& config);
    static std::string trim(const std::string& str);
    static std::vector<std::string> split(const std::string& str, char delimiter);
};

// Network interface configuration
struct NetworkInterface {
    std::string name;
    std::string ip_address;
    std::string netmask;
    std::string gateway;
    bool is_up;
    
    NetworkInterface() : is_up(false) {}
};

// Route configuration
struct RouteEntry {
    std::string destination;
    std::string netmask;
    std::string gateway;
    std::string interface;
    int metric;
    
    RouteEntry() : metric(0) {}
};

// Security configuration
struct SecurityConfig {
    bool enable_encryption;
    std::string encryption_algorithm; // "AES256", "XOR", etc.
    std::string hash_algorithm;       // "SHA256", "MD5", etc.
    bool enable_authentication;
    std::string auth_method;          // "PSK", "CERT", etc.
    bool enable_compression;
    std::string compression_algorithm; // "GZIP", "LZ4", etc.
    
    SecurityConfig() {
        enable_encryption = true;
        encryption_algorithm = "XOR";
        hash_algorithm = "SHA256";
        enable_authentication = false;
        auth_method = "PSK";
        enable_compression = false;
        compression_algorithm = "GZIP";
    }
};

// Logging configuration
struct LoggingConfig {
    bool enable_logging;
    std::string log_file;
    std::string log_level; // "DEBUG", "INFO", "WARN", "ERROR"
    bool log_to_console;
    bool log_to_file;
    int max_log_size; // MB
    int max_log_files;
    
    LoggingConfig() {
        enable_logging = true;
        log_file = "vpn.log";
        log_level = "INFO";
        log_to_console = true;
        log_to_file = true;
        max_log_size = 10; // 10 MB
        max_log_files = 5;
    }
};

// Performance tuning configuration
struct PerformanceConfig {
    int worker_threads;
    int socket_buffer_size;
    int packet_queue_size;
    bool enable_tcp_nodelay;
    bool enable_socket_reuse;
    int connection_pool_size;
    
    PerformanceConfig() {
        worker_threads = 4;
        socket_buffer_size = 65536;
        packet_queue_size = 1000;
        enable_tcp_nodelay = true;
        enable_socket_reuse = true;
        connection_pool_size = 100;
    }
};

#endif // VPN_CONFIG_H