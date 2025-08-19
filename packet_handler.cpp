#include "packet_handler.h"
#include <cstring>
#include <iostream>
#include <sstream>
#include <winsock2.h>
#include <ws2tcpip.h>

// Encapsulate raw IP packet into VPN packet
VPNPacket PacketHandler::encapsulateIPPacket(const uint8_t* ip_packet, size_t length) {
    VPNPacket vpn_packet;
    
    // Initialize VPN header
    vpn_packet.header.magic = VPN_MAGIC;
    vpn_packet.header.type = PACKET_DATA;
    vpn_packet.header.flags = 0;
    vpn_packet.header.length = static_cast<uint16_t>(length);
    vpn_packet.header.sequence = 0; // Will be set by caller
    vpn_packet.header.timestamp = getCurrentTimestamp();
    
    // Copy IP packet data
    if (length <= MAX_PACKET_SIZE) {
        memcpy(vpn_packet.data, ip_packet, length);
    } else {
        // Truncate if too large
        memcpy(vpn_packet.data, ip_packet, MAX_PACKET_SIZE);
        vpn_packet.header.length = MAX_PACKET_SIZE;
    }
    
    return vpn_packet;
}

// Decapsulate VPN packet to extract IP packet
std::vector<uint8_t> PacketHandler::decapsulateVPNPacket(const VPNPacket& vpn_packet) {
    std::vector<uint8_t> ip_packet;
    
    if (vpn_packet.header.magic != VPN_MAGIC || 
        vpn_packet.header.type != PACKET_DATA) {
        return ip_packet; // Return empty vector on error
    }
    
    // Extract IP packet data
    ip_packet.resize(vpn_packet.header.length);
    memcpy(ip_packet.data(), vpn_packet.data, vpn_packet.header.length);
    
    return ip_packet;
}

// Create a VPN tunnel packet with routing information
VPNPacket PacketHandler::createTunnelPacket(const uint8_t* data, size_t length, 
                                           uint32_t src_ip, uint32_t dest_ip) {
    VPNPacket packet;
    
    // Create custom header with routing info
    packet.header.magic = VPN_MAGIC;
    packet.header.type = PACKET_DATA;
    packet.header.flags = 0x01; // Flag indicating routing info present
    packet.header.sequence = 0;
    packet.header.timestamp = getCurrentTimestamp();
    
    // Pack routing info at the beginning of data
    uint32_t* routing_info = reinterpret_cast<uint32_t*>(packet.data);
    routing_info[0] = htonl_custom(src_ip);
    routing_info[1] = htonl_custom(dest_ip);
    
    // Copy actual data after routing info
    size_t available_space = MAX_PACKET_SIZE - 8; // 8 bytes for routing info
    size_t copy_length = (length <= available_space) ? length : available_space;
    
    memcpy(packet.data + 8, data, copy_length);
    packet.header.length = static_cast<uint16_t>(copy_length + 8);
    
    return packet;
}

// Extract routing information from VPN packet
bool PacketHandler::extractRoutingInfo(const VPNPacket& packet, uint32_t& src_ip, uint32_t& dest_ip) {
    if (packet.header.magic != VPN_MAGIC || 
        packet.header.type != PACKET_DATA ||
        !(packet.header.flags & 0x01) ||
        packet.header.length < 8) {
        return false;
    }
    
    const uint32_t* routing_info = reinterpret_cast<const uint32_t*>(packet.data);
    src_ip = ntohl_custom(routing_info[0]);
    dest_ip = ntohl_custom(routing_info[1]);
    
    return true;
}

// Validate IP packet structure
bool PacketHandler::validateIPPacket(const uint8_t* packet, size_t length) {
    if (length < sizeof(IPHeader)) {
        return false;
    }
    
    const IPHeader* ip_header = reinterpret_cast<const IPHeader*>(packet);
    
    // Check IP version (should be 4)
    uint8_t version = (ip_header->version_ihl >> 4) & 0x0F;
    if (version != 4) {
        return false;
    }
    
    // Check header length
    uint8_t ihl = ip_header->version_ihl & 0x0F;
    if (ihl < 5 || ihl * 4 > length) {
        return false;
    }
    
    // Check total length
    uint16_t total_length = ntohs_custom(ip_header->total_length);
    if (total_length > length) {
        return false;
    }
    
    return true;
}

// Calculate IP checksum
uint16_t PacketHandler::calculateIPChecksum(const IPHeader* ip_header) {
    const uint16_t* header = reinterpret_cast<const uint16_t*>(ip_header);
    uint32_t sum = 0;
    
    // Calculate checksum for header (excluding checksum field)
    for (int i = 0; i < 10; ++i) {
        if (i != 5) { // Skip checksum field
            sum += ntohs_custom(header[i]);
        }
    }
    
    // Add carry
    while (sum >> 16) {
        sum = (sum & 0xFFFF) + (sum >> 16);
    }
    
    return static_cast<uint16_t>(~sum);
}

