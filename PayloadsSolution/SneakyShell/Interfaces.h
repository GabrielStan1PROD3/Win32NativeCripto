#pragma once
#include "Constants.h"
#include "ObfuscatedMatrix.h"
#include <stdio.h>
#ifndef IN
#define IN
#endif
#ifndef OUT
#define OUT
#endif
#ifndef IN_OUT
#define IN_OUT
#endif  

class IEncryptor
{
public :
	virtual bool Encrypt(
		IN unsigned char* buffer,
		IN size_t bufferlength,
		IN	unsigned char* key,
		IN size_t keySize,
		IN bool alocateBySystem,
		IN_OUT unsigned char** encryptedBuffer,
		IN_OUT size_t* eBufferSize)	= 0;
	
	virtual bool Decrypt	
	   (IN unsigned char* buffer,
		IN size_t bufferlength,
		IN	unsigned char* key,
		IN size_t keySize,
		IN bool alocateBySystem,
		IN_OUT unsigned char** dencryptedBuffer,
		IN_OUT size_t* eBufferSize) = 0;
	
	virtual bool DeleteAndZero(IN unsigned char* buffer, IN size_t size) = 0;
	virtual void PrintEncryptionInstructions()							 = 0;
	virtual void PrintDecryptionCode()									 = 0;
	virtual ~IEncryptor() = default;
	 
};
class ITransformer
{
public:
	virtual bool  Transform(
		IN unsigned char* pShellcode,
		IN size_t sShellcodeSize,
		OUT ObfuscatedMatrix& matrix) = 0;
	
	virtual bool  Reverse(
		IN ObfuscatedMatrix& matrix,
		IN_OUT unsigned char** shellCode,
		IN_OUT size_t* initSize) = 0;

	virtual void DeleteAndZero()				= 0;
	virtual void PrintEncryptionInstructions()  = 0;
	virtual void PrintDecryptionCode()			= 0;
	~ITransformer() = default;
};
struct EncryptorEntry
{
	const char* name;
	IEncryptor* instance;
};


struct TransformerEntry
{
	const char* name;
	ITransformer* instance;
};

