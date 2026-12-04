#include "XorPositionDependendEncryption.h"
#include "windows.h"
bool XorPositionDependendEncryption::Encrypt(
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
    unsigned char* temp = { nullptr };
    if (alocateBySystem)
    {
        if (*encryptedBuffer != nullptr) return false;
        temp = static_cast<unsigned char*>(
            ::HeapAlloc(GetProcessHeap(), 0, bufferlength)
            );
        if (!temp) return false;
    }
    else 
    {
        if (*encryptedBuffer == nullptr || *eBufferSize < bufferlength) return false;
        temp = *encryptedBuffer;
    }
    for (size_t i = 0; i < bufferlength ; ++i)
    {
        temp[i] = buffer[i] ^ key[i % keySize] ^ static_cast<unsigned char>(i);
    }


    *eBufferSize     = bufferlength;
    *encryptedBuffer =         temp;
    
    return true;
}

bool XorPositionDependendEncryption::Decrypt(
    IN unsigned char* buffer, 
    IN size_t bufferlength, 
    IN unsigned char* key, 
    IN size_t keySize, 
    IN bool allocateBySystem, 
    IN_OUT unsigned char** dencryptedBuffer, 
    IN_OUT size_t* eBufferSize)
{
    return Encrypt(buffer,
             bufferlength,
                      key,
                  keySize,
         allocateBySystem,
         dencryptedBuffer,
             eBufferSize);
}

bool XorPositionDependendEncryption::DeleteAndZero(IN unsigned char* buffer, IN size_t size)
{
    if (!buffer || !size) return false;

    ::RtlSecureZeroMemory(buffer, size);
    return ::HeapFree(GetProcessHeap(), 0, buffer);
}
void XorPositionDependendEncryption::PrintEncryptionInstructions()
{
    static constexpr const char* kInstructions =
        "[i] Position-Dependent XOR Encryption \n"
        "Requirements:\n"
        "[i] Input buffer must be valid and at least 1 byte long.\n"
        "[i] Key must be a valid string / byte array (minimum 1 character).\n"
        "[i] Output buffer has the exact same size as the input (1:1).\n"
        "Decryption usage:\n"
        "[i] Symmetric: use the exact same key and keySize for decryption.\n"
        "[i] Position-dependent: each byte is XORed with (key[i % keySize] ^ (unsigned char)i).\n"
        "[i] Decrypt from index 0; decrypting a sub-slice without its original offset produces corrupted bytes.\n"
        "[i] XorPosDecrypt() works in-place; keep the encrypted array writable (do not mark it const).\n"
        "[i] For C-string keys, exclude the null terminator (sizeof(key) - 1) if it was not part of encryption.\n"
        "[i] Check the bool return value (false on null pointers or zero length).\n"
        "Example:\n"
        "[i]   if (!XorPosDecrypt(payload, sizeof(payload), key, keySize)) { /* error */ }\n";

    printf("%s", kInstructions);
}

void XorPositionDependendEncryption::PrintDecryptionCode()
{
    static constexpr const char* kXorPosDecryptStub = R"(
bool XorPosDecrypt(unsigned char* data, size_t dataSize, const unsigned char* key, size_t keySize)
{
    if (!data || !key || dataSize == 0 || keySize == 0)
        return false;

    for (size_t i = 0; i < dataSize; ++i)
    {
        data[i] ^= key[i % keySize] ^ static_cast<unsigned char>(i);
    }

    return true;
}
)";

    printf("%s", kXorPosDecryptStub);
}