// Parse IP packet and extract information
bool PacketHandler::parseIPPacket(const uint8_t* packet, size_t length, 
                                 uint32_t& src_ip, uint32_t& dest_ip, 
                                 uint8_t& protocol, uint16_t& payload_length) {
    if (!validateIPPacket(packet, length)) {
        return false;
    }
    
    const IPHeader* ip_header = reinterpret_cast<const IPHeader*>(packet);
    
    src_ip = ntohl_custom(ip_header->source_addr);
    dest_ip = ntohl_custom(ip_header->dest_addr);
    protocol = ip_header->protocol;
    
    uint8_t ihl = ip_header->version_ihl & 0x0F;
    uint16_t total_length = ntohs_custom(ip_header->total_length);
    payload_length = total_length - (ihl * 4);
    
    return true;
}

// Create synthetic IP packet for testing
std::vector<uint8_t> PacketHandler::createTestIPPacket(uint32_t src_ip, uint32_t dest_ip, 
                                                       const std::string& payload) {
    std::vector<uint8_t> packet;
    
    size_t header_size = sizeof(IPHeader);
    size_t total_size = header_size + payload.length();
    packet.resize(total_size);
    
    IPHeader* ip_header = reinterpret_cast<IPHeader*>(packet.data());
    
    // Fill IP header
    ip_header->version_ihl = 0x45; // Version 4, IHL 5 (20 bytes)
    ip_header->type_of_service = 0;
    ip_header->total_length = htons_custom(static_cast<uint16_t>(total_size));
    ip_header->identification = htons_custom(12345);
    ip_header->flags_fragment = 0;
    ip_header->ttl = 64;
    ip_header->protocol = 1; // ICMP
    ip_header->checksum = 0; // Will be calculated
    ip_header->source_addr = htonl_custom(src_ip);
    ip_header->dest_addr = htonl_custom(dest_ip);
    
    // Calculate and set checksum
    ip_header->checksum = htons_custom(calculateIPChecksum(ip_header));
    
    // Copy payload
    memcpy(packet.data() + header_size, payload.c_str(), payload.length());
    
    return packet;
}

// Fragment large packets if needed
std::vector<VPNPacket> PacketHandler::fragmentPacket(const uint8_t* data, size_t length) {
    std::vector<VPNPacket> fragments;
    
    size_t max_fragment_size = MAX_PACKET_SIZE - 4; // Reserve 4 bytes for fragment info
    size_t offset = 0;
    uint16_t fragment_id = 0;
    
    while (offset < length) {
        VPNPacket fragment;
        fragment.header.magic = VPN_MAGIC;
        fragment.header.type = PACKET_DATA;
        fragment.header.flags = 0x02; // Fragment flag
        fragment.header.sequence = 0;
        fragment.header.timestamp = getCurrentTimestamp();
        
        size_t fragment_size = std::min(max_fragment_size, length - offset);
        
        // Add fragment info
        uint16_t* frag_info = reinterpret_cast<uint16_t*>(fragment.data);
        frag_info[0] = htons_custom(fragment_id++);
        frag_info[1] = htons_custom(static_cast<uint16_t>(offset));
        
        // Copy fragment data
        memcpy(fragment.data + 4, data + offset, fragment_size);
        fragment.header.length = static_cast<uint16_t>(fragment_size + 4);
        
        fragments.push_back(fragment);
        offset += fragment_size;
    }
    
    return fragments;
}

// Reassemble fragmented packets
std::vector<uint8_t> PacketHandler::reassemblePackets(const std::vector<VPNPacket>& fragments) {
    std::vector<uint8_t> reassembled;
    
    if (fragments.empty()) {
        return reassembled;
    }
    
    // Calculate total size
    size_t total_size = 0;
    for (const auto& fragment : fragments) {
        if (fragment.header.length > 4) {
            total_size += fragment.header.length - 4;
        }
    }
    
    reassembled.resize(total_size);
    
    // Reassemble fragments
    for (const auto& fragment : fragments) {
        if (fragment.header.flags & 0x02 && fragment.header.length > 4) {
            const uint16_t* frag_info = reinterpret_cast<const uint16_t*>(fragment.data);
            uint16_t offset = ntohs_custom(frag_info[1]);
            size_t data_size = fragment.header.length - 4;
            
            if (offset + data_size <= total_size) {
                memcpy(reassembled.data() + offset, fragment.data + 4, data_size);
            }
        }
    }
    
    return reassembled;
}

