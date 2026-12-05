#pragma once
#include <windows.h>
class ObfuscatedMatrix
{

	unsigned char** _payload = { nullptr };
	size_t  _chunks	 	 = { 0 };
	size_t  _size		 = { 0 };
	size_t  _paddingSize = { 0 };
	void _releaseMemory();
	void _forceDefault();
public:
	ObfuscatedMatrix() = default;
	ObfuscatedMatrix(size_t chunkSize, size_t stringSize) 
		: _chunks{chunkSize}, _size{stringSize}{ }
	ObfuscatedMatrix(const ObfuscatedMatrix& other);
	ObfuscatedMatrix(ObfuscatedMatrix&& other) noexcept;
	ObfuscatedMatrix& operator=(const ObfuscatedMatrix& other);
	ObfuscatedMatrix& operator=(ObfuscatedMatrix&& other) noexcept;
	~ObfuscatedMatrix();
	bool AllocateMemory();

	unsigned char** GetPayload() { return _payload;}
	 size_t GetChunkSize()		 { return _chunks;}
	 size_t GetStringSize()		 { return _size;}
	 size_t GetPaddingSize()     { return _paddingSize;}
	 void   SetChunkSize  (size_t chunkSize)	{ _chunks = chunkSize; }
	 void   SetStringSize (size_t stringSize)   { _size =stringSize; }
	 void   SetPaddingSize(size_t paddingSize)  { _paddingSize = paddingSize; }
};

