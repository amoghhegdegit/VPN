#ifndef PACKET_HANDLER_H
#define PACKET_HANDLER_H

#include <cstdint>
#include <vector>
#include <memory>
#include "vpn_common.h"

// IP Header Structure (simplified)
struct IPHeader {
    uint8_t version_ihl;     // Version (4 bits) + Internet header length (4 bits)
    uint8_t type_of_service; // Type of service
    uint16_t total_length;   // Total length
    uint16_t identification; // Identification
    uint16_t flags_fragment; // Flags (3 bits) + Fragment offset (13 bits)
    uint8_t ttl;            // Time to live
    uint8_t protocol;       // Protocol
    uint16_t checksum;      // Header checksum
    uint32_t source_addr;   // Source address
    uint32_t dest_addr;     // Destination address
};

// TCP Header Structure (simplified)
struct TCPHeader {
    uint16_t source_port;    // Source port
    uint16_t dest_port;      // Destination port
    uint32_t sequence;       // Sequence number
    uint32_t acknowledgment; // Acknowledgment number
    uint8_t data_offset;     // Data offset
    uint8_t flags;          // TCP flags
    uint16_t window;        // Window size
    uint16_t checksum;      // Checksum
    uint16_t urgent_ptr;    // Urgent pointer
};

// UDP Header Structure
struct UDPHeader {
    uint16_t source_port; // Source port
    uint16_t dest_port;   // Destination port
    uint16_t length;      // UDP length
    uint16_t checksum;    // Checksum
};

class PacketHandler {
public:
    // Encapsulate raw IP packet into VPN packet
    static VPNPacket encapsulateIPPacket(const uint8_t* ip_packet, size_t length);
    
    // Decapsulate VPN packet to extract IP packet
    static std::vector<uint8_t> decapsulateVPNPacket(const VPNPacket& vpn_packet);
    
    // Create a VPN tunnel packet with routing information
    static VPNPacket createTunnelPacket(const uint8_t* data, size_t length, 
                                       uint32_t src_ip, uint32_t dest_ip);
    
    // Extract routing information from VPN packet
    static bool extractRoutingInfo(const VPNPacket& packet, uint32_t& src_ip, uint32_t& dest_ip);
    
    // Validate IP packet structure
    static bool validateIPPacket(const uint8_t* packet, size_t length);
    
    // Calculate IP checksum
    static uint16_t calculateIPChecksum(const IPHeader* ip_header);
    
    // Parse IP packet and extract information
    static bool parseIPPacket(const uint8_t* packet, size_t length, 
                             uint32_t& src_ip, uint32_t& dest_ip, 
                             uint8_t& protocol, uint16_t& payload_length);
    
    // Create synthetic IP packet for testing
    static std::vector<uint8_t> createTestIPPacket(uint32_t src_ip, uint32_t dest_ip, 
                                                   const std::string& payload);
    
    // Fragment large packets if needed
    static std::vector<VPNPacket> fragmentPacket(const uint8_t* data, size_t length);
    
    // Reassemble fragmented packets
    static std::vector<uint8_t> reassemblePackets(const std::vector<VPNPacket>& fragments);
    
    // Convert IP address to string
    static std::string ipToString(uint32_t ip_addr);
    
    // Convert string to IP address
    static uint32_t stringToIP(const std::string& ip_str);
    
private:
    // Helper function to calculate checksum
    static uint16_t calculateChecksum(const uint8_t* data, size_t length);
    
    // Helper function to swap byte order
    static uint16_t htons_custom(uint16_t hostshort);
    static uint32_t htonl_custom(uint32_t hostlong);
    static uint16_t ntohs_custom(uint16_t netshort);
    static uint32_t ntohl_custom(uint32_t netlong);
};

// Packet statistics structure
struct PacketStats {
    uint64_t packets_sent;
    uint64_t packets_received;
    uint64_t bytes_sent;
    uint64_t bytes_received;
    uint64_t packets_dropped;
    uint64_t checksum_errors;
    
    PacketStats() : packets_sent(0), packets_received(0), bytes_sent(0), 
                   bytes_received(0), packets_dropped(0), checksum_errors(0) {}
};

// Packet filter for basic firewall functionality
class PacketFilter {
public:
    struct FilterRule {
        uint32_t src_ip;
        uint32_t src_mask;
        uint32_t dest_ip;
        uint32_t dest_mask;
        uint16_t src_port;
        uint16_t dest_port;
        uint8_t protocol;
        bool allow; // true = allow, false = block
    };
    
    void addRule(const FilterRule& rule);
    bool shouldAllowPacket(const uint8_t* ip_packet, size_t length);
    void clearRules();
    size_t getRuleCount() const;
    
private:
    std::vector<FilterRule> rules;
    bool matchesRule(const FilterRule& rule, uint32_t src_ip, uint32_t dest_ip, 
                    uint16_t src_port, uint16_t dest_port, uint8_t protocol);
};

#endif // PACKET_HANDLER_H