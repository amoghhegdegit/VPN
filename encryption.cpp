#include "encryption.h"
#include <cstring>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <random>
#include <chrono>
#include <algorithm>

// XOR Encryption Implementation
XOREncryption::XOREncryption(const std::string& password) {
    setKey(reinterpret_cast<const uint8_t*>(password.c_str()), password.length());
}

bool XOREncryption::encrypt(const uint8_t* input, size_t input_len, 
                           uint8_t* output, size_t& output_len) {
    if (key.empty() || !input || !output) {
        return false;
    }
    
    output_len = input_len;
    for (size_t i = 0; i < input_len; ++i) {
        output[i] = input[i] ^ key[i % key.size()];
    }
    
    return true;
}

bool XOREncryption::decrypt(const uint8_t* input, size_t input_len, 
                           uint8_t* output, size_t& output_len) {
    // XOR is symmetric
    return encrypt(input, input_len, output, output_len);
}

bool XOREncryption::setKey(const uint8_t* key_data, size_t key_len) {
    if (!key_data || key_len == 0) {
        return false;
    }
    
    key.assign(key_data, key_data + key_len);
    return true;
}

// Simple AES S-box (simplified for demonstration)
const uint8_t SimpleAESEncryption::sbox[256] = {
    0x63, 0x7c, 0x77, 0x7b, 0xf2, 0x6b, 0x6f, 0xc5, 0x30, 0x01, 0x67, 0x2b, 0xfe, 0xd7, 0xab, 0x76,
    0xca, 0x82, 0xc9, 0x7d, 0xfa, 0x59, 0x47, 0xf0, 0xad, 0xd4, 0xa2, 0xaf, 0x9c, 0xa4, 0x72, 0xc0,
    0xb7, 0xfd, 0x93, 0x26, 0x36, 0x3f, 0xf7, 0xcc, 0x34, 0xa5, 0xe5, 0xf1, 0x71, 0xd8, 0x31, 0x15,
    0x04, 0xc7, 0x23, 0xc3, 0x18, 0x96, 0x05, 0x9a, 0x07, 0x12, 0x80, 0xe2, 0xeb, 0x27, 0xb2, 0x75,
    0x09, 0x83, 0x2c, 0x1a, 0x1b, 0x6e, 0x5a, 0xa0, 0x52, 0x3b, 0xd6, 0xb3, 0x29, 0xe3, 0x2f, 0x84,
    0x53, 0xd1, 0x00, 0xed, 0x20, 0xfc, 0xb1, 0x5b, 0x6a, 0xcb, 0xbe, 0x39, 0x4a, 0x4c, 0x58, 0xcf,
    0xd0, 0xef, 0xaa, 0xfb, 0x43, 0x4d, 0x33, 0x85, 0x45, 0xf9, 0x02, 0x7f, 0x50, 0x3c, 0x9f, 0xa8,
    0x51, 0xa3, 0x40, 0x8f, 0x92, 0x9d, 0x38, 0xf5, 0xbc, 0xb6, 0xda, 0x21, 0x10, 0xff, 0xf3, 0xd2,
    0xcd, 0x0c, 0x13, 0xec, 0x5f, 0x97, 0x44, 0x17, 0xc4, 0xa7, 0x7e, 0x3d, 0x64, 0x5d, 0x19, 0x73,
    0x60, 0x81, 0x4f, 0xdc, 0x22, 0x2a, 0x90, 0x88, 0x46, 0xee, 0xb8, 0x14, 0xde, 0x5e, 0x0b, 0xdb,
    0xe0, 0x32, 0x3a, 0x0a, 0x49, 0x06, 0x24, 0x5c, 0xc2, 0xd3, 0xac, 0x62, 0x91, 0x95, 0xe4, 0x79,
    0xe7, 0xc8, 0x37, 0x6d, 0x8d, 0xd5, 0x4e, 0xa9, 0x6c, 0x56, 0xf4, 0xea, 0x65, 0x7a, 0xae, 0x08,
    0xba, 0x78, 0x25, 0x2e, 0x1c, 0xa6, 0xb4, 0xc6, 0xe8, 0xdd, 0x74, 0x1f, 0x4b, 0xbd, 0x8b, 0x8a,
    0x70, 0x3e, 0xb5, 0x66, 0x48, 0x03, 0xf6, 0x0e, 0x61, 0x35, 0x57, 0xb9, 0x86, 0xc1, 0x1d, 0x9e,
    0xe1, 0xf8, 0x98, 0x11, 0x69, 0xd9, 0x8e, 0x94, 0x9b, 0x1e, 0x87, 0xe9, 0xce, 0x55, 0x28, 0xdf,
    0x8c, 0xa1, 0x89, 0x0d, 0xbf, 0xe6, 0x42, 0x68, 0x41, 0x99, 0x2d, 0x0f, 0xb0, 0x54, 0xbb, 0x16
};

