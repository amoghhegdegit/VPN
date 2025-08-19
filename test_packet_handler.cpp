#include "packet_handler.h"
#include "vpn_common.h"
#include <iostream>
#include <cassert>
#include <cstring>

void testPacketEncapsulation() {
    std::cout << "Testing packet encapsulation..." << std::endl;
    
    // Create test IP packet
    uint8_t test_data[] = "Hello, VPN World!";
    size_t data_len = strlen(reinterpret_cast<const char*>(test_data));
    
    // Create test IP packet
    auto ip_packet = PacketHandler::createTestIPPacket("192.168.1.100", "10.0.0.1", 
                                                      test_data, data_len);
    
    // Encapsulate into VPN packet
    VPNPacket vpn_packet;
    bool result = PacketHandler::encapsulatePacket(ip_packet.data(), ip_packet.size(), 
                                                  vpn_packet, "192.168.1.100", "10.0.0.1");
    
    assert(result == true);
    assert(vpn_packet.header.magic == VPN_MAGIC);
    assert(vpn_packet.header.type == PacketType::DATA);
    
    std::cout << "✓ Packet encapsulation test passed" << std::endl;
}

void testPacketDecapsulation() {
    std::cout << "Testing packet decapsulation..." << std::endl;
    
    // Create test data
    uint8_t test_data[] = "Test decapsulation data";
    size_t data_len = strlen(reinterpret_cast<const char*>(test_data));
    
    // Create IP packet
    auto ip_packet = PacketHandler::createTestIPPacket("10.0.0.1", "192.168.1.100", 
                                                      test_data, data_len);
    
    // Encapsulate
    VPNPacket vpn_packet;
    PacketHandler::encapsulatePacket(ip_packet.data(), ip_packet.size(), 
                                   vpn_packet, "10.0.0.1", "192.168.1.100");
    
    // Decapsulate
    std::vector<uint8_t> decapsulated;
    std::string src_ip, dst_ip;
    bool result = PacketHandler::decapsulatePacket(vpn_packet, decapsulated, src_ip, dst_ip);
    
    assert(result == true);
    assert(src_ip == "10.0.0.1");
    assert(dst_ip == "192.168.1.100");
    assert(decapsulated.size() == ip_packet.size());
    
    std::cout << "✓ Packet decapsulation test passed" << std::endl;
}

void testIPValidation() {
    std::cout << "Testing IP validation..." << std::endl;
    
    assert(PacketHandler::isValidIPAddress("192.168.1.1") == true);
    assert(PacketHandler::isValidIPAddress("10.0.0.1") == true);
    assert(PacketHandler::isValidIPAddress("255.255.255.255") == true);
    assert(PacketHandler::isValidIPAddress("0.0.0.0") == true);
    
    assert(PacketHandler::isValidIPAddress("256.1.1.1") == false);
    assert(PacketHandler::isValidIPAddress("192.168.1") == false);
    assert(PacketHandler::isValidIPAddress("invalid.ip") == false);
    assert(PacketHandler::isValidIPAddress("") == false);
    
    std::cout << "✓ IP validation test passed" << std::endl;
}

void testChecksumCalculation() {
    std::cout << "Testing checksum calculation..." << std::endl;
    
    uint8_t test_data[] = {0x45, 0x00, 0x00, 0x3c, 0x1c, 0x46, 0x40, 0x00, 
                          0x40, 0x06, 0x00, 0x00, 0xac, 0x10, 0x0a, 0x63, 
                          0xac, 0x10, 0x0a, 0x0c};
    
    uint16_t checksum = PacketHandler::calculateIPChecksum(test_data, 20);
    
    // Verify checksum is calculated (non-zero for this test data)
    assert(checksum != 0);
    
    std::cout << "✓ Checksum calculation test passed" << std::endl;
}

void testPacketFilter() {
    std::cout << "Testing packet filter..." << std::endl;
    
    PacketFilter filter;
    
    // Add some rules
    filter.addRule("192.168.1.0/24", "ALLOW");
    filter.addRule("10.0.0.0/8", "ALLOW");
    filter.addRule("0.0.0.0/0", "DENY");
    
    // Test filtering
    assert(filter.shouldAllow("192.168.1.100") == true);
    assert(filter.shouldAllow("10.5.5.5") == true);
    assert(filter.shouldAllow("8.8.8.8") == false);
    
    std::cout << "✓ Packet filter test passed" << std::endl;
}

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "VPN Packet Handler Test Suite" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;
    
    try {
        testPacketEncapsulation();
        testPacketDecapsulation();
        testIPValidation();
        testChecksumCalculation();
        testPacketFilter();
        
        std::cout << std::endl;
        std::cout << "========================================" << std::endl;
        std::cout << "All tests passed successfully!" << std::endl;
        std::cout << "========================================" << std::endl;
        
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test failed with exception: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "Test failed with unknown exception" << std::endl;
        return 1;
    }
}