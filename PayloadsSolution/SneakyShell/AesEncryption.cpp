#include "AesEncryption.h"

bool AesEncryption::Encrypt(
    IN unsigned char* buffer,
    IN size_t bufferlength,
    IN unsigned char* key,
    IN size_t keySize,
    IN bool alocateBySystem,
    IN_OUT unsigned char** encryptedBuffer,
    IN_OUT size_t* eBufferSize)
{
    return false;
}

bool AesEncryption::Decrypt(
    IN unsigned char* buffer,
    IN size_t bufferlength,
    IN unsigned char* key,
    IN size_t keySize,
    IN bool alocateBySystem,
    IN_OUT unsigned char** dencryptedBuffer,
    IN_OUT size_t* eBufferSize)
{
    return false;
}

bool AesEncryption::DeleteAndZero(IN unsigned char* buffer, IN size_t size)
{
    return false;
}