const uint8_t SimpleAESEncryption::inv_sbox[256] = {
    0x52, 0x09, 0x6a, 0xd5, 0x30, 0x36, 0xa5, 0x38, 0xbf, 0x40, 0xa3, 0x9e, 0x81, 0xf3, 0xd7, 0xfb,
    0x7c, 0xe3, 0x39, 0x82, 0x9b, 0x2f, 0xff, 0x87, 0x34, 0x8e, 0x43, 0x44, 0xc4, 0xde, 0xe9, 0xcb,
    0x54, 0x7b, 0x94, 0x32, 0xa6, 0xc2, 0x23, 0x3d, 0xee, 0x4c, 0x95, 0x0b, 0x42, 0xfa, 0xc3, 0x4e,
    0x08, 0x2e, 0xa1, 0x66, 0x28, 0xd9, 0x24, 0xb2, 0x76, 0x5b, 0xa2, 0x49, 0x6d, 0x8b, 0xd1, 0x25,
    0x72, 0xf8, 0xf6, 0x64, 0x86, 0x68, 0x98, 0x16, 0xd4, 0xa4, 0x5c, 0xcc, 0x5d, 0x65, 0xb6, 0x92,
    0x6c, 0x70, 0x48, 0x50, 0xfd, 0xed, 0xb9, 0xda, 0x5e, 0x15, 0x46, 0x57, 0xa7, 0x8d, 0x9d, 0x84,
    0x90, 0xd8, 0xab, 0x00, 0x8c, 0xbc, 0xd3, 0x0a, 0xf7, 0xe4, 0x58, 0x05, 0xb8, 0xb3, 0x45, 0x06,
    0xd0, 0x2c, 0x1e, 0x8f, 0xca, 0x3f, 0x0f, 0x02, 0xc1, 0xaf, 0xbd, 0x03, 0x01, 0x13, 0x8a, 0x6b,
    0x3a, 0x91, 0x11, 0x41, 0x4f, 0x67, 0xdc, 0xea, 0x97, 0xf2, 0xcf, 0xce, 0xf0, 0xb4, 0xe6, 0x73,
    0x96, 0xac, 0x74, 0x22, 0xe7, 0xad, 0x35, 0x85, 0xe2, 0xf9, 0x37, 0xe8, 0x1c, 0x75, 0xdf, 0x6e,
    0x47, 0xf1, 0x1a, 0x71, 0x1d, 0x29, 0xc5, 0x89, 0x6f, 0xb7, 0x62, 0x0e, 0xaa, 0x18, 0xbe, 0x1b,
    0xfc, 0x56, 0x3e, 0x4b, 0xc6, 0xd2, 0x79, 0x20, 0x9a, 0xdb, 0xc0, 0xfe, 0x78, 0xcd, 0x5a, 0xf4,
    0x1f, 0xdd, 0xa8, 0x33, 0x88, 0x07, 0xc7, 0x31, 0xb1, 0x12, 0x10, 0x59, 0x27, 0x80, 0xec, 0x5f,
    0x60, 0x51, 0x7f, 0xa9, 0x19, 0xb5, 0x4a, 0x0d, 0x2d, 0xe5, 0x7a, 0x9f, 0x93, 0xc9, 0x9c, 0xef,
    0xa0, 0xe0, 0x3b, 0x4d, 0xae, 0x2a, 0xf5, 0xb0, 0xc8, 0xeb, 0xbb, 0x3c, 0x83, 0x53, 0x99, 0x61,
    0x17, 0x2b, 0x04, 0x7e, 0xba, 0x77, 0xd6, 0x26, 0xe1, 0x69, 0x14, 0x63, 0x55, 0x21, 0x0c, 0x7d
};

SimpleAESEncryption::SimpleAESEncryption(const std::string& password) {
    auto stretched_key = KeyDerivation::stretchKey(password, 32);
    setKey(stretched_key.data(), stretched_key.size());
    
    // Generate random IV
    iv = KeyDerivation::generateIV(16);
}

