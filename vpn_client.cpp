#include <iostream>
#include <thread>
#include <atomic>
#include <chrono>
#include <cstring>
#include <winsock2.h>
#include <ws2tcpip.h>
#include "vpn_common.h"
#include "packet_handler.h"
#include "vpn_config.h"
#include "encryption.h"
#include "logger.h"

#pragma comment(lib, "ws2_32.lib")

class VPNClient {
private:
    SOCKET client_socket;
    std::string server_ip;
    int server_port;
    std::atomic<bool> connected;
    std::atomic<bool> running;
    std::thread receive_thread;
    std::thread keepalive_thread;
    uint32_t sequence_number;
    std::string encryption_key;

public:
    VPNClient(const std::string& server_ip, int server_port, const std::string& key = "default_key") 
        : server_ip(server_ip), server_port(server_port), connected(false), running(false), 
          sequence_number(0), encryption_key(key) {
        WSADATA wsaData;
        if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
            Logger::getInstance().error(VPNError::SOCKET_ERROR, "WSAStartup failed", __FILE__, __LINE__);
            throw std::runtime_error("WSAStartup failed");
        }
    }

    ~VPNClient() {
        disconnect();
        WSACleanup();
    }

    bool connect() {
        client_socket = socket(AF_INET, SOCK_STREAM, 0);
        if (client_socket == INVALID_SOCKET) {
            Logger::getInstance().error(VPNError::SOCKET_ERROR, "Socket creation failed", __FILE__, __LINE__);
            return false;
        }

        sockaddr_in server_addr;
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(server_port);
        
        if (inet_pton(AF_INET, server_ip.c_str(), &server_addr.sin_addr) <= 0) {
            std::cerr << "Invalid server IP address" << std::endl;
            closesocket(client_socket);
            return false;
        }

        if (::connect(client_socket, (sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
            Logger::getInstance().error(VPNError::CONNECT_ERROR, "Connection failed to " + server_ip + ":" + std::to_string(server_port), __FILE__, __LINE__);
            closesocket(client_socket);
            return false;
        }

        connected = true;
        running = true;
        
        Logger::getInstance().info("Connected to VPN server at " + server_ip + ":" + std::to_string(server_port), __FILE__, __LINE__);

        // Send connection packet
        sendConnectPacket();

        // Start receive thread
        receive_thread = std::thread(&VPNClient::receiveLoop, this);
        
        // Start keepalive thread
        keepalive_thread = std::thread(&VPNClient::keepaliveLoop, this);

        return true;
    }

    void disconnect() {
        if (connected) {
            sendDisconnectPacket();
            connected = false;
        }
        
        running = false;
        
        if (client_socket != INVALID_SOCKET) {
            closesocket(client_socket);
            client_socket = INVALID_SOCKET;
        }

        if (receive_thread.joinable()) {
            receive_thread.join();
        }
        
        if (keepalive_thread.joinable()) {
            keepalive_thread.join();
        }
        
        logMessage("Disconnected from VPN server");
    }

    bool sendData(const uint8_t* data, size_t length) {
        if (!connected || length > MAX_PACKET_SIZE) {
            return false;
        }

        VPNPacket packet = createPacket(PACKET_DATA, data, static_cast<uint16_t>(length));
        packet.header.sequence = ++sequence_number;
        
        // Encrypt data
        encryptData(packet.data, length, encryption_key);
        
        int total_size = sizeof(VPNHeader) + length;
        int sent = send(client_socket, reinterpret_cast<char*>(&packet), total_size, 0);
        
        if (sent == SOCKET_ERROR) {
            std::cerr << "Failed to send data: " << WSAGetLastError() << std::endl;
            return false;
        }
        
        return true;
    }

    bool isConnected() const {
        return connected;
    }

    void runInteractiveMode() {
        std::cout << "VPN Client Interactive Mode\n";
        std::cout << "Commands:\n";
        std::cout << "  send <message> - Send a message through VPN\n";
        std::cout << "  status - Show connection status\n";
        std::cout << "  quit - Disconnect and exit\n\n";

        std::string input;
        while (connected && std::getline(std::cin, input)) {
            if (input.empty()) continue;
            
            if (input == "quit") {
                break;
            } else if (input == "status") {
                std::cout << "Status: " << (connected ? "Connected" : "Disconnected") << std::endl;
                std::cout << "Server: " << server_ip << ":" << server_port << std::endl;
                std::cout << "Sequence: " << sequence_number << std::endl;
            } else if (input.substr(0, 5) == "send ") {
                std::string message = input.substr(5);
                if (sendData(reinterpret_cast<const uint8_t*>(message.c_str()), message.length())) {
                    std::cout << "Message sent: " << message << std::endl;
                } else {
                    std::cout << "Failed to send message" << std::endl;
                }
            } else {
                std::cout << "Unknown command. Type 'quit' to exit." << std::endl;
            }
        }
    }

private:
    void receiveLoop() {
        char buffer[BUFFER_SIZE];
        
        while (running && connected) {
            int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
            
            if (bytes_received <= 0) {
                if (running) {
                    logMessage("Connection lost to server");
                    connected = false;
                }
                break;
            }

            processReceivedData(buffer, bytes_received);
        }
    }

    void processReceivedData(char* buffer, int length) {
        if (length < sizeof(VPNHeader)) {
            return;
        }

        VPNPacket* packet = reinterpret_cast<VPNPacket*>(buffer);
        
        if (packet->header.magic != VPN_MAGIC) {
            std::cerr << "Invalid packet magic" << std::endl;
            return;
        }

        switch (packet->header.type) {
            case PACKET_DATA: {
                // Decrypt data
                decryptData(packet->data, packet->header.length, encryption_key);
                
                // Process received data
                std::string message(reinterpret_cast<char*>(packet->data), packet->header.length);
                logMessage("Received: " + message);
                break;
            }
            case PACKET_KEEPALIVE:
                // Keepalive received, connection is alive
                break;
            case PACKET_DISCONNECT:
                logMessage("Server requested disconnect");
                connected = false;
                break;
            default:
                std::cerr << "Unknown packet type: " << packet->header.type << std::endl;
        }
    }

    void keepaliveLoop() {
        while (running && connected) {
            std::this_thread::sleep_for(std::chrono::seconds(30));
            
            if (connected) {
                sendKeepalive();
            }
        }
    }

    void sendConnectPacket() {
        VPNPacket packet = createPacket(PACKET_CONNECT, nullptr, 0);
        packet.header.sequence = ++sequence_number;
        
        send(client_socket, reinterpret_cast<char*>(&packet), sizeof(VPNHeader), 0);
        logMessage("Connection packet sent");
    }

    void sendDisconnectPacket() {
        VPNPacket packet = createPacket(PACKET_DISCONNECT, nullptr, 0);
        packet.header.sequence = ++sequence_number;
        
        send(client_socket, reinterpret_cast<char*>(&packet), sizeof(VPNHeader), 0);
        logMessage("Disconnect packet sent");
    }

    void sendKeepalive() {
        VPNPacket packet = createPacket(PACKET_KEEPALIVE, nullptr, 0);
        packet.header.sequence = ++sequence_number;
        
        int sent = send(client_socket, reinterpret_cast<char*>(&packet), sizeof(VPNHeader), 0);
        if (sent == SOCKET_ERROR) {
            logMessage("Keepalive failed, connection may be lost");
            connected = false;
        }
    }
};

int main(int argc, char* argv[]) {
    std::string server_ip = "127.0.0.1";
    int server_port = 8080;
    std::string encryption_key = "my_secret_key";
    
    if (argc > 1) {
        server_ip = argv[1];
    }
    if (argc > 2) {
        server_port = std::atoi(argv[2]);
    }
    if (argc > 3) {
        encryption_key = argv[3];
    }

    try {
        VPNClient client(server_ip, server_port, encryption_key);
        
        if (!client.connect()) {
            std::cerr << "Failed to connect to VPN server" << std::endl;
            return 1;
        }

        // Run interactive mode
        client.runInteractiveMode();
        
        client.disconnect();
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}