#include <iostream>
#include <thread>
#include <vector>
#include <map>
#include <mutex>
#include <cstring>
#include <winsock2.h>
#include <ws2tcpip.h>
#include "vpn_common.h"
#include "packet_handler.h"
#include "vpn_config.h"
#include "encryption.h"
#include "logger.h"

#pragma comment(lib, "ws2_32.lib")

class VPNServer {
private:
    SOCKET server_socket;
    std::vector<std::thread> client_threads;
    std::map<SOCKET, ClientInfo> clients;
    std::mutex clients_mutex;
    bool running;
    int port;

public:
    VPNServer(int port = 8080) : port(port), running(false) {
        WSADATA wsaData;
        if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
            Logger::getInstance().error(VPNError::SOCKET_ERROR, "WSAStartup failed", __FILE__, __LINE__);
            throw std::runtime_error("WSAStartup failed");
        }
    }

    ~VPNServer() {
        stop();
        WSACleanup();
    }

    bool start() {
        server_socket = socket(AF_INET, SOCK_STREAM, 0);
        if (server_socket == INVALID_SOCKET) {
            Logger::getInstance().error(VPNError::SOCKET_ERROR, "Socket creation failed", __FILE__, __LINE__);
            return false;
        }

        sockaddr_in server_addr;
        server_addr.sin_family = AF_INET;
        server_addr.sin_addr.s_addr = INADDR_ANY;
        server_addr.sin_port = htons(port);

        if (bind(server_socket, (sockaddr*)&server_addr, sizeof(server_addr)) == SOCKET_ERROR) {
            Logger::getInstance().error(VPNError::BIND_ERROR, "Bind failed on port " + std::to_string(port), __FILE__, __LINE__);
            closesocket(server_socket);
            return false;
        }

        if (listen(server_socket, SOMAXCONN) == SOCKET_ERROR) {
            Logger::getInstance().error(VPNError::LISTEN_ERROR, "Listen failed", __FILE__, __LINE__);
            closesocket(server_socket);
            return false;
        }

        running = true;
        Logger::getInstance().info("VPN Server started on port " + std::to_string(port), __FILE__, __LINE__);

        // Accept connections in a separate thread
        std::thread accept_thread(&VPNServer::acceptConnections, this);
        accept_thread.detach();

        return true;
    }

    void stop() {
        running = false;
        if (server_socket != INVALID_SOCKET) {
            closesocket(server_socket);
        }
        
        // Close all client connections
        std::lock_guard<std::mutex> lock(clients_mutex);
        for (auto& client : clients) {
            closesocket(client.first);
        }
        clients.clear();
    }

private:
    void acceptConnections() {
        while (running) {
            sockaddr_in client_addr;
            int client_addr_len = sizeof(client_addr);
            SOCKET client_socket = accept(server_socket, (sockaddr*)&client_addr, &client_addr_len);
            
            if (client_socket == INVALID_SOCKET) {
                if (running) {
                    std::cerr << "Accept failed: " << WSAGetLastError() << std::endl;
                }
                continue;
            }

            // Get client IP
            char client_ip[INET_ADDRSTRLEN];
            inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, INET_ADDRSTRLEN);
            
            std::cout << "New client connected: " << client_ip << std::endl;

            // Add client to the map
            {
                std::lock_guard<std::mutex> lock(clients_mutex);
                clients[client_socket] = {client_socket, std::string(client_ip), true};
            }

            // Handle client in a separate thread
            std::thread client_thread(&VPNServer::handleClient, this, client_socket);
            client_thread.detach();
        }
    }

    void handleClient(SOCKET client_socket) {
        char buffer[BUFFER_SIZE];
        
        while (running) {
            int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
            
            if (bytes_received <= 0) {
                std::cout << "Client disconnected" << std::endl;
                break;
            }

            // Process VPN packet
            VPNPacket* packet = reinterpret_cast<VPNPacket*>(buffer);
            
            if (packet->header.magic != VPN_MAGIC) {
                std::cerr << "Invalid packet magic" << std::endl;
                continue;
            }

            switch (packet->header.type) {
                case PACKET_DATA:
                    routePacket(client_socket, packet, bytes_received);
                    break;
                case PACKET_KEEPALIVE:
                    sendKeepalive(client_socket);
                    break;
                case PACKET_DISCONNECT:
                    std::cout << "Client requested disconnect" << std::endl;
                    goto cleanup;
                default:
                    std::cerr << "Unknown packet type: " << packet->header.type << std::endl;
            }
        }

    cleanup:
        // Remove client from map
        {
            std::lock_guard<std::mutex> lock(clients_mutex);
            clients.erase(client_socket);
        }
        closesocket(client_socket);
    }

    void routePacket(SOCKET sender_socket, VPNPacket* packet, int packet_size) {
        // Simple routing: forward to all other clients
        std::lock_guard<std::mutex> lock(clients_mutex);
        
        for (auto& client : clients) {
            if (client.first != sender_socket && client.second.connected) {
                int sent = send(client.first, reinterpret_cast<char*>(packet), packet_size, 0);
                if (sent == SOCKET_ERROR) {
                    std::cerr << "Failed to forward packet to client" << std::endl;
                    client.second.connected = false;
                }
            }
        }
    }

    void sendKeepalive(SOCKET client_socket) {
        VPNPacket keepalive;
        keepalive.header.magic = VPN_MAGIC;
        keepalive.header.type = PACKET_KEEPALIVE;
        keepalive.header.length = 0;
        
        send(client_socket, reinterpret_cast<char*>(&keepalive), sizeof(VPNHeader), 0);
    }
};

int main(int argc, char* argv[]) {
    int port = 8080;
    
    if (argc > 1) {
        port = std::atoi(argv[1]);
    }

    try {
        VPNServer server(port);
        
        if (!server.start()) {
            std::cerr << "Failed to start VPN server" << std::endl;
            return 1;
        }

        std::cout << "VPN Server running. Press Enter to stop..." << std::endl;
        std::cin.get();
        
        server.stop();
        std::cout << "VPN Server stopped." << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}