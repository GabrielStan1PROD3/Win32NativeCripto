#pragma once
class Pkcs7Padder
{
	unsigned char* _paddedBuffer = { nullptr };
	size_t _bufferSize			 = { 0 };
	size_t _paddingSize			 = { 0 };
	size_t _blockSize			 = { 0 };
	void forceDefault();
	void freeBuffer(unsigned char* paddedBuffer, size_t bufferSize);
public:
	explicit Pkcs7Padder(size_t blockSize);
	unsigned char* GetPaddedBuffer();
	size_t GetSize();
	size_t GetBlockSize();
	size_t GetPaddingSize();
	bool PKCS7PadBuffer(unsigned char* buffer, size_t bufferSize);
	
	Pkcs7Padder(const Pkcs7Padder& other);
	Pkcs7Padder( Pkcs7Padder&& other) noexcept;
	Pkcs7Padder& operator = (const Pkcs7Padder& other);
	Pkcs7Padder& operator = (Pkcs7Padder&& other) noexcept;
	~Pkcs7Padder();

};

