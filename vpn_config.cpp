#include "vpn_config.h"
#include <algorithm>
#include <cctype>

// Load server configuration from file
bool ConfigManager::loadServerConfig(const std::string& filename, VPNServerConfig& config) {
    auto configMap = parseConfigFile(filename);
    if (configMap.empty()) {
        std::cerr << "Failed to load server config from: " << filename << std::endl;
        return false;
    }
    
    // Parse server configuration
    if (configMap.find("server_ip") != configMap.end()) {
        config.server_ip = configMap["server_ip"];
    }
    
    if (configMap.find("server_port") != configMap.end()) {
        config.server_port = std::stoi(configMap["server_port"]);
    }
    
    if (configMap.find("max_clients") != configMap.end()) {
        config.max_clients = std::stoi(configMap["max_clients"]);
    }
    
    if (configMap.find("keepalive_interval") != configMap.end()) {
        config.keepalive_interval = std::stoi(configMap["keepalive_interval"]);
    }
    
    if (configMap.find("connection_timeout") != configMap.end()) {
        config.connection_timeout = std::stoi(configMap["connection_timeout"]);
    }
    
    if (configMap.find("encryption_key") != configMap.end()) {
        config.encryption_key = configMap["encryption_key"];
    }
    
    if (configMap.find("enable_logging") != configMap.end()) {
        config.enable_logging = (configMap["enable_logging"] == "true");
    }
    
    if (configMap.find("log_file") != configMap.end()) {
        config.log_file = configMap["log_file"];
    }
    
    if (configMap.find("enable_compression") != configMap.end()) {
        config.enable_compression = (configMap["enable_compression"] == "true");
    }
    
    if (configMap.find("buffer_size") != configMap.end()) {
        config.buffer_size = std::stoi(configMap["buffer_size"]);
    }
    
    if (configMap.find("virtual_network") != configMap.end()) {
        config.virtual_network = configMap["virtual_network"];
    }
    
    if (configMap.find("virtual_netmask") != configMap.end()) {
        config.virtual_netmask = configMap["virtual_netmask"];
    }
    
    if (configMap.find("dns_server") != configMap.end()) {
        config.dns_server = configMap["dns_server"];
    }
    
    if (configMap.find("enable_firewall") != configMap.end()) {
        config.enable_firewall = (configMap["enable_firewall"] == "true");
    }
    
    if (configMap.find("allowed_ips") != configMap.end()) {
        config.allowed_ips = split(configMap["allowed_ips"], ',');
    }
    
    if (configMap.find("blocked_ips") != configMap.end()) {
        config.blocked_ips = split(configMap["blocked_ips"], ',');
    }
    
    return validateServerConfig(config);
}

// Save server configuration to file
bool ConfigManager::saveServerConfig(const std::string& filename, const VPNServerConfig& config) {
    std::map<std::string, std::string> configMap;
    
    configMap["server_ip"] = config.server_ip;
    configMap["server_port"] = std::to_string(config.server_port);
    configMap["max_clients"] = std::to_string(config.max_clients);
    configMap["keepalive_interval"] = std::to_string(config.keepalive_interval);
    configMap["connection_timeout"] = std::to_string(config.connection_timeout);
    configMap["encryption_key"] = config.encryption_key;
    configMap["enable_logging"] = config.enable_logging ? "true" : "false";
    configMap["log_file"] = config.log_file;
    configMap["enable_compression"] = config.enable_compression ? "true" : "false";
    configMap["buffer_size"] = std::to_string(config.buffer_size);
    configMap["virtual_network"] = config.virtual_network;
    configMap["virtual_netmask"] = config.virtual_netmask;
    configMap["dns_server"] = config.dns_server;
    configMap["enable_firewall"] = config.enable_firewall ? "true" : "false";
    
    // Convert IP lists to comma-separated strings
    std::string allowed_ips_str;
    for (size_t i = 0; i < config.allowed_ips.size(); ++i) {
        if (i > 0) allowed_ips_str += ",";
        allowed_ips_str += config.allowed_ips[i];
    }
    configMap["allowed_ips"] = allowed_ips_str;
    
    std::string blocked_ips_str;
    for (size_t i = 0; i < config.blocked_ips.size(); ++i) {
        if (i > 0) blocked_ips_str += ",";
        blocked_ips_str += config.blocked_ips[i];
    }
    configMap["blocked_ips"] = blocked_ips_str;
    
    writeConfigFile(filename, configMap);
    return true;
}

