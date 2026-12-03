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
		keyContext.s[i] = i;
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
	if( !Rc4KeyGenerator( key, keySize )) return false;
	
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
