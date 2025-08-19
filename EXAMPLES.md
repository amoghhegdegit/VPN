# VPN Usage Examples

This document provides practical examples of how to use the C++ VPN implementation.

## Basic Setup

### 1. Building the Project

```bash
# Windows - Using the provided build script
cd vpn
build.bat

# The executables will be created in the build/Release directory
```

### 2. Configuration Setup

Create your configuration files based on the provided templates:

```bash
# Copy and modify server configuration
cp server.conf my_server.conf

# Copy and modify client configuration
cp client.conf my_client.conf
```

## Example 1: Basic VPN Server

### Server Configuration (my_server.conf)

```ini
[Network]
port=8080
bind_address=0.0.0.0
max_clients=50
keepalive_interval=30
connection_timeout=300

[Security]
encryption_type=simple_aes
encryption_key=MySecretKey123456
enable_authentication=true

[Performance]
buffer_size=8192
max_packet_size=1500
thread_pool_size=4

[Logging]
log_level=info
log_file=server.log
enable_console_output=true

[Firewall]
rule1=allow,tcp,80
rule2=allow,tcp,443
rule3=deny,tcp,22
```

### Starting the Server

```bash
# Start with default configuration
./vpn_server

# Start with custom configuration
./vpn_server --config my_server.conf

# Expected output:
# [2024-01-15 10:30:00.123] [INFO] VPN Server started on port 8080
# [2024-01-15 10:30:00.124] [INFO] Waiting for client connections...
```

## Example 2: Basic VPN Client

### Client Configuration (my_client.conf)

```ini
[Server]
server_ip=127.0.0.1
server_port=8080
connection_timeout=30
reconnect_attempts=3
reconnect_delay=5

[Security]
encryption_type=simple_aes
encryption_key=MySecretKey123456

[Network]
local_ip=192.168.1.100
subnet_mask=255.255.255.0
mtu=1500

[Connection]
keepalive_interval=30
max_idle_time=300

[Performance]
buffer_size=8192
compression_enabled=false

[Logging]
log_level=info
log_file=client.log
enable_console_output=true
```

### Connecting the Client

```bash
# Connect with default configuration
./vpn_client

# Connect with custom configuration
./vpn_client --config my_client.conf

# Expected output:
# [2024-01-15 10:31:00.456] [INFO] Connecting to VPN server at 127.0.0.1:8080
# [2024-01-15 10:31:00.789] [INFO] Connected to VPN server at 127.0.0.1:8080
# [2024-01-15 10:31:00.790] [INFO] VPN tunnel established
```

## Example 3: Interactive Client Session

Once connected, the client enters interactive mode:

```
VPN Client Interactive Mode
Type 'help' for available commands

vpn> help
Available commands:
  send <message>  - Send a message through the VPN tunnel
  status         - Show connection status
  stats          - Display connection statistics
  ping           - Send a ping to the server
  reconnect      - Reconnect to the server
  quit           - Disconnect and exit

vpn> status
Connection Status:
  Server: 127.0.0.1:8080
  Status: Connected
  Uptime: 00:05:23
  Encryption: Simple AES

vpn> send Hello VPN Server!
Message sent: Hello VPN Server!

vpn> stats
Connection Statistics:
  Packets Sent: 15
  Packets Received: 12
  Bytes Sent: 1,024
  Bytes Received: 856
  Packet Loss: 0.0%
  Average Latency: 2.3ms

vpn> ping
Ping sent to server
Pong received from server (latency: 1.8ms)

vpn> quit
Disconnecting from VPN server...
Connection closed.
```

## Example 4: Multiple Clients

### Terminal 1 - Server
```bash
./vpn_server --config server.conf
```

### Terminal 2 - Client 1
```bash
./vpn_client --config client1.conf
```

### Terminal 3 - Client 2
```bash
./vpn_client --config client2.conf
```

### Server Output
```
[2024-01-15 10:30:00.123] [INFO] VPN Server started on port 8080
[2024-01-15 10:31:00.456] [INFO] New client connected from 127.0.0.1:52341
[2024-01-15 10:31:05.789] [INFO] New client connected from 127.0.0.1:52342
[2024-01-15 10:31:10.123] [INFO] Routing packet from client 1 to client 2
[2024-01-15 10:31:15.456] [INFO] Active clients: 2
```

## Example 5: Advanced Encryption Setup

### High-Security Configuration

```ini
[Security]
encryption_type=simple_aes
encryption_key=VeryLongAndSecureKey1234567890ABCDEF
hash_type=sha256
key_derivation=pbkdf2
key_iterations=10000
salt_length=32
iv_length=16
enable_mac=true
mac_algorithm=hmac_sha256
```

### Testing Encryption

