#ifndef ENCRYPTION_H
#define ENCRYPTION_H

#include <cstdint>
#include <string>
#include <vector>
#include <memory>

// Encryption algorithm types
enum class EncryptionType {
    NONE = 0,
    XOR = 1,
    AES256 = 2,
    CHACHA20 = 3,
    BLOWFISH = 4
};

// Hash algorithm types
enum class HashType {
    NONE = 0,
    MD5 = 1,
    SHA256 = 2,
    SHA512 = 3
};

// Base encryption interface
class IEncryption {
public:
    virtual ~IEncryption() = default;
    virtual bool encrypt(const uint8_t* input, size_t input_len, 
                        uint8_t* output, size_t& output_len) = 0;
    virtual bool decrypt(const uint8_t* input, size_t input_len, 
                        uint8_t* output, size_t& output_len) = 0;
    virtual size_t getBlockSize() const = 0;
    virtual size_t getKeySize() const = 0;
    virtual bool setKey(const uint8_t* key, size_t key_len) = 0;
};

// XOR Encryption (simple but fast)
class XOREncryption : public IEncryption {
private:
    std::vector<uint8_t> key;
    
public:
    XOREncryption() = default;
    explicit XOREncryption(const std::string& password);
    
    bool encrypt(const uint8_t* input, size_t input_len, 
                uint8_t* output, size_t& output_len) override;
    bool decrypt(const uint8_t* input, size_t input_len, 
                uint8_t* output, size_t& output_len) override;
    size_t getBlockSize() const override { return 1; }
    size_t getKeySize() const override { return key.size(); }
    bool setKey(const uint8_t* key_data, size_t key_len) override;
};

// Simple AES-like encryption (educational implementation)
class SimpleAESEncryption : public IEncryption {
private:
    std::vector<uint8_t> key;
    std::vector<uint8_t> iv; // Initialization vector
    
    // AES S-box (simplified)
    static const uint8_t sbox[256];
    static const uint8_t inv_sbox[256];
    
    void subBytes(uint8_t* state);
    void invSubBytes(uint8_t* state);
    void shiftRows(uint8_t* state);
    void invShiftRows(uint8_t* state);
    void mixColumns(uint8_t* state);
    void invMixColumns(uint8_t* state);
    void addRoundKey(uint8_t* state, const uint8_t* round_key);
    void keyExpansion(const uint8_t* key, uint8_t* expanded_key);
    
public:
    SimpleAESEncryption() = default;
    explicit SimpleAESEncryption(const std::string& password);
    
    bool encrypt(const uint8_t* input, size_t input_len, 
                uint8_t* output, size_t& output_len) override;
    bool decrypt(const uint8_t* input, size_t input_len, 
                uint8_t* output, size_t& output_len) override;
    size_t getBlockSize() const override { return 16; }
    size_t getKeySize() const override { return 32; }
    bool setKey(const uint8_t* key_data, size_t key_len) override;
    bool setIV(const uint8_t* iv_data, size_t iv_len);
};

// Hash functions
class HashFunction {
public:
    static std::vector<uint8_t> md5(const uint8_t* data, size_t length);
    static std::vector<uint8_t> sha256(const uint8_t* data, size_t length);
    static std::vector<uint8_t> sha512(const uint8_t* data, size_t length);
    
    // Convenience functions for strings
    static std::string md5String(const std::string& input);
    static std::string sha256String(const std::string& input);
    static std::string sha512String(const std::string& input);
    
private:
    // MD5 implementation
    static void md5Transform(uint32_t state[4], const uint8_t block[64]);
    
    // SHA-256 implementation
    static void sha256Transform(uint32_t state[8], const uint8_t block[64]);
    
    // SHA-512 implementation
    static void sha512Transform(uint64_t state[8], const uint8_t block[128]);
};

// Key derivation functions
class KeyDerivation {
public:
    // PBKDF2 implementation
    static std::vector<uint8_t> pbkdf2(const std::string& password, 
                                      const std::vector<uint8_t>& salt,
                                      int iterations, size_t key_length);
    
