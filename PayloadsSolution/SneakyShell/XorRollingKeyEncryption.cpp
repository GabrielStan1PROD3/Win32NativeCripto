#include "XorRollingKeyEncryption.h"
#include "windows.h"
bool XorRollingKeyEncryption::Encrypt(
    IN unsigned char* buffer,
    IN size_t bufferlength,
    IN unsigned char* key,
    IN size_t keySize,
    IN bool alocateBySystem,
    IN_OUT unsigned char** encryptedBuffer,
    IN_OUT size_t* eBufferSize)
{
    if (!buffer || !key || bufferlength == 0 || keySize == 0) return false;
    if (!encryptedBuffer || !eBufferSize) return false;

    unsigned char* temp{ nullptr };

    if (alocateBySystem)
    {
        if (*encryptedBuffer != nullptr) return false;
        temp = static_cast<unsigned char*>(
            HeapAlloc(GetProcessHeap(), 0, bufferlength)
            );
        if (!temp) return false;
    }
    else 
    {
        if (*encryptedBuffer == nullptr || *eBufferSize < bufferlength) return false;
        temp = *encryptedBuffer;
    }

    for (size_t i = 0 ; i < bufferlength; ++i)
    {
        temp[i] =  buffer[i] ^key[i % keySize]^
        static_cast<unsigned char>((i * 0xEA))^
        static_cast<unsigned char>((i >> 3));
    }
    *eBufferSize = bufferlength;
    *encryptedBuffer = temp;

    return true;
}

bool XorRollingKeyEncryption::Decrypt(
    IN unsigned char* buffer,
    IN size_t bufferlength,
    IN unsigned char* key,
    IN size_t keySize,
    IN bool alocateBySystem,
    IN_OUT unsigned char** decryptedBuffer,
    IN_OUT size_t* eBufferSize)
{
    return Encrypt(buffer,
             bufferlength,
                      key,
                  keySize,
          alocateBySystem,
          decryptedBuffer,
             eBufferSize);
}

bool XorRollingKeyEncryption::DeleteAndZero(IN unsigned char* buffer, IN size_t size)
{
    if (!buffer || !size) return false;

    ::RtlSecureZeroMemory(buffer, size);

    return ::HeapFree(GetProcessHeap(), 0, buffer);
}
void XorRollingKeyEncryption::PrintEncryptionInstructions()
{
    static constexpr const char* kInstructions =
        "Rolling-Key XOR Encryption\n"
        "Requirements:\n"
        "[i] Input buffer must be valid and at least 1 byte long.\n"
        "[i] Key must be a valid string / byte array (minimum 1 character).\n"
        "[i] Output buffer has the exact same size as the input (1:1).\n"
        "Decryption usage:\n"
        "[i] Symmetric: use the exact same key and keySize for decryption.\n"
        "[i] Position-derived mask: each byte is XORed with (key[i % keySize] ^ (unsigned char)(i * 0xEA) ^ (unsigned char)(i >> 3)).\n"
        "[i] Decrypt from index 0; decrypting a sub-slice without its original offset produces corrupted bytes.\n"
        "[i] XorRollingDecrypt() works in-place; keep the encrypted array writable (do not mark it const).\n"
        "[i] For C-string keys, exclude the null terminator (sizeof(key) - 1) if it was not part of encryption.\n"
        "[i] Check the bool return value (false on null pointers or zero length).\n"
        "Example:\n"
        "[i]   if (!XorRollingDecrypt(payload, sizeof(payload), key, keySize)) { /* error */ }\n";

    printf("%s", kInstructions);
}

void XorRollingKeyEncryption::PrintDecryptionCode()
{
    static constexpr const char* kXorRollingDecryptStub = R"(
bool XorRollingDecrypt(unsigned char* data, size_t dataSize, const unsigned char* key, size_t keySize)
{
    if (!data || !key || dataSize == 0 || keySize == 0)
        return false;

    for (size_t i = 0; i < dataSize; ++i)
    {
        data[i] ^= key[i % keySize] ^
                   static_cast<unsigned char>(i * 0xEA) ^  //you can use any odd number insead of 0xEA
                   static_cast<unsigned char>(i >> 3);
   
    }

    return true;
}
)";

    printf("%s", kXorRollingDecryptStub);
}