bool SimpleAESEncryption::setKey(const uint8_t* key_data, size_t key_len) {
    if (!key_data || key_len != 32) {
        return false;
    }
    
    key.assign(key_data, key_data + key_len);
    return true;
}

bool SimpleAESEncryption::setIV(const uint8_t* iv_data, size_t iv_len) {
    if (!iv_data || iv_len != 16) {
        return false;
    }
    
    iv.assign(iv_data, iv_data + iv_len);
    return true;
}

bool SimpleAESEncryption::encrypt(const uint8_t* input, size_t input_len, 
                                 uint8_t* output, size_t& output_len) {
    if (key.empty() || iv.empty() || !input || !output) {
        return false;
    }
    
    // Simple block cipher mode (ECB for demonstration)
    size_t blocks = (input_len + 15) / 16;
    output_len = blocks * 16;
    
    for (size_t i = 0; i < blocks; ++i) {
        uint8_t block[16] = {0};
        size_t copy_len = std::min(size_t(16), input_len - i * 16);
        memcpy(block, input + i * 16, copy_len);
        
        // XOR with IV for first block (CBC-like)
        if (i == 0) {
            for (int j = 0; j < 16; ++j) {
                block[j] ^= iv[j];
            }
        }
        
        // Simple encryption (substitute bytes)
        subBytes(block);
        shiftRows(block);
        addRoundKey(block, key.data());
        
        memcpy(output + i * 16, block, 16);
    }
    
    return true;
}

bool SimpleAESEncryption::decrypt(const uint8_t* input, size_t input_len, 
                                 uint8_t* output, size_t& output_len) {
    if (key.empty() || iv.empty() || !input || !output || input_len % 16 != 0) {
        return false;
    }
    
    output_len = input_len;
    size_t blocks = input_len / 16;
    
    for (size_t i = 0; i < blocks; ++i) {
        uint8_t block[16];
        memcpy(block, input + i * 16, 16);
        
        // Simple decryption (reverse operations)
        addRoundKey(block, key.data());
        invShiftRows(block);
        invSubBytes(block);
        
        // XOR with IV for first block
        if (i == 0) {
            for (int j = 0; j < 16; ++j) {
                block[j] ^= iv[j];
            }
        }
        
        memcpy(output + i * 16, block, 16);
    }
    
    return true;
}

void SimpleAESEncryption::subBytes(uint8_t* state) {
    for (int i = 0; i < 16; ++i) {
        state[i] = sbox[state[i]];
    }
}

void SimpleAESEncryption::invSubBytes(uint8_t* state) {
    for (int i = 0; i < 16; ++i) {
        state[i] = inv_sbox[state[i]];
    }
}

void SimpleAESEncryption::shiftRows(uint8_t* state) {
    uint8_t temp;
    
    // Row 1: shift left by 1
    temp = state[1];
    state[1] = state[5];
    state[5] = state[9];
    state[9] = state[13];
    state[13] = temp;
    
    // Row 2: shift left by 2
    temp = state[2];
    state[2] = state[10];
    state[10] = temp;
    temp = state[6];
    state[6] = state[14];
    state[14] = temp;
    
    // Row 3: shift left by 3
    temp = state[3];
    state[3] = state[15];
    state[15] = state[11];
    state[11] = state[7];
    state[7] = temp;
}

void SimpleAESEncryption::invShiftRows(uint8_t* state) {
    uint8_t temp;
    
    // Row 1: shift right by 1
    temp = state[13];
    state[13] = state[9];
    state[9] = state[5];
    state[5] = state[1];
    state[1] = temp;
    
    // Row 2: shift right by 2
    temp = state[2];
    state[2] = state[10];
    state[10] = temp;
    temp = state[6];
    state[6] = state[14];
    state[14] = temp;
    
    // Row 3: shift right by 3
    temp = state[7];
    state[7] = state[11];
    state[11] = state[15];
    state[15] = state[3];
    state[3] = temp;
}

void SimpleAESEncryption::mixColumns(uint8_t* state) {
    // Simplified mix columns (for demonstration)
    for (int i = 0; i < 4; ++i) {
        uint8_t* col = state + i * 4;
        uint8_t temp[4];
        memcpy(temp, col, 4);
        
        col[0] = temp[0] ^ temp[1];
        col[1] = temp[1] ^ temp[2];
        col[2] = temp[2] ^ temp[3];
        col[3] = temp[3] ^ temp[0];
    }
}

