#include "encryption.h"
#include "vpn_common.h"
#include <iostream>
#include <cassert>
#include <cstring>

void testXOREncryption() {
    std::cout << "Testing XOR encryption..." << std::endl;
    
    std::string password = "test_password_123";
    XOREncryption xor_enc(password);
    
    std::string test_data = "Hello, this is a test message for XOR encryption!";
    uint8_t encrypted[256];
    uint8_t decrypted[256];
    size_t encrypted_len, decrypted_len;
    
    // Encrypt
    bool result = xor_enc.encrypt(reinterpret_cast<const uint8_t*>(test_data.c_str()), 
                                 test_data.length(), encrypted, encrypted_len);
    assert(result == true);
    assert(encrypted_len == test_data.length());
    
    // Decrypt
    result = xor_enc.decrypt(encrypted, encrypted_len, decrypted, decrypted_len);
    assert(result == true);
    assert(decrypted_len == test_data.length());
    
    // Verify decrypted data matches original
    std::string decrypted_str(reinterpret_cast<const char*>(decrypted), decrypted_len);
    assert(decrypted_str == test_data);
    
    std::cout << "✓ XOR encryption test passed" << std::endl;
}

void testSimpleAESEncryption() {
    std::cout << "Testing Simple AES encryption..." << std::endl;
    
    std::string password = "strong_password_for_aes_test";
    SimpleAESEncryption aes_enc(password);
    
    std::string test_data = "This is a test message for AES encryption. It should be properly encrypted and decrypted.";
    uint8_t encrypted[512];
    uint8_t decrypted[512];
    size_t encrypted_len, decrypted_len;
    
    // Encrypt
    bool result = aes_enc.encrypt(reinterpret_cast<const uint8_t*>(test_data.c_str()), 
                                 test_data.length(), encrypted, encrypted_len);
    assert(result == true);
    
    // Decrypt
    result = aes_enc.decrypt(encrypted, encrypted_len, decrypted, decrypted_len);
    assert(result == true);
    
    // Verify decrypted data matches original (accounting for padding)
    std::string decrypted_str(reinterpret_cast<const char*>(decrypted), test_data.length());
    assert(decrypted_str == test_data);
    
    std::cout << "✓ Simple AES encryption test passed" << std::endl;
}

void testHashFunctions() {
    std::cout << "Testing hash functions..." << std::endl;
    
    std::string test_input = "Hello, World!";
    
    // Test MD5
    std::string md5_hash = HashFunction::md5String(test_input);
    assert(!md5_hash.empty());
    assert(md5_hash.length() == 32); // MD5 produces 32 hex characters
    
    // Test SHA256
    std::string sha256_hash = HashFunction::sha256String(test_input);
    assert(!sha256_hash.empty());
    assert(sha256_hash.length() == 64); // SHA256 produces 64 hex characters
    
    // Test consistency
    std::string md5_hash2 = HashFunction::md5String(test_input);
    std::string sha256_hash2 = HashFunction::sha256String(test_input);
    assert(md5_hash == md5_hash2);
    assert(sha256_hash == sha256_hash2);
    
    std::cout << "✓ Hash functions test passed" << std::endl;
}

void testKeyDerivation() {
    std::cout << "Testing key derivation..." << std::endl;
    
    std::string password = "test_password";
    
    // Test key stretching
    auto stretched_key = KeyDerivation::stretchKey(password, 32);
    assert(stretched_key.size() == 32);
    
    // Test salt generation
    auto salt = KeyDerivation::generateSalt(16);
    assert(salt.size() == 16);
    
    // Test IV generation
    auto iv = KeyDerivation::generateIV(16);
    assert(iv.size() == 16);
    
    // Test PBKDF2
    auto derived_key = KeyDerivation::pbkdf2(password, salt, 1000, 32);
    assert(derived_key.size() == 32);
    
    std::cout << "✓ Key derivation test passed" << std::endl;
}

