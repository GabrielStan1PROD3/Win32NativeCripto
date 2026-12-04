#include "Pkcs7Padder.h"
#include <windows.h>
void Pkcs7Padder::forceDefault()
{
	_paddedBuffer	 = nullptr;
	_bufferSize		 = 0;
	_blockSize		 = 0;
	_paddingSize	 = 0;
}
void Pkcs7Padder::freeBuffer(unsigned char* paddedBuffer, size_t bufferSize)
{
	if (_paddedBuffer)
	{
		if (bufferSize > 0)
		RtlSecureZeroMemory(_paddedBuffer, _bufferSize);
		
		
		::HeapFree(GetProcessHeap(), 0, _paddedBuffer);
		_paddedBuffer = nullptr;
	}
}
Pkcs7Padder::Pkcs7Padder(size_t blockSize):_blockSize{blockSize} {	}

unsigned char* Pkcs7Padder::GetPaddedBuffer()
{
	return _paddedBuffer;
}

size_t Pkcs7Padder::GetSize()
{
	return _bufferSize;
}

size_t Pkcs7Padder::GetBlockSize()
{
	return _blockSize;
}

size_t Pkcs7Padder::GetPaddingSize()
{
	return _paddingSize;
}

bool Pkcs7Padder::PKCS7PadBuffer(unsigned char* buffer, size_t bufferSize)
{
	if (!buffer || bufferSize == 0) return false;
	
	unsigned char* temp = { nullptr };
	size_t padLength = _blockSize - (bufferSize % _blockSize);
	size_t paddedSize = bufferSize + padLength;

	temp = static_cast<unsigned char*>(
	::HeapAlloc(GetProcessHeap(), 0, paddedSize)
		);

	if (!temp) return false;

	for(size_t i = { 0 }; i < bufferSize ; ++ i)
	{
		temp[i] = buffer[i];
	}
	for(size_t i = bufferSize; i < paddedSize;++i)
	{
		temp[i] = static_cast<unsigned char>(padLength);
	}
	_paddingSize	 = padLength;
	_paddedBuffer	 = temp;
	_bufferSize	     = paddedSize;
	return true;
}

Pkcs7Padder::Pkcs7Padder(const Pkcs7Padder& other)
{
	
	if (other._paddedBuffer && other._bufferSize > 0)
	{
	unsigned char*	temp = static_cast<unsigned char*>(
	::HeapAlloc(GetProcessHeap(), 0, other._bufferSize)
		);

		if (temp)
		{
			for (size_t i = 0; i < other._bufferSize; ++i) 
			{
				temp[i] = other._paddedBuffer[i];
			}

			_paddedBuffer = temp;
			_bufferSize	  = other._bufferSize;
			_blockSize	  = other._blockSize;
			_paddingSize  = other._paddingSize;
		}
	}
}

Pkcs7Padder::Pkcs7Padder(Pkcs7Padder&& other) noexcept :
_paddedBuffer{other._paddedBuffer},
  _paddingSize{other._paddingSize},
	_bufferSize{other._bufferSize},
	  _blockSize{other._blockSize}
{
	other.forceDefault();
}

Pkcs7Padder& Pkcs7Padder::operator=(const Pkcs7Padder& other)
{
	if (this != &other)
	{
		freeBuffer(_paddedBuffer, _bufferSize);
		if (other._paddedBuffer && other._bufferSize > 0)
		{
			unsigned char* temp = static_cast<unsigned char*>(
				::HeapAlloc(GetProcessHeap(), 0, other._bufferSize)
				);

			if (temp)
			{
				for (size_t i = 0; i < other._bufferSize; ++i)
				{
					temp[i] = other._paddedBuffer[i];
				}

				_paddedBuffer	 = temp;
				_bufferSize		 = other._bufferSize;
				_blockSize		 = other._blockSize;
				_paddingSize	 = other._paddingSize;
			}
		}
	}
	return *this;
}

Pkcs7Padder& Pkcs7Padder::operator=( Pkcs7Padder&& other) noexcept
{
	if(this != &other)
	{

		freeBuffer(_paddedBuffer, _bufferSize);

		_paddedBuffer = other._paddedBuffer;
		_paddingSize  =  other._paddingSize;
		_bufferSize	  =   other._bufferSize;
		_blockSize	  =	   other._blockSize;
		other.forceDefault();
	}
	return *this;
}

Pkcs7Padder::~Pkcs7Padder()
{
	freeBuffer(_paddedBuffer,_bufferSize);
}


