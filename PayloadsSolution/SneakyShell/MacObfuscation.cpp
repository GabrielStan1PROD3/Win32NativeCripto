#include "MacObfuscation.h"

void MacObfuscation::GenerateMac(IN unsigned char* bytes, OUT unsigned char* outMac)
{
    constexpr unsigned char HEX[]{ "0123456789ABCDEF" };
    for (size_t i = 0 ; i < Constant::MAC ; ++i)
    {
        *outMac++ = HEX[bytes[i] >> 4];
        *outMac++ = HEX[bytes[i] & 0x0F];

        if(i < Constant::MAC -1)
        {
            *outMac++ = '-';
        }
    }
    *outMac = '\0';
}

void MacObfuscation::RevertToShell(IN unsigned char* inMac, OUT unsigned char* outBytes)
{
    unsigned char high = { 0 };
    unsigned char low  = { 0 };


    for (size_t i = 0 ; i < Constant::MAC; ++i)
    {
        if(*inMac == '-')
        {
            inMac++;
        }
        high = _parser.HexToNibble(*inMac++);
        low  = _parser.HexToNibble(*inMac++);
        outBytes[i] = (high << 4) | low;
    }
}

bool MacObfuscation::Transform(IN unsigned char* pShellcode, IN size_t sShellcodeSize, OUT ObfuscatedMatrix& matrix)
{
    unsigned char** ppMatrix     = { nullptr };
    unsigned char* pPaddedBuffer = { nullptr };
    size_t stringCapacity        = { Constant::MAC_ARRAY_CAPACITY };
    size_t chunkSize             = { 0 };
    size_t paddedSize            = { 0 };
    size_t paddingSize           = { 0 };


    if (!pShellcode || sShellcodeSize == 0) 
        return false;

    if (!_padder.PKCS7PadBuffer(pShellcode, sShellcodeSize))
        return false;

    paddedSize       = _padder.GetSize();
    chunkSize        = _padder.GetSize() / Constant::MAC;
    paddingSize      = _padder.GetPaddingSize();
    pPaddedBuffer    = _padder.GetPaddedBuffer();

    matrix.SetChunkSize(chunkSize);
    matrix.SetStringSize(stringCapacity);
    matrix.SetPaddingSize(paddingSize);

    if (!matrix.AllocateMemory())
        return false;

    ppMatrix = matrix.GetPayload();

    for (size_t i = { 0 }, j = { 0 } ; i < paddedSize && j < chunkSize; i+=Constant::MAC, ++j)
    {
        GenerateMac(pPaddedBuffer + i, ppMatrix[j]);
    }
    return true;
}

bool MacObfuscation::Reverse(IN ObfuscatedMatrix& matrix, IN_OUT unsigned char* shellCode, IN_OUT size_t* initSize)
{
    size_t chunk             = matrix.GetChunkSize();
    size_t stringSize        = matrix.GetStringSize();
    size_t paddingSize       = matrix.GetPaddingSize();
    size_t arrayPaddedSize   = chunk * Constant::MAC;
    size_t finalArraySize    = arrayPaddedSize - paddingSize;
    unsigned char** ppMatrix = matrix.GetPayload();
    if (!shellCode || !initSize) return false;
    if (chunk == 0 || stringSize == 0 || paddingSize == 0 || !ppMatrix)
        return false;

    for (size_t i = 0, j = 0; i < chunk && j < arrayPaddedSize; ++i, j += Constant::MAC)
    {
        RevertToShell(ppMatrix[i], (shellCode + j));
    }
    for (size_t i = finalArraySize; i < arrayPaddedSize; ++i)
    {
        shellCode[i] = '\0';
    }
    *initSize = finalArraySize;
    return true;
    
}

void MacObfuscation::PrintEncryptionInstructions()
{
    printf("%s", R"(
[i] MAC Obfuscation Instructions:
[i] Input payload must be padded to a multiple of 6 bytes (1 MAC string = 6 bytes).
[i] Each byte is split into high (b >> 4) and low (b & 0x0F) nibbles and mapped to ASCII hex.
[i] A '-' separator is inserted after every 1 byte (2 hex chars), except the last byte.
[i] Each resulting MAC string requires 18 bytes (17 chars + null terminator).
)");
}

void MacObfuscation::PrintDecryptionCode()
{
    printf("%s", R"(
constexpr unsigned char HexToNibble(unsigned char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return 0;
}

void DeobfuscateMac(const char* macStrings[], size_t count, unsigned char* outBuffer) {
    unsigned char* dst = outBuffer;

    for (size_t s = 0; s < count; ++s) {
        const unsigned char* p = reinterpret_cast<const unsigned char*>(macStrings[s]);

        for (size_t i = 0; i < 6; ++i) {
            if (*p == '-') {
                ++p;
            }
            unsigned char high = HexToNibble(*p++);
            unsigned char low  = HexToNibble(*p++);
            *dst++ = (high << 4) | low;
        }
    }
}
)");
}
