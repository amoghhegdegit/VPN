#ifndef VPN_COMMON_H
#define VPN_COMMON_H

#include <cstdint>
#include <string>
#include <winsock2.h>

// VPN Protocol Constants
const uint32_t VPN_MAGIC = 0x56504E01; // "VPN" + version
const int BUFFER_SIZE = 4096;
const int MAX_PACKET_SIZE = 1500; // MTU size

// Packet Types
enum PacketType {
    PACKET_DATA = 1,
    PACKET_KEEPALIVE = 2,
    PACKET_CONNECT = 3,
    PACKET_DISCONNECT = 4,
    PACKET_AUTH = 5
};

// VPN Header Structure
struct VPNHeader {
    uint32_t magic;      // Magic number for protocol identification
    uint8_t type;        // Packet type
    uint8_t flags;       // Packet flags
    uint16_t length;     // Data length
    uint32_t sequence;   // Sequence number
    uint32_t timestamp;  // Timestamp
};

// VPN Packet Structure
struct VPNPacket {
    VPNHeader header;
    uint8_t data[MAX_PACKET_SIZE];
};

// Client Information Structure
struct ClientInfo {
    SOCKET socket;
    std::string ip_address;
    bool connected;
    uint32_t last_sequence;
    time_t last_activity;
};

// Encryption/Decryption Functions (Simple XOR for demonstration)
inline void encryptData(uint8_t* data, size_t length, const std::string& key) {
    for (size_t i = 0; i < length; ++i) {
        data[i] ^= key[i % key.length()];
    }
}

inline void decryptData(uint8_t* data, size_t length, const std::string& key) {
    // XOR encryption is symmetric
    encryptData(data, length, key);
}

// Utility Functions
inline uint32_t getCurrentTimestamp() {
    return static_cast<uint32_t>(time(nullptr));
}

inline VPNPacket createPacket(PacketType type, const uint8_t* data, uint16_t length) {
    VPNPacket packet;
    packet.header.magic = VPN_MAGIC;
    packet.header.type = type;
    packet.header.flags = 0;
    packet.header.length = length;
    packet.header.sequence = 0; // Will be set by sender
    packet.header.timestamp = getCurrentTimestamp();
    
    if (data && length > 0) {
        memcpy(packet.data, data, length);
    }
    
    return packet;
}

// Network utility functions
inline bool isValidIP(const std::string& ip) {
    struct sockaddr_in sa;
    int result = inet_pton(AF_INET, ip.c_str(), &(sa.sin_addr));
    return result != 0;
}

// Logging utility
inline void logMessage(const std::string& message) {
    time_t now = time(0);
    char* timeStr = ctime(&now);
    timeStr[strlen(timeStr) - 1] = '\0'; // Remove newline
    std::cout << "[" << timeStr << "] " << message << std::endl;
}

#endif // VPN_COMMON_H