// Convert IP address to string
std::string PacketHandler::ipToString(uint32_t ip_addr) {
    struct in_addr addr;
    addr.s_addr = htonl_custom(ip_addr);
    
    char ip_str[INET_ADDRSTRLEN];
    if (inet_ntop(AF_INET, &addr, ip_str, INET_ADDRSTRLEN)) {
        return std::string(ip_str);
    }
    
    return "0.0.0.0";
}

// Convert string to IP address
uint32_t PacketHandler::stringToIP(const std::string& ip_str) {
    struct in_addr addr;
    if (inet_pton(AF_INET, ip_str.c_str(), &addr) == 1) {
        return ntohl_custom(addr.s_addr);
    }
    
    return 0;
}

// Helper function to calculate checksum
uint16_t PacketHandler::calculateChecksum(const uint8_t* data, size_t length) {
    uint32_t sum = 0;
    const uint16_t* ptr = reinterpret_cast<const uint16_t*>(data);
    
    // Sum all 16-bit words
    while (length > 1) {
        sum += *ptr++;
        length -= 2;
    }
    
    // Add odd byte if present
    if (length == 1) {
        sum += *reinterpret_cast<const uint8_t*>(ptr);
    }
    
    // Add carry
    while (sum >> 16) {
        sum = (sum & 0xFFFF) + (sum >> 16);
    }
    
    return static_cast<uint16_t>(~sum);
}

// Helper functions for byte order conversion
uint16_t PacketHandler::htons_custom(uint16_t hostshort) {
    return ((hostshort & 0xFF) << 8) | ((hostshort >> 8) & 0xFF);
}

uint32_t PacketHandler::htonl_custom(uint32_t hostlong) {
    return ((hostlong & 0xFF) << 24) | 
           (((hostlong >> 8) & 0xFF) << 16) | 
           (((hostlong >> 16) & 0xFF) << 8) | 
           ((hostlong >> 24) & 0xFF);
}

uint16_t PacketHandler::ntohs_custom(uint16_t netshort) {
    return htons_custom(netshort); // Same operation
}

uint32_t PacketHandler::ntohl_custom(uint32_t netlong) {
    return htonl_custom(netlong); // Same operation
}

// PacketFilter implementation
void PacketFilter::addRule(const FilterRule& rule) {
    rules.push_back(rule);
}

bool PacketFilter::shouldAllowPacket(const uint8_t* ip_packet, size_t length) {
    uint32_t src_ip, dest_ip;
    uint8_t protocol;
    uint16_t payload_length;
    
    if (!PacketHandler::parseIPPacket(ip_packet, length, src_ip, dest_ip, protocol, payload_length)) {
        return false; // Invalid packet, drop it
    }
    
    uint16_t src_port = 0, dest_port = 0;
    
    // Extract port information for TCP/UDP
    if (protocol == 6 || protocol == 17) { // TCP or UDP
        const IPHeader* ip_header = reinterpret_cast<const IPHeader*>(ip_packet);
        uint8_t ihl = ip_header->version_ihl & 0x0F;
        const uint8_t* transport_header = ip_packet + (ihl * 4);
        
        if (length >= (ihl * 4) + 4) {
            const uint16_t* ports = reinterpret_cast<const uint16_t*>(transport_header);
            src_port = PacketHandler::ntohs_custom(ports[0]);
            dest_port = PacketHandler::ntohs_custom(ports[1]);
        }
    }
    
    // Check against rules
    for (const auto& rule : rules) {
        if (matchesRule(rule, src_ip, dest_ip, src_port, dest_port, protocol)) {
            return rule.allow;
        }
    }
    
    return true; // Default allow if no rules match
}

void PacketFilter::clearRules() {
    rules.clear();
}

size_t PacketFilter::getRuleCount() const {
    return rules.size();
}

bool PacketFilter::matchesRule(const FilterRule& rule, uint32_t src_ip, uint32_t dest_ip, 
                              uint16_t src_port, uint16_t dest_port, uint8_t protocol) {
    // Check protocol
    if (rule.protocol != 0 && rule.protocol != protocol) {
        return false;
    }
    
    // Check source IP
    if ((src_ip & rule.src_mask) != (rule.src_ip & rule.src_mask)) {
        return false;
    }
    
    // Check destination IP
    if ((dest_ip & rule.dest_mask) != (rule.dest_ip & rule.dest_mask)) {
        return false;
    }
    
    // Check ports
    if (rule.src_port != 0 && rule.src_port != src_port) {
        return false;
    }
    
    if (rule.dest_port != 0 && rule.dest_port != dest_port) {
        return false;
    }
    
    return true;
}