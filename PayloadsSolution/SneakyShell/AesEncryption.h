#pragma once
#include "Interfaces.h"
#include <stdint.h>
#include <stdio.h>
#include "Constants.h"
struct State
{
	unsigned char bytes[4][4];

};
struct AesTables
{
	unsigned char sbox	  [256];
	unsigned char inv_sbox[256];
};




class AesEncryption : public IEncryptor
{
	AesTables sTables;
	unsigned char IV[Constant::AES_IV_SIZE];
	AesEncryption(unsigned char* IV);


	// Inherited via IEncryptor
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