// Load client configuration from file
bool ConfigManager::loadClientConfig(const std::string& filename, VPNClientConfig& config) {
    auto configMap = parseConfigFile(filename);
    if (configMap.empty()) {
        std::cerr << "Failed to load client config from: " << filename << std::endl;
        return false;
    }
    
    if (configMap.find("server_ip") != configMap.end()) {
        config.server_ip = configMap["server_ip"];
    }
    
    if (configMap.find("server_port") != configMap.end()) {
        config.server_port = std::stoi(configMap["server_port"]);
    }
    
    if (configMap.find("encryption_key") != configMap.end()) {
        config.encryption_key = configMap["encryption_key"];
    }
    
    if (configMap.find("enable_logging") != configMap.end()) {
        config.enable_logging = (configMap["enable_logging"] == "true");
    }
    
    if (configMap.find("log_file") != configMap.end()) {
        config.log_file = configMap["log_file"];
    }
    
    if (configMap.find("enable_compression") != configMap.end()) {
        config.enable_compression = (configMap["enable_compression"] == "true");
    }
    
    if (configMap.find("buffer_size") != configMap.end()) {
        config.buffer_size = std::stoi(configMap["buffer_size"]);
    }
    
    if (configMap.find("reconnect_attempts") != configMap.end()) {
        config.reconnect_attempts = std::stoi(configMap["reconnect_attempts"]);
    }
    
    if (configMap.find("reconnect_delay") != configMap.end()) {
        config.reconnect_delay = std::stoi(configMap["reconnect_delay"]);
    }
    
    if (configMap.find("auto_reconnect") != configMap.end()) {
        config.auto_reconnect = (configMap["auto_reconnect"] == "true");
    }
    
    if (configMap.find("virtual_ip") != configMap.end()) {
        config.virtual_ip = configMap["virtual_ip"];
    }
    
    if (configMap.find("dns_server") != configMap.end()) {
        config.dns_server = configMap["dns_server"];
    }
    
    return validateClientConfig(config);
}

// Save client configuration to file
bool ConfigManager::saveClientConfig(const std::string& filename, const VPNClientConfig& config) {
    std::map<std::string, std::string> configMap;
    
    configMap["server_ip"] = config.server_ip;
    configMap["server_port"] = std::to_string(config.server_port);
    configMap["encryption_key"] = config.encryption_key;
    configMap["enable_logging"] = config.enable_logging ? "true" : "false";
    configMap["log_file"] = config.log_file;
    configMap["enable_compression"] = config.enable_compression ? "true" : "false";
    configMap["buffer_size"] = std::to_string(config.buffer_size);
    configMap["reconnect_attempts"] = std::to_string(config.reconnect_attempts);
    configMap["reconnect_delay"] = std::to_string(config.reconnect_delay);
    configMap["auto_reconnect"] = config.auto_reconnect ? "true" : "false";
    configMap["virtual_ip"] = config.virtual_ip;
    configMap["dns_server"] = config.dns_server;
    
    writeConfigFile(filename, configMap);
    return true;
}

// Validate server configuration
bool ConfigManager::validateServerConfig(const VPNServerConfig& config) {
    if (config.server_port < 1 || config.server_port > 65535) {
        std::cerr << "Invalid server port: " << config.server_port << std::endl;
        return false;
    }
    
    if (config.max_clients < 1 || config.max_clients > 10000) {
        std::cerr << "Invalid max clients: " << config.max_clients << std::endl;
        return false;
    }
    
    if (config.keepalive_interval < 1 || config.keepalive_interval > 3600) {
        std::cerr << "Invalid keepalive interval: " << config.keepalive_interval << std::endl;
        return false;
    }
    
    if (config.connection_timeout < 1 || config.connection_timeout > 7200) {
        std::cerr << "Invalid connection timeout: " << config.connection_timeout << std::endl;
        return false;
    }
    
    if (config.encryption_key.empty()) {
        std::cerr << "Encryption key cannot be empty" << std::endl;
        return false;
    }
    
    if (config.buffer_size < 512 || config.buffer_size > 65536) {
        std::cerr << "Invalid buffer size: " << config.buffer_size << std::endl;
        return false;
    }
    
    return true;
}

// Validate client configuration
bool ConfigManager::validateClientConfig(const VPNClientConfig& config) {
    if (config.server_ip.empty()) {
        std::cerr << "Server IP cannot be empty" << std::endl;
        return false;
    }
    
    if (config.server_port < 1 || config.server_port > 65535) {
        std::cerr << "Invalid server port: " << config.server_port << std::endl;
        return false;
    }
    
    if (config.encryption_key.empty()) {
        std::cerr << "Encryption key cannot be empty" << std::endl;
        return false;
    }
    
    if (config.buffer_size < 512 || config.buffer_size > 65536) {
        std::cerr << "Invalid buffer size: " << config.buffer_size << std::endl;
        return false;
    }
    
    if (config.reconnect_attempts < 0 || config.reconnect_attempts > 100) {
        std::cerr << "Invalid reconnect attempts: " << config.reconnect_attempts << std::endl;
        return false;
    }
    
    if (config.reconnect_delay < 1 || config.reconnect_delay > 300) {
        std::cerr << "Invalid reconnect delay: " << config.reconnect_delay << std::endl;
        return false;
    }
    
    return true;
}

