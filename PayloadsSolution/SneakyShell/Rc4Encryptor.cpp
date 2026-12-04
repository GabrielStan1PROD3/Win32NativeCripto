#include "Rc4Encryptor.h"

bool Rc4Encryptor::Rc4KeyGenerator(const unsigned char* key, size_t keySize)
{
	if (!key || keySize == 0) return false;
//#1 
	keyContext.i	   =  0;
	keyContext.j	   =  0;
	unsigned char temp =  0;
	
	
//#2
	for (size_t i =0; i < Constant::RC4_KEY_SIZE; ++i)
	{
		keyContext.s[i] = static_cast<unsigned char>(i);
	}

	//#3
	for (size_t i = { 0 }, j = { 0 }; i < Constant::RC4_KEY_SIZE; ++i)
	{

	//#4
		j = (j + keyContext.s[i] + key[i % keySize]) % Constant::RC4_KEY_SIZE;
		
	//#5

		temp			= keyContext.s[i];
		keyContext.s[i] = keyContext.s[j];
		keyContext.s[j] =			 temp;
	}
	return true;
	/*
	#1 Restoring
	#2 Generating IDENTITY PERMUTATIONS
	#3 Starting the process 256 iterations
	#4 Randomize index for j
	#5 Swap between values
	*/

}

bool Rc4Encryptor::Encrypt(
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
	unsigned char* tempBuffer = { nullptr };
	unsigned char tempSwap = 0;
	
	
	if (alocateBySystem)
	{
		if (*encryptedBuffer != nullptr) return false;
		tempBuffer = static_cast<unsigned char*>(
			::HeapAlloc(GetProcessHeap(), 0, bufferlength)
			);
		if (!tempBuffer) return false;
	}
	else 
	{
		if (*encryptedBuffer == nullptr || *eBufferSize < bufferlength) return false;
		tempBuffer = *encryptedBuffer;
	}
		
	if (!Rc4KeyGenerator(key, keySize)) return false;

	for (size_t k = {0}; k < bufferlength; ++k)
	{
//#1
		keyContext.i = ( k + 1 ) % 256;
		keyContext.j = ( keyContext.j + keyContext.s[keyContext.i] ) % 256;

//#2
		tempSwap				   = keyContext.s[keyContext.i];
		keyContext.s[keyContext.i] = keyContext.s[keyContext.j];
		keyContext.s[keyContext.j] =				   tempSwap;

//#3
		unsigned char rnd = keyContext.s[(keyContext.s[keyContext.i] + keyContext.s[keyContext.j]) % Constant::RC4_KEY_SIZE];
		tempBuffer[k] = buffer[k] ^ rnd;
	}
	*eBufferSize = bufferlength;
	*encryptedBuffer = tempBuffer;
	RtlSecureZeroMemory(&keyContext, sizeof(keyContext));
	return true;
	
	/*
	#1 suffle indexes
	#2 swapping
	#3 randomize access && crypt
	*/
}

bool Rc4Encryptor::Decrypt(
	IN unsigned char* buffer,
	IN size_t bufferlength,
	IN unsigned char* key,
	IN size_t keySize,
	IN bool alocateBySystem,
	IN_OUT unsigned char** dencryptedBuffer,
	IN_OUT size_t* eBufferSize)
{
	return Encrypt(buffer,
			 bufferlength,
					  key,
				  keySize,
		  alocateBySystem,
		 dencryptedBuffer,
			 eBufferSize);
}

bool Rc4Encryptor::DeleteAndZero(IN unsigned char* buffer, IN size_t size)
{
	if (!buffer || !size) return false;

	::RtlSecureZeroMemory(buffer, size);
	return ::HeapFree(GetProcessHeap(), 0, buffer);
}

void Rc4Encryptor::PrintEncryptionInstructions()
{
	static constexpr const char* kInstructions =
		"[i] === RC4 Stream Encryption ===\n"
		"Requirements:\n"
		"[i] Input buffer must be valid and at least 1 byte long.\n"
		"[i] Key must be a valid string / byte array (1 to 256 bytes; bytes past 256 are ignored by KSA).\n"
		"[i] Output buffer has the exact same size as the input (1:1 stream cipher).\n"
		"Decryption usage:\n"
		"[i] RC4 is symmetric: use the exact same key and keySize for decryption.\n"
		"[i] Initialize a fresh Rc4KeyContext via Rc4InitContext() before calling Rc4Decrypt().\n"
		"[i] Context is stateful: reuse it only for sequential chunks of the same stream; re-init for a new buffer.\n"
		"[i] Rc4Decrypt() works in-place; keep the encrypted array writable (do not mark it const).\n"
		"[i] For C-string keys, exclude the null terminator (sizeof(key) - 1) if it was not part of encryption.\n"
		"[i] Call Rc4ZeroContext(&ctx) after decryption to wipe the S-box and indices from the stack.\n"
		"[i] Check bool return values (false on null pointers or zero length).\n"
		"Example:\n"
		"[i]   Rc4KeyContext ctx = {};\n"
		"[i]   if (Rc4InitContext(&ctx, key, keySize) && Rc4Decrypt(&ctx, payload, sizeof(payload)))\n"
		"[i]       Rc4ZeroContext(&ctx);\n";

	printf("%s", kInstructions);
}

void Rc4Encryptor::PrintDecryptionCode()
{
	static constexpr const char* kRc4DecryptStub = R"(
struct Rc4KeyContext
{
    unsigned char s[256];
    size_t        i;
    size_t        j;
};

bool Rc4InitContext(Rc4KeyContext* ctx, const unsigned char* key, size_t keySize)
{
    if (!ctx || !key || keySize == 0)
        return false;

    ctx->i = 0;
    ctx->j = 0;

    for (size_t i = 0; i < 256; ++i)
        ctx->s[i] = static_cast<unsigned char>(i);

    for (size_t i = 0, j = 0; i < 256; ++i)
    {
        j = (j + ctx->s[i] + key[i % keySize]) % 256;

        unsigned char temp = ctx->s[i];
        ctx->s[i]          = ctx->s[j];
        ctx->s[j]          = temp;
    }

    return true;
}

bool Rc4Decrypt(Rc4KeyContext* ctx, unsigned char* data, size_t dataSize)
{
    if (!ctx || !data || dataSize == 0)
        return false;

    for (size_t k = 0; k < dataSize; ++k)
    {
        ctx->i = (ctx->i + 1) % 256;
        ctx->j = (ctx->j + ctx->s[ctx->i]) % 256;

        unsigned char temp = ctx->s[ctx->i];
        ctx->s[ctx->i]     = ctx->s[ctx->j];
        ctx->s[ctx->j]     = temp;

        unsigned char rnd = ctx->s[(ctx->s[ctx->i] + ctx->s[ctx->j]) % 256];
        data[k] ^= rnd;
    }

    return true;
}

void Rc4ZeroContext(Rc4KeyContext* ctx)
{
    if (!ctx)
        return;

    volatile unsigned char* p = reinterpret_cast<volatile unsigned char*>(ctx);
    for (size_t k = 0; k < sizeof(Rc4KeyContext); ++k)
        p[k] = 0;
}
)";

	printf("%s", kRc4DecryptStub);
}
