#pragma once
#include <windows.h>
#include "Interfaces.h"
#include "Constants.h"

struct Rc4Context
{
	int i = { 0 };
	int j = { 0 };
	unsigned char s[Constant::RC4_KEY_SIZE];
};

class Rc4Encryptor : public IEncryptor
{
	Rc4Context keyContext { };
	bool Rc4KeyGenerator(const unsigned char* key,size_t keySize);
 public:
	void PrintEncryptionInstructions() override;
	void PrintDecryptionCode()		   override;
	
	bool Encrypt(
		IN unsigned char* buffer, 
		IN size_t bufferlength,
		IN unsigned char* key,
		IN size_t keySize,
		IN bool alocateBySystem,
		IN_OUT unsigned char** encryptedBuffer,
		IN_OUT size_t* eBufferSize) override;
	
	bool Decrypt(
		IN unsigned char* buffer,
		IN size_t bufferlength,
		IN unsigned char* key,
		IN size_t keySize,
		IN bool alocateBySystem,
		IN_OUT unsigned char** dencryptedBuffer,
		IN_OUT size_t* eBufferSize) override;
	
	bool DeleteAndZero(IN unsigned char* buffer, IN size_t size) override;

};