// Print server configuration
void ConfigManager::printServerConfig(const VPNServerConfig& config) {
    std::cout << "=== VPN Server Configuration ===" << std::endl;
    std::cout << "Server IP: " << config.server_ip << std::endl;
    std::cout << "Server Port: " << config.server_port << std::endl;
    std::cout << "Max Clients: " << config.max_clients << std::endl;
    std::cout << "Keepalive Interval: " << config.keepalive_interval << " seconds" << std::endl;
    std::cout << "Connection Timeout: " << config.connection_timeout << " seconds" << std::endl;
    std::cout << "Encryption Key: [HIDDEN]" << std::endl;
    std::cout << "Enable Logging: " << (config.enable_logging ? "Yes" : "No") << std::endl;
    std::cout << "Log File: " << config.log_file << std::endl;
    std::cout << "Enable Compression: " << (config.enable_compression ? "Yes" : "No") << std::endl;
    std::cout << "Buffer Size: " << config.buffer_size << " bytes" << std::endl;
    std::cout << "Virtual Network: " << config.virtual_network << std::endl;
    std::cout << "Virtual Netmask: " << config.virtual_netmask << std::endl;
    std::cout << "DNS Server: " << config.dns_server << std::endl;
    std::cout << "Enable Firewall: " << (config.enable_firewall ? "Yes" : "No") << std::endl;
    
    if (!config.allowed_ips.empty()) {
        std::cout << "Allowed IPs: ";
        for (size_t i = 0; i < config.allowed_ips.size(); ++i) {
            if (i > 0) std::cout << ", ";
            std::cout << config.allowed_ips[i];
        }
        std::cout << std::endl;
    }
    
    if (!config.blocked_ips.empty()) {
        std::cout << "Blocked IPs: ";
        for (size_t i = 0; i < config.blocked_ips.size(); ++i) {
            if (i > 0) std::cout << ", ";
            std::cout << config.blocked_ips[i];
        }
        std::cout << std::endl;
    }
    
    std::cout << "==============================" << std::endl;
}

// Print client configuration
void ConfigManager::printClientConfig(const VPNClientConfig& config) {
    std::cout << "=== VPN Client Configuration ===" << std::endl;
    std::cout << "Server IP: " << config.server_ip << std::endl;
    std::cout << "Server Port: " << config.server_port << std::endl;
    std::cout << "Encryption Key: [HIDDEN]" << std::endl;
    std::cout << "Enable Logging: " << (config.enable_logging ? "Yes" : "No") << std::endl;
    std::cout << "Log File: " << config.log_file << std::endl;
    std::cout << "Enable Compression: " << (config.enable_compression ? "Yes" : "No") << std::endl;
    std::cout << "Buffer Size: " << config.buffer_size << " bytes" << std::endl;
    std::cout << "Reconnect Attempts: " << config.reconnect_attempts << std::endl;
    std::cout << "Reconnect Delay: " << config.reconnect_delay << " seconds" << std::endl;
    std::cout << "Auto Reconnect: " << (config.auto_reconnect ? "Yes" : "No") << std::endl;
    std::cout << "Virtual IP: " << config.virtual_ip << std::endl;
    std::cout << "DNS Server: " << config.dns_server << std::endl;
    std::cout << "==============================" << std::endl;
}

// Parse configuration file
std::map<std::string, std::string> ConfigManager::parseConfigFile(const std::string& filename) {
    std::map<std::string, std::string> config;
    std::ifstream file(filename);
    
    if (!file.is_open()) {
        std::cerr << "Cannot open config file: " << filename << std::endl;
        return config;
    }
    
    std::string line;
    while (std::getline(file, line)) {
        line = trim(line);
        
        // Skip empty lines and comments
        if (line.empty() || line[0] == '#' || line[0] == ';') {
            continue;
        }
        
        // Find the '=' separator
        size_t pos = line.find('=');
        if (pos != std::string::npos) {
            std::string key = trim(line.substr(0, pos));
            std::string value = trim(line.substr(pos + 1));
            
            // Remove quotes if present
            if (value.length() >= 2 && value[0] == '"' && value[value.length()-1] == '"') {
                value = value.substr(1, value.length() - 2);
            }
            
            config[key] = value;
        }
    }
    
    file.close();
    return config;
}

// Write configuration file
void ConfigManager::writeConfigFile(const std::string& filename, const std::map<std::string, std::string>& config) {
    std::ofstream file(filename);
    
    if (!file.is_open()) {
        std::cerr << "Cannot create config file: " << filename << std::endl;
        return;
    }
    
    file << "# VPN Configuration File" << std::endl;
    file << "# Generated automatically" << std::endl;
    file << std::endl;
    
    for (const auto& pair : config) {
        file << pair.first << " = " << pair.second << std::endl;
    }
    
    file.close();
}

// Trim whitespace from string
std::string ConfigManager::trim(const std::string& str) {
    size_t start = str.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) {
        return "";
    }
    
    size_t end = str.find_last_not_of(" \t\r\n");
    return str.substr(start, end - start + 1);
}

// Split string by delimiter
std::vector<std::string> ConfigManager::split(const std::string& str, char delimiter) {
    std::vector<std::string> tokens;
    std::stringstream ss(str);
    std::string token;
    
    while (std::getline(ss, token, delimiter)) {
        token = trim(token);
        if (!token.empty()) {
            tokens.push_back(token);
        }
    }
    
    return tokens;
}