    // Simple key stretching
    static std::vector<uint8_t> stretchKey(const std::string& password, 
                                          size_t target_length);
    
    // Generate random salt
    static std::vector<uint8_t> generateSalt(size_t length = 16);
    
    // Generate random IV
    static std::vector<uint8_t> generateIV(size_t length = 16);
};

// Encryption factory
class EncryptionFactory {
public:
    static std::unique_ptr<IEncryption> createEncryption(EncryptionType type, 
                                                         const std::string& password);
    static std::string encryptionTypeToString(EncryptionType type);
    static EncryptionType stringToEncryptionType(const std::string& type_str);
};

// Secure random number generator
class SecureRandom {
public:
    static void initialize();
    static uint32_t nextUInt32();
    static uint64_t nextUInt64();
    static void nextBytes(uint8_t* buffer, size_t length);
    static std::vector<uint8_t> nextBytes(size_t length);
    
private:
    static bool initialized;
    static uint64_t state;
    static uint64_t stream;
};

// Utility functions
class CryptoUtils {
public:
    // Convert bytes to hex string
    static std::string bytesToHex(const uint8_t* data, size_t length);
    static std::string bytesToHex(const std::vector<uint8_t>& data);
    
    // Convert hex string to bytes
    static std::vector<uint8_t> hexToBytes(const std::string& hex);
    
    // Base64 encoding/decoding
    static std::string base64Encode(const uint8_t* data, size_t length);
    static std::string base64Encode(const std::vector<uint8_t>& data);
    static std::vector<uint8_t> base64Decode(const std::string& encoded);
    
    // Constant time comparison (prevents timing attacks)
    static bool constantTimeCompare(const uint8_t* a, const uint8_t* b, size_t length);
    
    // Secure memory operations
    static void secureZero(void* ptr, size_t length);
    
    // Generate cryptographically secure password
    static std::string generatePassword(size_t length = 32);
};

// Message Authentication Code (MAC)
class MAC {
public:
    // HMAC implementation
    static std::vector<uint8_t> hmacSha256(const uint8_t* key, size_t key_len,
                                          const uint8_t* data, size_t data_len);
    
    // Verify HMAC
    static bool verifyHmacSha256(const uint8_t* key, size_t key_len,
                                const uint8_t* data, size_t data_len,
                                const uint8_t* expected_mac, size_t mac_len);
    
    // Convenience functions
    static std::string hmacSha256String(const std::string& key, const std::string& data);
    static bool verifyHmacSha256String(const std::string& key, const std::string& data, 
                                      const std::string& expected_mac);
};

// Encrypted packet structure
struct EncryptedPacket {
    uint32_t magic;           // Magic number
    uint8_t encryption_type;  // Encryption algorithm used
    uint8_t flags;           // Encryption flags
    uint16_t iv_length;      // IV length
    uint16_t mac_length;     // MAC length
    uint32_t data_length;    // Encrypted data length
    // Followed by: IV, MAC, encrypted_data
    
    static const uint32_t ENCRYPTED_MAGIC = 0x454E4352; // "ENCR"
};

// High-level encryption wrapper
class VPNEncryption {
private:
    std::unique_ptr<IEncryption> encryptor;
    EncryptionType encryption_type;
    std::string password;
    bool use_authentication;
    
public:
    VPNEncryption(EncryptionType type, const std::string& password, bool use_auth = true);
    ~VPNEncryption() = default;
    
    // Encrypt data with authentication
    std::vector<uint8_t> encryptData(const uint8_t* data, size_t length);
    std::vector<uint8_t> encryptData(const std::vector<uint8_t>& data);
    
    // Decrypt and verify data
    std::vector<uint8_t> decryptData(const uint8_t* encrypted_data, size_t length);
    std::vector<uint8_t> decryptData(const std::vector<uint8_t>& encrypted_data);
    
    // Get encryption info
    EncryptionType getEncryptionType() const { return encryption_type; }
    bool isAuthenticationEnabled() const { return use_authentication; }
};

#endif // ENCRYPTION_H