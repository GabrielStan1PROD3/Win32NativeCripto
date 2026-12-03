
#include "XorEncryption.h"
#include "Windows.h"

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
