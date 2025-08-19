# C++ VPN Implementation

A comprehensive VPN (Virtual Private Network) implementation written in C++ with support for secure tunneling, encryption, and cross-platform compatibility.

## Features

- **Client-Server Architecture**: Robust VPN server and client implementations
- **Secure Communication**: Multiple encryption algorithms (XOR, AES)
- **Packet Handling**: Advanced packet encapsulation and routing
- **Configuration Management**: Flexible configuration system
- **Comprehensive Logging**: Multi-level logging with error handling
- **Cross-Platform**: Windows support with Winsock2
- **Performance Monitoring**: Built-in performance timers and statistics

## Project Structure

```
vpn/
├── src/
│   ├── vpn_server.cpp          # VPN server implementation
│   ├── vpn_client.cpp          # VPN client implementation
│   ├── vpn_common.h            # Common VPN protocol definitions
│   ├── packet_handler.h/.cpp   # Packet processing and routing
│   ├── vpn_config.h/.cpp       # Configuration management
│   ├── encryption.h/.cpp       # Encryption and security
│   └── logger.h/.cpp           # Logging and error handling
├── config/
│   ├── server.conf             # Server configuration
│   └── client.conf             # Client configuration
├── tests/
│   ├── test_packet_handler.cpp # Packet handler tests
│   └── test_encryption.cpp     # Encryption tests
├── build.bat                   # Windows build script
└── CMakeLists.txt             # CMake build configuration
```

## Requirements

- **Compiler**: C++17 compatible compiler (MSVC, GCC, Clang)
- **CMake**: Version 3.10 or higher
- **Platform**: Windows (Winsock2 support)
- **Dependencies**: Standard C++ library, Windows SDK

## Building the Project

### Windows (Using build.bat)

```bash
# Clone or download the project
cd vpn

# Run the build script
build.bat
```

### Manual Build with CMake

```bash
# Create build directory
mkdir build
cd build

# Configure the project
cmake ..

# Build the project
cmake --build . --config Release
```

## Configuration

### Server Configuration (server.conf)

```ini
[Network]
port=8080
bind_address=0.0.0.0
max_clients=100

[Security]
encryption_type=simple_aes
encryption_key=your_secret_key_here

[Logging]
log_level=info
log_file=vpn_server.log
```

### Client Configuration (client.conf)

```ini
[Server]
server_ip=127.0.0.1
server_port=8080

[Security]
encryption_type=simple_aes
encryption_key=your_secret_key_here

[Logging]
log_level=info
log_file=vpn_client.log
```

## Usage

### Starting the VPN Server

```bash
# Run the server with default configuration
./vpn_server

# Run with custom configuration
./vpn_server --config custom_server.conf
```

### Connecting with VPN Client

```bash
# Connect to server with default configuration
./vpn_client

# Connect with custom configuration
./vpn_client --config custom_client.conf
```

### Interactive Client Mode

The client supports interactive commands:
- `send <message>` - Send a message through the VPN tunnel
- `status` - Show connection status
- `stats` - Display connection statistics
- `quit` - Disconnect and exit

## Architecture Overview

### Core Components

1. **VPN Server (`vpn_server.cpp`)**
   - Handles multiple client connections
   - Manages packet routing between clients
   - Implements connection authentication
   - Provides keepalive functionality

2. **VPN Client (`vpn_client.cpp`)**
   - Establishes secure connection to server
   - Handles traffic tunneling
   - Supports interactive and automated modes
   - Manages connection lifecycle

3. **Packet Handler (`packet_handler.h/.cpp`)**
   - IP packet encapsulation/decapsulation
   - Packet validation and checksum verification
   - Traffic filtering and firewall rules
   - Packet fragmentation and reassembly

4. **Encryption Module (`encryption.h/.cpp`)**
   - Multiple encryption algorithms
   - Key derivation and management
   - Secure random number generation
   - Message authentication codes (MAC)

5. **Configuration System (`vpn_config.h/.cpp`)**
   - INI-style configuration parsing
   - Runtime configuration validation
   - Default value management
   - Configuration file generation

6. **Logging System (`logger.h/.cpp`)**
   - Multi-level logging (TRACE, DEBUG, INFO, WARN, ERROR, FATAL)
   - Thread-safe logging operations
   - File and console output
   - Performance monitoring

### Protocol Design

The VPN uses a custom protocol with the following packet structure:

```cpp
struct VPNHeader {
    uint32_t magic;        // Protocol identifier
    uint32_t packet_type;  // Packet type (DATA, KEEPALIVE, etc.)
    uint32_t data_length;  // Payload length
    uint32_t checksum;     // Header checksum
    uint64_t timestamp;    // Packet timestamp
};
```

## Security Features

- **Encryption**: Support for XOR and AES encryption
- **Authentication**: HMAC-based message authentication
- **Key Derivation**: PBKDF2 for secure key generation
- **Secure Memory**: Protected memory operations
- **Packet Validation**: Comprehensive packet integrity checks

## Testing

The project includes comprehensive test suites:

```bash
# Run packet handler tests
./test_packet_handler

# Run encryption tests
./test_encryption
```

## Performance Considerations

- **Multi-threading**: Server handles multiple clients concurrently
- **Memory Management**: Efficient buffer management
- **Network Optimization**: Minimized packet overhead
- **Logging Performance**: Asynchronous logging capabilities

## Troubleshooting

### Common Issues

1. **Connection Failed**
   - Check server is running and accessible
   - Verify firewall settings
   - Ensure correct IP/port configuration

2. **Encryption Errors**
   - Verify matching encryption keys
   - Check encryption type compatibility
   - Validate key format and length

3. **Build Issues**
   - Ensure C++17 compiler support
   - Check CMake version compatibility
   - Verify Windows SDK installation

### Debug Logging

Enable debug logging for detailed troubleshooting:

```ini
[Logging]
log_level=debug
log_file=debug.log
```

## Contributing

1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Add tests for new functionality
5. Submit a pull request

## License

This project is provided as-is for educational and research purposes.

## Disclaimer

This VPN implementation is designed for educational purposes and may not be suitable for production use without additional security hardening and testing.