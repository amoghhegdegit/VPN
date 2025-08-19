# VPN API Documentation

This document provides detailed API documentation for the C++ VPN implementation.

## Table of Contents

1. [Core Classes](#core-classes)
2. [VPN Server API](#vpn-server-api)
3. [VPN Client API](#vpn-client-api)
4. [Packet Handler API](#packet-handler-api)
5. [Encryption API](#encryption-api)
6. [Configuration API](#configuration-api)
7. [Logger API](#logger-api)
8. [Common Structures](#common-structures)

## Core Classes

### VPNServer

Main server class for handling VPN connections.

```cpp
class VPNServer {
public:
    VPNServer();
    ~VPNServer();
    
    bool start(int port);
    void stop();
    bool isRunning() const;
    
private:
    void acceptConnections();
    void handleClient(SOCKET client_socket, sockaddr_in client_addr);
    void broadcastToClients(const VPNPacket& packet, SOCKET sender);
    void removeClient(SOCKET client_socket);
};
```

### VPNClient

Main client class for VPN connections.

```cpp
class VPNClient {
public:
    VPNClient();
    ~VPNClient();
    
    bool connect(const std::string& server_ip, int server_port);
    void disconnect();
    bool isConnected() const;
    
    bool sendData(const std::vector<uint8_t>& data);
    void startInteractiveMode();
    
private:
    void receiveData();
    void sendKeepalive();
    void handleUserInput();
};
```

## VPN Server API

### Constructor/Destructor

```cpp
VPNServer::VPNServer()
```
**Description**: Initializes the VPN server instance.
**Parameters**: None
**Returns**: None

```cpp
VPNServer::~VPNServer()
```
**Description**: Cleans up server resources and closes connections.
**Parameters**: None
**Returns**: None

### Public Methods

#### start()

```cpp
bool VPNServer::start(int port)
```
**Description**: Starts the VPN server on the specified port.
**Parameters**:
- `port` (int): Port number to bind the server to
**Returns**: `true` if server started successfully, `false` otherwise
**Example**:
```cpp
VPNServer server;
if (server.start(8080)) {
    std::cout << "Server started successfully" << std::endl;
}
```

#### stop()

```cpp
void VPNServer::stop()
```
**Description**: Stops the VPN server and disconnects all clients.
**Parameters**: None
**Returns**: None
**Example**:
```cpp
server.stop();
```

#### isRunning()

```cpp
bool VPNServer::isRunning() const
```
**Description**: Checks if the server is currently running.
**Parameters**: None
**Returns**: `true` if server is running, `false` otherwise

## VPN Client API

### Constructor/Destructor

```cpp
VPNClient::VPNClient()
```
**Description**: Initializes the VPN client instance.
**Parameters**: None
**Returns**: None

```cpp
VPNClient::~VPNClient()
```
**Description**: Cleans up client resources and closes connection.
**Parameters**: None
**Returns**: None

### Public Methods

#### connect()

```cpp
bool VPNClient::connect(const std::string& server_ip, int server_port)
```
**Description**: Connects to a VPN server.
**Parameters**:
- `server_ip` (const std::string&): IP address of the VPN server
- `server_port` (int): Port number of the VPN server
**Returns**: `true` if connection successful, `false` otherwise
**Example**:
```cpp
VPNClient client;
if (client.connect("192.168.1.100", 8080)) {
    std::cout << "Connected to VPN server" << std::endl;
}
```

#### disconnect()

```cpp
void VPNClient::disconnect()
```
**Description**: Disconnects from the VPN server.
**Parameters**: None
**Returns**: None

#### sendData()

```cpp
bool VPNClient::sendData(const std::vector<uint8_t>& data)
```
**Description**: Sends data through the VPN tunnel.
**Parameters**:
- `data` (const std::vector<uint8_t>&): Data to send
**Returns**: `true` if data sent successfully, `false` otherwise

## Packet Handler API

### PacketHandler Class

Static utility class for packet processing.

```cpp
class PacketHandler {
public:
    // Packet encapsulation/decapsulation
    static VPNPacket encapsulatePacket(const std::vector<uint8_t>& ip_packet, 
                                       PacketType type = PacketType::DATA);
    static std::vector<uint8_t> decapsulatePacket(const VPNPacket& vpn_packet);
    
    // Packet validation
    static bool validateIPPacket(const std::vector<uint8_t>& packet);
    static uint16_t calculateIPChecksum(const std::vector<uint8_t>& header);
    
    // Routing and filtering
    static std::string extractDestinationIP(const std::vector<uint8_t>& ip_packet);
    static bool shouldFilterPacket(const std::vector<uint8_t>& packet, 
                                  const std::vector<PacketFilter::Rule>& rules);
};
```

### Key Methods

#### encapsulatePacket()

```cpp
static VPNPacket PacketHandler::encapsulatePacket(
    const std::vector<uint8_t>& ip_packet, 
    PacketType type = PacketType::DATA
)
```
**Description**: Encapsulates an IP packet into a VPN packet.
**Parameters**:
- `ip_packet` (const std::vector<uint8_t>&): Raw IP packet data
- `type` (PacketType): Type of VPN packet (default: DATA)
**Returns**: Encapsulated VPN packet
**Example**:
```cpp
std::vector<uint8_t> ip_data = {/* IP packet data */};
VPNPacket vpn_packet = PacketHandler::encapsulatePacket(ip_data);
```

#### decapsulatePacket()

```cpp
static std::vector<uint8_t> PacketHandler::decapsulatePacket(
    const VPNPacket& vpn_packet
)
```
**Description**: Extracts IP packet from VPN packet.
**Parameters**:
- `vpn_packet` (const VPNPacket&): VPN packet to decapsulate
**Returns**: Extracted IP packet data

#### validateIPPacket()

```cpp
static bool PacketHandler::validateIPPacket(
    const std::vector<uint8_t>& packet
)
```
**Description**: Validates an IP packet structure and checksum.
**Parameters**:
- `packet` (const std::vector<uint8_t>&): IP packet to validate
**Returns**: `true` if packet is valid, `false` otherwise

## Encryption API

### IEncryption Interface

Base interface for encryption implementations.

```cpp
class IEncryption {
public:
    virtual ~IEncryption() = default;
    virtual std::vector<uint8_t> encrypt(const std::vector<uint8_t>& data) = 0;
    virtual std::vector<uint8_t> decrypt(const std::vector<uint8_t>& data) = 0;
    virtual bool setKey(const std::string& key) = 0;
};
```

### VPNEncryption Class

High-level encryption wrapper.

```cpp
class VPNEncryption {
public:
    VPNEncryption(EncryptionType type, const std::string& key);
    
    EncryptedPacket encryptData(const std::vector<uint8_t>& data);
    std::vector<uint8_t> decryptData(const EncryptedPacket& encrypted_packet);
    
    bool verifyIntegrity(const EncryptedPacket& packet);
    void rotateKey(const std::string& new_key);
};
```

### Key Methods

#### encryptData()

```cpp
EncryptedPacket VPNEncryption::encryptData(
    const std::vector<uint8_t>& data
)
```
**Description**: Encrypts data and adds authentication.
**Parameters**:
- `data` (const std::vector<uint8_t>&): Data to encrypt
**Returns**: Encrypted packet with MAC
**Example**:
```cpp
VPNEncryption encryption(EncryptionType::SIMPLE_AES, "my_secret_key");
std::vector<uint8_t> data = {/* raw data */};
EncryptedPacket encrypted = encryption.encryptData(data);
```

#### decryptData()

```cpp
std::vector<uint8_t> VPNEncryption::decryptData(
    const EncryptedPacket& encrypted_packet
)
```
**Description**: Decrypts data and verifies authentication.
**Parameters**:
- `encrypted_packet` (const EncryptedPacket&): Encrypted packet to decrypt
**Returns**: Decrypted data
**Throws**: `VPNException` if decryption fails or MAC verification fails

## Configuration API

### ConfigManager Class

Manages configuration loading and validation.

```cpp
class ConfigManager {
public:
    static ServerConfig loadServerConfig(const std::string& filename);
    static ClientConfig loadClientConfig(const std::string& filename);
    
    static bool saveServerConfig(const ServerConfig& config, 
                                const std::string& filename);
    static bool saveClientConfig(const ClientConfig& config, 
                                const std::string& filename);
    
    static bool validateServerConfig(const ServerConfig& config);
    static bool validateClientConfig(const ClientConfig& config);
};
```

### Configuration Structures

#### ServerConfig

```cpp
struct ServerConfig {
    // Network settings
    int port = 8080;
    std::string bind_address = "0.0.0.0";
    int max_clients = 100;
    int keepalive_interval = 30;
    int connection_timeout = 300;
    
    // Security settings
    std::string encryption_type = "simple_aes";
    std::string encryption_key = "default_key";
    bool enable_authentication = true;
    
    // Performance settings
    int buffer_size = 8192;
    int max_packet_size = 1500;
    int thread_pool_size = 4;
    
    // Logging settings
    std::string log_level = "info";
    std::string log_file = "vpn_server.log";
    bool enable_console_output = true;
    
    // Firewall rules
    std::vector<std::string> firewall_rules;
};
```

#### ClientConfig

```cpp
struct ClientConfig {
    // Server connection
    std::string server_ip = "127.0.0.1";
    int server_port = 8080;
    int connection_timeout = 30;
    int reconnect_attempts = 3;
    int reconnect_delay = 5;
    
    // Security settings
    std::string encryption_type = "simple_aes";
    std::string encryption_key = "default_key";
    
    // Network settings
    std::string local_ip = "192.168.1.100";
    std::string subnet_mask = "255.255.255.0";
    int mtu = 1500;
    
    // Connection settings
    int keepalive_interval = 30;
    int max_idle_time = 300;
    
    // Performance settings
    int buffer_size = 8192;
    bool compression_enabled = false;
    
    // Logging settings
    std::string log_level = "info";
    std::string log_file = "vpn_client.log";
    bool enable_console_output = true;
};
```

## Logger API

### Logger Class

Thread-safe logging system.

```cpp
class Logger {
public:
    static Logger& getInstance();
    
    void initialize(const std::string& filename, LogLevel level);
    void setLogLevel(LogLevel level);
    
    void trace(const std::string& message, const char* file = "", int line = 0);
    void debug(const std::string& message, const char* file = "", int line = 0);
    void info(const std::string& message, const char* file = "", int line = 0);
    void warn(const std::string& message, const char* file = "", int line = 0);
    void error(const std::string& message, const char* file = "", int line = 0);
    void fatal(const std::string& message, const char* file = "", int line = 0);
    
    void error(VPNError error_code, const std::string& message, 
              const char* file = "", int line = 0);
    
    void flush();
    void close();
};
```

### Logging Macros

```cpp
#define LOG_TRACE(msg) Logger::getInstance().trace(msg, __FILE__, __LINE__)
#define LOG_DEBUG(msg) Logger::getInstance().debug(msg, __FILE__, __LINE__)
#define LOG_INFO(msg) Logger::getInstance().info(msg, __FILE__, __LINE__)
#define LOG_WARN(msg) Logger::getInstance().warn(msg, __FILE__, __LINE__)
#define LOG_ERROR(msg) Logger::getInstance().error(msg, __FILE__, __LINE__)
#define LOG_FATAL(msg) Logger::getInstance().fatal(msg, __FILE__, __LINE__)
```

### Usage Examples

```cpp
// Initialize logger
Logger::getInstance().initialize("app.log", LogLevel::INFO);

// Log messages
LOG_INFO("Application started");
LOG_WARN("Connection timeout detected");
LOG_ERROR("Failed to process packet");

// Log with error codes
Logger::getInstance().error(VPNError::SOCKET_ERROR, 
                           "Socket creation failed", __FILE__, __LINE__);
```

## Common Structures

### VPNHeader

```cpp
struct VPNHeader {
    uint32_t magic;        // Protocol magic number (VPN_MAGIC)
    uint32_t packet_type;  // PacketType enum value
    uint32_t data_length;  // Length of payload data
    uint32_t checksum;     // Header checksum
    uint64_t timestamp;    // Packet timestamp
};
```

### VPNPacket

```cpp
struct VPNPacket {
    VPNHeader header;
    std::vector<uint8_t> data;
    
    // Utility methods
    bool isValid() const;
    uint32_t calculateChecksum() const;
    void updateTimestamp();
};
```

### PacketType Enum

```cpp
enum class PacketType : uint32_t {
    DATA = 1,
    KEEPALIVE = 2,
    CONNECT = 3,
    DISCONNECT = 4,
    AUTH_REQUEST = 5,
    AUTH_RESPONSE = 6,
    ERROR_RESPONSE = 7
};
```

### VPNError Enum

```cpp
enum class VPNError {
    SUCCESS = 0,
    
    // Socket errors
    SOCKET_ERROR,
    BIND_ERROR,
    LISTEN_ERROR,
    ACCEPT_ERROR,
    CONNECT_ERROR,
    SEND_ERROR,
    RECV_ERROR,
    TIMEOUT_ERROR,
    
    // Configuration errors
    CONFIG_ERROR,
    CONFIG_FILE_NOT_FOUND,
    CONFIG_PARSE_ERROR,
    CONFIG_VALIDATION_ERROR,
    
    // Encryption errors
    ENCRYPTION_ERROR,
    ENCRYPTION_INIT_ERROR,
    ENCRYPTION_KEY_ERROR,
    DECRYPTION_ERROR,
    
    // Packet errors
    PACKET_ERROR,
    PACKET_INVALID,
    PACKET_TOO_LARGE,
    PACKET_CHECKSUM_ERROR,
    
    // Authentication errors
    AUTHENTICATION_ERROR,
    AUTH_FAILED,
    AUTH_TIMEOUT,
    
    // Memory errors
    MEMORY_ERROR,
    ALLOCATION_FAILED
};
```

## Error Handling

### VPNException Class

```cpp
class VPNException : public std::exception {
public:
    VPNException(VPNError error_code, const std::string& message);
    
    const char* what() const noexcept override;
    VPNError getErrorCode() const;
    const std::string& getMessage() const;
    
private:
    VPNError error_code_;
    std::string message_;
    std::string full_message_;
};
```

### Usage Example

```cpp
try {
    VPNClient client;
    if (!client.connect("192.168.1.100", 8080)) {
        throw VPNException(VPNError::CONNECT_ERROR, "Failed to connect to server");
    }
} catch (const VPNException& e) {
    LOG_ERROR("VPN Error: " + std::string(e.what()));
    // Handle specific error based on e.getErrorCode()
}
```

## Thread Safety

### Thread-Safe Classes

- **Logger**: All logging operations are thread-safe
- **VPNServer**: Client handling is done in separate threads
- **PacketHandler**: Static methods are thread-safe
- **EncryptionFactory**: Factory methods are thread-safe

### Non-Thread-Safe Classes

- **VPNClient**: Single-threaded usage recommended
- **ConfigManager**: Configuration loading should be done during initialization
- **Individual Encryption instances**: Use separate instances per thread

## Performance Considerations

### Memory Management

- Use `std::vector<uint8_t>` for packet data to ensure proper memory management
- Avoid frequent allocations in packet processing loops
- Use object pooling for frequently created/destroyed objects

### Network Optimization

- Batch small packets when possible
- Use appropriate buffer sizes based on network conditions
- Implement flow control for high-throughput scenarios

### Encryption Performance

- Choose encryption algorithms based on security vs. performance requirements
- Consider hardware acceleration when available
- Cache encryption contexts when processing multiple packets

## Integration Examples

### Custom Packet Processing

```cpp
class CustomPacketProcessor {
public:
    void processPacket(const VPNPacket& packet) {
        // Custom packet validation
        if (!validateCustomProtocol(packet.data)) {
            LOG_WARN("Invalid custom protocol packet");
            return;
        }
        
        // Extract and process data
        auto ip_packet = PacketHandler::decapsulatePacket(packet);
        
        // Apply custom routing logic
        std::string dest_ip = PacketHandler::extractDestinationIP(ip_packet);
        routeToDestination(dest_ip, ip_packet);
    }
    
private:
    bool validateCustomProtocol(const std::vector<uint8_t>& data);
    void routeToDestination(const std::string& ip, 
                           const std::vector<uint8_t>& packet);
};
```

### Custom Encryption Implementation

```cpp
class CustomEncryption : public IEncryption {
public:
    std::vector<uint8_t> encrypt(const std::vector<uint8_t>& data) override {
        // Implement custom encryption algorithm
        return encryptWithCustomAlgorithm(data);
    }
    
    std::vector<uint8_t> decrypt(const std::vector<uint8_t>& data) override {
        // Implement custom decryption algorithm
        return decryptWithCustomAlgorithm(data);
    }
    
    bool setKey(const std::string& key) override {
        // Set encryption key
        return setCustomKey(key);
    }
    
private:
    std::vector<uint8_t> encryptWithCustomAlgorithm(const std::vector<uint8_t>& data);
    std::vector<uint8_t> decryptWithCustomAlgorithm(const std::vector<uint8_t>& data);
    bool setCustomKey(const std::string& key);
};
```

This API documentation provides comprehensive coverage of the VPN implementation's public interfaces and usage patterns.