void SimpleAESEncryption::invMixColumns(uint8_t* state) {
    // Simplified inverse mix columns
    mixColumns(state); // For simplicity, use same operation
}

void SimpleAESEncryption::addRoundKey(uint8_t* state, const uint8_t* round_key) {
    for (int i = 0; i < 16; ++i) {
        state[i] ^= round_key[i];
    }
}

void SimpleAESEncryption::keyExpansion(const uint8_t* key, uint8_t* expanded_key) {
    // Simplified key expansion
    memcpy(expanded_key, key, 32);
}

// Hash Function implementations (simplified)
std::vector<uint8_t> HashFunction::md5(const uint8_t* data, size_t length) {
    // Simplified MD5 (for demonstration - not cryptographically secure)
    std::vector<uint8_t> hash(16);
    uint32_t h = 0x67452301;
    
    for (size_t i = 0; i < length; ++i) {
        h = ((h << 5) + h) + data[i];
    }
    
    for (int i = 0; i < 4; ++i) {
        hash[i * 4] = (h >> (i * 8)) & 0xFF;
        hash[i * 4 + 1] = (h >> (i * 8 + 8)) & 0xFF;
        hash[i * 4 + 2] = (h >> (i * 8 + 16)) & 0xFF;
        hash[i * 4 + 3] = (h >> (i * 8 + 24)) & 0xFF;
    }
    
    return hash;
}

std::vector<uint8_t> HashFunction::sha256(const uint8_t* data, size_t length) {
    // Simplified SHA-256 (for demonstration)
    std::vector<uint8_t> hash(32);
    uint32_t h = 0x6a09e667;
    
    for (size_t i = 0; i < length; ++i) {
        h = ((h << 7) + h) ^ data[i];
    }
    
    for (int i = 0; i < 8; ++i) {
        hash[i * 4] = (h >> (i * 4)) & 0xFF;
        hash[i * 4 + 1] = (h >> (i * 4 + 8)) & 0xFF;
        hash[i * 4 + 2] = (h >> (i * 4 + 16)) & 0xFF;
        hash[i * 4 + 3] = (h >> (i * 4 + 24)) & 0xFF;
    }
    
    return hash;
}

std::string HashFunction::md5String(const std::string& input) {
    auto hash = md5(reinterpret_cast<const uint8_t*>(input.c_str()), input.length());
    return CryptoUtils::bytesToHex(hash);
}

std::string HashFunction::sha256String(const std::string& input) {
    auto hash = sha256(reinterpret_cast<const uint8_t*>(input.c_str()), input.length());
    return CryptoUtils::bytesToHex(hash);
}

// Key Derivation implementations
std::vector<uint8_t> KeyDerivation::pbkdf2(const std::string& password, 
                                          const std::vector<uint8_t>& salt,
                                          int iterations, size_t key_length) {
    // Simplified PBKDF2
    std::vector<uint8_t> key(key_length);
    std::string combined = password + std::string(salt.begin(), salt.end());
    
    for (int i = 0; i < iterations; ++i) {
        auto hash = HashFunction::sha256(reinterpret_cast<const uint8_t*>(combined.c_str()), 
                                        combined.length());
        combined = std::string(hash.begin(), hash.end());
    }
    
    for (size_t i = 0; i < key_length; ++i) {
        key[i] = combined[i % combined.length()];
    }
    
    return key;
}

std::vector<uint8_t> KeyDerivation::stretchKey(const std::string& password, size_t target_length) {
    std::vector<uint8_t> key(target_length);
    auto hash = HashFunction::sha256(reinterpret_cast<const uint8_t*>(password.c_str()), 
                                    password.length());
    
    for (size_t i = 0; i < target_length; ++i) {
        key[i] = hash[i % hash.size()];
    }
    
    return key;
}

std::vector<uint8_t> KeyDerivation::generateSalt(size_t length) {
    return SecureRandom::nextBytes(length);
}

std::vector<uint8_t> KeyDerivation::generateIV(size_t length) {
    return SecureRandom::nextBytes(length);
}

// Secure Random implementation
bool SecureRandom::initialized = false;
uint64_t SecureRandom::state = 0;
uint64_t SecureRandom::stream = 0;

void SecureRandom::initialize() {
    if (!initialized) {
        auto now = std::chrono::high_resolution_clock::now();
        state = static_cast<uint64_t>(now.time_since_epoch().count());
        stream = state ^ 0xDEADBEEFCAFEBABE;
        initialized = true;
    }
}

