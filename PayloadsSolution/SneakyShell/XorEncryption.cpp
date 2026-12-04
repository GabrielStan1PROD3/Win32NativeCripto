
#include "XorEncryption.h"
#include "Windows.h"
#include <stdio.h>
bool XorEncryption::Encrypt(
    IN unsigned char* buffer,
    IN size_t bufferlength,
    IN unsigned char* key, 
    IN size_t keySize,
    IN bool allocateBySystem,
    IN_OUT unsigned char** encryptedBuffer,
    IN_OUT size_t* bufferSize)
{
    
    
    if (!buffer || !key || bufferlength == 0 || keySize == 0) return false;
    if (!encryptedBuffer || !bufferSize) return false;
    
    unsigned char* temp = nullptr;

    if (allocateBySystem)
    {
        if (*encryptedBuffer != nullptr) return false;
        temp = static_cast<unsigned char*>(
            ::HeapAlloc(GetProcessHeap(), 0, bufferlength)
            );

        if (!temp) return false;
    }
    else
    {
        if (*encryptedBuffer == nullptr || *bufferSize < bufferlength) return false;
        temp = *encryptedBuffer;
    }
    for (size_t i = 0 ; i < bufferlength ; ++i)
    {
        temp[i] = buffer[i] ^ key[i %keySize];
    }


    *bufferSize = bufferlength;
    *encryptedBuffer = temp;
    return true;
}

bool XorEncryption::Decrypt(
    IN unsigned char* buffer,
    IN size_t bufferLength, 
    IN unsigned char* key,
    IN size_t keySize,
    IN bool alocateBySystem,
    IN_OUT unsigned char** dencryptedBuffer,
    IN_OUT size_t* eBufferSize)
{

    return Encrypt(buffer,
             bufferLength,
                      key,
                  keySize,
          alocateBySystem,
         dencryptedBuffer,
             eBufferSize);
}

bool XorEncryption::DeleteAndZero(IN unsigned char* buffer,IN size_t size)
{
    if (!buffer || !size) return false;

     ::RtlSecureZeroMemory(buffer, size);
    
    return ::HeapFree(GetProcessHeap(), 0, buffer);
}

void XorEncryption::PrintEncryptionInstructions()
{

    static constexpr const char* kInstructions =
        "[i] Simple XOR Encryption \n"
        "Requirements:\n"
        "[i] Input buffer must be valid and at least 1 byte long.\n"
        "[i] Key must be a valid string / byte array (minimum 1 character).\n"
        "[i]Output buffer has the exact same size as the input (1:1).\n"
        "Decryption usage:\n"
        "[i] XOR is symmetric: use the exact same key and keySize for decryption.\n"
        "[i] XorDecrypt() works in-place; keep the encrypted array writable (do not mark it const).\n"
        "[i] For C-string keys, exclude the null terminator (sizeof(key) - 1) if it was not part of encryption.\n"
        "[i] Check the bool return value (false on null pointers or zero length).\n"
        "[i] Example: if (!XorDecrypt(payload, sizeof(payload), key, keySize)) { /* error */ }\n";

    printf("%s", kInstructions);

}

void XorEncryption::PrintDecryptionCode()
{
    constexpr const char* kXorDecryptStub = R"(
bool XorDecrypt(unsigned char* data, size_t dataSize, const unsigned char* key, size_t keySize)
{
    if (!data || !key || dataSize == 0 || keySize == 0)
        return false;

    for (size_t i = 0; i < dataSize; ++i)
    {
        data[i] ^= key[i % keySize];
    }

    return true;
}
)";
    printf("%s", kXorDecryptStub);
}
