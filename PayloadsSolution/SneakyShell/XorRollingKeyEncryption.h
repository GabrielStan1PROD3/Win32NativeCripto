#pragma once
#include "Interfaces.h"
class XorRollingKeyEncryption :public  IEncryptor 
{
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