void testSecureRandom() {
    std::cout << "Testing secure random..." << std::endl;
    
    // Test random bytes generation
    auto random_bytes1 = SecureRandom::nextBytes(32);
    auto random_bytes2 = SecureRandom::nextBytes(32);
    
    assert(random_bytes1.size() == 32);
    assert(random_bytes2.size() == 32);
    
    // Verify they're different (very high probability)
    assert(random_bytes1 != random_bytes2);
    
    // Test uint32 generation
    uint32_t rand1 = SecureRandom::nextUInt32();
    uint32_t rand2 = SecureRandom::nextUInt32();
    
    // Very high probability they're different
    assert(rand1 != rand2);
    
    std::cout << "✓ Secure random test passed" << std::endl;
}

void testCryptoUtils() {
    std::cout << "Testing crypto utilities..." << std::endl;
    
    // Test hex conversion
    std::vector<uint8_t> test_bytes = {0x48, 0x65, 0x6c, 0x6c, 0x6f}; // "Hello"
    std::string hex_str = CryptoUtils::bytesToHex(test_bytes);
    assert(hex_str == "48656c6c6f");
    
    auto converted_back = CryptoUtils::hexToBytes(hex_str);
    assert(converted_back == test_bytes);
    
    // Test constant time compare
    uint8_t data1[] = {1, 2, 3, 4, 5};
    uint8_t data2[] = {1, 2, 3, 4, 5};
    uint8_t data3[] = {1, 2, 3, 4, 6};
    
    assert(CryptoUtils::constantTimeCompare(data1, data2, 5) == true);
    assert(CryptoUtils::constantTimeCompare(data1, data3, 5) == false);
    
    std::cout << "✓ Crypto utilities test passed" << std::endl;
}

void testEncryptionFactory() {
    std::cout << "Testing encryption factory..." << std::endl;
    
    std::string password = "factory_test_password";
    
    // Test XOR creation
    auto xor_enc = EncryptionFactory::createEncryption(EncryptionType::XOR, password);
    assert(xor_enc != nullptr);
    
    // Test AES creation
    auto aes_enc = EncryptionFactory::createEncryption(EncryptionType::AES256, password);
    assert(aes_enc != nullptr);
    
    // Test string conversion
    assert(EncryptionFactory::encryptionTypeToString(EncryptionType::XOR) == "XOR");
    assert(EncryptionFactory::encryptionTypeToString(EncryptionType::AES256) == "AES256");
    
    std::cout << "✓ Encryption factory test passed" << std::endl;
}

void testVPNEncryption() {
    std::cout << "Testing VPN encryption wrapper..." << std::endl;
    
    std::string password = "vpn_test_password";
    VPNEncryption vpn_enc(EncryptionType::XOR, password, false);
    
    std::string test_data = "VPN test data for encryption";
    
    // Encrypt
    auto encrypted = vpn_enc.encryptData(reinterpret_cast<const uint8_t*>(test_data.c_str()), 
                                        test_data.length());
    assert(!encrypted.empty());
    
    // Decrypt
    auto decrypted = vpn_enc.decryptData(encrypted.data(), encrypted.size());
    assert(!decrypted.empty());
    
    // Verify
    std::string decrypted_str(reinterpret_cast<const char*>(decrypted.data()), test_data.length());
    assert(decrypted_str == test_data);
    
    std::cout << "✓ VPN encryption wrapper test passed" << std::endl;
}

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "VPN Encryption Test Suite" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;
    
    try {
        testXOREncryption();
        testSimpleAESEncryption();
        testHashFunctions();
        testKeyDerivation();
        testSecureRandom();
        testCryptoUtils();
        testEncryptionFactory();
        testVPNEncryption();
        
        std::cout << std::endl;
        std::cout << "========================================" << std::endl;
        std::cout << "All encryption tests passed successfully!" << std::endl;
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