```bash
# Run encryption tests
./test_encryption

# Expected output:
# [TEST] XOR Encryption: PASSED
# [TEST] Simple AES Encryption: PASSED
# [TEST] Hash Functions: PASSED
# [TEST] Key Derivation: PASSED
# [TEST] Secure Random: PASSED
# [TEST] Crypto Utils: PASSED
# [TEST] VPN Encryption Wrapper: PASSED
# All encryption tests passed!
```

## Example 6: Packet Filtering and Firewall

### Server Configuration with Firewall Rules

```ini
[Firewall]
# Allow HTTP and HTTPS traffic
rule1=allow,tcp,80
rule2=allow,tcp,443

# Allow DNS
rule3=allow,udp,53

# Block SSH (security)
rule4=deny,tcp,22

# Block FTP
rule5=deny,tcp,21

# Allow custom application port
rule6=allow,tcp,8080

# Default deny all other traffic
default_action=deny
```

### Testing Packet Handling

```bash
# Run packet handler tests
./test_packet_handler

# Expected output:
# [TEST] Packet Encapsulation: PASSED
# [TEST] Packet Decapsulation: PASSED
# [TEST] IP Validation: PASSED
# [TEST] Checksum Calculation: PASSED
# [TEST] Packet Filtering: PASSED
# All packet handler tests passed!
```

## Example 7: Performance Monitoring

### Enable Performance Logging

```ini
[Logging]
log_level=debug
performance_logging=true
log_file=performance.log
```

### Performance Output

```
[2024-01-15 10:35:00.123] [PERF] Packet processing time: 0.5ms
[2024-01-15 10:35:00.124] [PERF] Encryption time: 0.2ms
[2024-01-15 10:35:00.125] [PERF] Network send time: 1.1ms
[2024-01-15 10:35:05.000] [INFO] Performance summary (last 5s):
  - Average packet processing: 0.6ms
  - Peak processing time: 2.1ms
  - Packets processed: 1,247
  - Throughput: 249.4 packets/second
```

## Example 8: Error Handling and Recovery

### Client with Auto-Reconnect

```ini
[Connection]
reconnect_attempts=5
reconnect_delay=10
max_idle_time=60
keepalive_interval=15
```

### Error Scenarios

```bash
# Simulate network interruption
# Client output:
[2024-01-15 10:40:00.123] [WARN] Connection lost to server
[2024-01-15 10:40:00.124] [INFO] Attempting reconnection (1/5)
[2024-01-15 10:40:10.234] [INFO] Reconnection successful
[2024-01-15 10:40:10.235] [INFO] VPN tunnel re-established
```

## Example 9: Custom Build Targets

### Using CMake Targets

```bash
# Build specific components
cmake --build . --target vpn_server
cmake --build . --target vpn_client
cmake --build . --target test_encryption

# Run tests
cmake --build . --target test

# Install binaries
cmake --build . --target install

# Create package
cmake --build . --target package
```

## Example 10: Debugging and Troubleshooting

### Debug Configuration

```ini
[Logging]
log_level=trace
log_file=debug.log
enable_console_output=true
log_packet_contents=true
log_encryption_details=true
```

### Debug Output

```
[2024-01-15 10:45:00.123] [TRACE] Received packet: type=DATA, length=64
[2024-01-15 10:45:00.124] [TRACE] Packet contents: 48656c6c6f20576f726c64
[2024-01-15 10:45:00.125] [TRACE] Decryption successful
[2024-01-15 10:45:00.126] [TRACE] Routing packet to client ID: 2
[2024-01-15 10:45:00.127] [TRACE] Packet sent successfully
```

## Best Practices

1. **Security**
   - Use strong encryption keys (minimum 32 characters)
   - Enable authentication and MAC verification
   - Regularly rotate encryption keys
   - Use firewall rules to restrict traffic

2. **Performance**
   - Adjust buffer sizes based on network conditions
   - Monitor packet loss and latency
   - Use appropriate thread pool sizes
   - Enable compression for large data transfers

3. **Reliability**
   - Configure appropriate timeouts
   - Enable auto-reconnection
   - Monitor connection health with keepalives
   - Implement proper error handling

4. **Monitoring**
   - Use appropriate log levels for different environments
   - Monitor performance metrics
   - Set up log rotation for long-running servers
   - Track connection statistics

## Common Issues and Solutions

### Issue: Connection Refused
```
Solution: Check if server is running and firewall allows connections
```

### Issue: Encryption Mismatch
```
Solution: Ensure client and server use same encryption type and key
```

### Issue: High Latency
```
Solution: Adjust buffer sizes and check network conditions
```

### Issue: Memory Leaks
```
Solution: Monitor with debug builds and check resource cleanup
```