#pragma once
#include "Constants.h"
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
	virtual ~IEncryptor() = default;
	 
};
class ITransformer
{
public:
	virtual bool  Transform(
		IN unsigned char* pShellcode,
		IN size_t sShellcodeSize,
		IN bool allocateBySystem,
		IN_OUT unsigned char** pPaddedObfuscated,
		IN_OUT size_t finalSize) = 0;
	
	virtual bool  Reverse(
		IN unsigned char* pIpArray,
		IN size_t sIpArraySize,
		IN bool allocateBySystem,
		IN_OUT unsigned char** shellCode,
		IN_OUT size_t initSize) = 0;

	virtual void  DeleteAndZero()	 = 0;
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

struct UserData
{
	unsigned char* user_payload;
	unsigned char* algorithmChoice;
	size_t size;
	size_t capacity;
	unsigned char userKey[Constant::MAX_KEY_SIZE];
	size_t keySize;
};