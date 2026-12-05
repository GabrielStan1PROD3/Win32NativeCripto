#include "Ipv6Obfuscation.h"

void Ipv6Obfuscation::GenerateIpv6(IN  unsigned char* bytes,
    OUT unsigned char* outIp)
{
    constexpr unsigned char HEX[]{ "0123456789ABCDEF" };

    for (size_t i = 0 ; i < Constant::IPV6 ; ++i)
    {
        *outIp++ = HEX[bytes[i] >> 4];
        *outIp++ = HEX[bytes[i] & 0x0F];
        if( (i&0x01) && i < (Constant::IPV6 -1) )  //  if (odd &&  ...)
        {
            *outIp++ = ':';
        }
       
    }
    *outIp = '\0';
}

void Ipv6Obfuscation::RevertToShell(
    IN  unsigned char* inIp,
    OUT unsigned char* outBytes
)
{
    unsigned char high = 0;
    unsigned char low = 0;

    for (size_t i = 0; i < Constant::IPV6; ++i)
    {
        if (*inIp == ':')
        {
            *inIp++;
        }

        high = _parser.HexToNibble(*inIp++);
        low = _parser.HexToNibble(*inIp++);

        outBytes[i] = (high << 4) | low;
    }
}

bool Ipv6Obfuscation::Transform(IN unsigned char* pShellcode, IN size_t sShellcodeSize, OUT ObfuscatedMatrix& matrix)
{
    unsigned char** ppMatrix       = { nullptr };
    unsigned char* pPaddedBuffer   = { nullptr };
    size_t stringCapacity          = { Constant::IPV6_ARRAY_CAPACITY };
    size_t chunkSize               = { 0 };
    size_t paddedSize              = { 0 };
    size_t paddingSize             = { 0 };

    if (!pShellcode || sShellcodeSize == 0) return false;
    
    if (!_padder.PKCS7PadBuffer(pShellcode, sShellcodeSize))
        return false;

    paddedSize       = _padder.GetSize();
    chunkSize        = _padder.GetSize() / Constant::IPV6;
    paddingSize      = _padder.GetPaddingSize();
    pPaddedBuffer    = _padder.GetPaddedBuffer();

    matrix.SetChunkSize(chunkSize);
    matrix.SetStringSize(stringCapacity);
    matrix.SetPaddingSize(paddingSize);

    if (!matrix.AllocateMemory())
        return false;

    ppMatrix = matrix.GetPayload();
    for (size_t i = { 0 }, j = { 0 }; i < paddedSize && j < chunkSize; i += Constant::IPV6, ++j)
    {

        GenerateIpv6(pPaddedBuffer + i, ppMatrix[j]);
    }
     return true;
}

bool Ipv6Obfuscation::Reverse(
    IN ObfuscatedMatrix& matrix,
    IN_OUT unsigned char* shellCode, IN_OUT size_t* initSize)
{
    size_t chunk                 = matrix.GetChunkSize();
    size_t stringSize            = matrix.GetStringSize();
    size_t paddingSize           = matrix.GetPaddingSize();
    size_t arrayPaddedSize       = chunk * Constant::IPV6;
    size_t finalArraySize        = arrayPaddedSize - paddingSize;

    unsigned char** ppMatrix = matrix.GetPayload();
    if (!shellCode || !initSize) return false;
    if (chunk == 0 || stringSize == 0 || paddingSize == 0 || !ppMatrix) 
        return false;

    for (size_t i = 0, j = 0; i < chunk && j < arrayPaddedSize; ++i, j += Constant::IPV6)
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

void Ipv6Obfuscation::PrintEncryptionInstructions()  {
    printf("%s", R"(
[i] IPv6 Obfuscation Instructions:
[i] Input payload must be padded to a multiple of 16 bytes (1 IPv6 string = 16 bytes).
[i] Each byte is split into high (b >> 4) and low (b & 0x0F) nibbles and mapped to ASCII hex.
[i] A ':' separator is inserted after every 2 bytes (4 hex chars), except the last block.
[i] Each resulting IPv6 string requires 40 bytes (39 chars + null terminator).
)");
}

void Ipv6Obfuscation::PrintDecryptionCode()
{
    printf("%s", R"(
constexpr unsigned char HexToNibble(unsigned char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return 0;
}

void DeobfuscateIpv6(const char* ipv6Strings[], size_t count, unsigned char* outBuffer) {
    unsigned char* dst = outBuffer;

    for (size_t s = 0; s < count; ++s) {
        const unsigned char* p = reinterpret_cast<const unsigned char*>(ipv6Strings[s]);

        for (size_t i = 0; i < 16; ++i) {
            if (*p == ':') {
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
