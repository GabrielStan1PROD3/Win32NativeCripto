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