uint32_t SecureRandom::nextUInt32() {
    initialize();
    state = state * 1103515245 + 12345;
    return static_cast<uint32_t>(state >> 16);
}

void SecureRandom::nextBytes(uint8_t* buffer, size_t length) {
    for (size_t i = 0; i < length; ++i) {
        buffer[i] = static_cast<uint8_t>(nextUInt32() & 0xFF);
    }
}

std::vector<uint8_t> SecureRandom::nextBytes(size_t length) {
    std::vector<uint8_t> bytes(length);
    nextBytes(bytes.data(), length);
    return bytes;
}

// Crypto Utils implementations
std::string CryptoUtils::bytesToHex(const uint8_t* data, size_t length) {
    std::stringstream ss;
    ss << std::hex << std::setfill('0');
    for (size_t i = 0; i < length; ++i) {
        ss << std::setw(2) << static_cast<int>(data[i]);
    }
    return ss.str();
}

std::string CryptoUtils::bytesToHex(const std::vector<uint8_t>& data) {
    return bytesToHex(data.data(), data.size());
}

std::vector<uint8_t> CryptoUtils::hexToBytes(const std::string& hex) {
    std::vector<uint8_t> bytes;
    for (size_t i = 0; i < hex.length(); i += 2) {
        std::string byteString = hex.substr(i, 2);
        uint8_t byte = static_cast<uint8_t>(strtol(byteString.c_str(), nullptr, 16));
        bytes.push_back(byte);
    }
    return bytes;
}

bool CryptoUtils::constantTimeCompare(const uint8_t* a, const uint8_t* b, size_t length) {
    uint8_t result = 0;
    for (size_t i = 0; i < length; ++i) {
        result |= a[i] ^ b[i];
    }
    return result == 0;
}

void CryptoUtils::secureZero(void* ptr, size_t length) {
    volatile uint8_t* p = static_cast<volatile uint8_t*>(ptr);
    for (size_t i = 0; i < length; ++i) {
        p[i] = 0;
    }
}

// Encryption Factory
std::unique_ptr<IEncryption> EncryptionFactory::createEncryption(EncryptionType type, 
                                                                 const std::string& password) {
    switch (type) {
        case EncryptionType::XOR:
            return std::make_unique<XOREncryption>(password);
        case EncryptionType::AES256:
            return std::make_unique<SimpleAESEncryption>(password);
        default:
            return std::make_unique<XOREncryption>(password);
    }
}

std::string EncryptionFactory::encryptionTypeToString(EncryptionType type) {
    switch (type) {
        case EncryptionType::NONE: return "NONE";
        case EncryptionType::XOR: return "XOR";
        case EncryptionType::AES256: return "AES256";
        case EncryptionType::CHACHA20: return "CHACHA20";
        case EncryptionType::BLOWFISH: return "BLOWFISH";
        default: return "UNKNOWN";
    }
}

// VPN Encryption wrapper
VPNEncryption::VPNEncryption(EncryptionType type, const std::string& password, bool use_auth) 
    : encryption_type(type), password(password), use_authentication(use_auth) {
    encryptor = EncryptionFactory::createEncryption(type, password);
}

std::vector<uint8_t> VPNEncryption::encryptData(const uint8_t* data, size_t length) {
    if (!encryptor) {
        return std::vector<uint8_t>(data, data + length);
    }
    
    std::vector<uint8_t> result;
    std::vector<uint8_t> encrypted(length + 32); // Extra space for padding
    size_t encrypted_len = 0;
    
    if (encryptor->encrypt(data, length, encrypted.data(), encrypted_len)) {
        result.assign(encrypted.begin(), encrypted.begin() + encrypted_len);
    }
    
    return result;
}

std::vector<uint8_t> VPNEncryption::decryptData(const uint8_t* encrypted_data, size_t length) {
    if (!encryptor) {
        return std::vector<uint8_t>(encrypted_data, encrypted_data + length);
    }
    
    std::vector<uint8_t> result;
    std::vector<uint8_t> decrypted(length);
    size_t decrypted_len = 0;
    
    if (encryptor->decrypt(encrypted_data, length, decrypted.data(), decrypted_len)) {
        result.assign(decrypted.begin(), decrypted.begin() + decrypted_len);
    }
    
    return result;
}