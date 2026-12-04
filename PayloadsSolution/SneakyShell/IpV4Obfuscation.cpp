#include "IpV4Obfuscation.h"

void IPv4Obfuscation::GenerateIpv4(
	IN  unsigned char *bytes,
	OUT unsigned char *outIp)
{
	size_t position = 0;
	for (size_t i = 0 ; i < Constant::IPV4; ++i)
	{
		
		unsigned char byte = bytes[i];
		if (i > 0) outIp[position++] = '.';
		if (byte >= 100)
		{
			outIp[position++] = static_cast<unsigned char>('0' +  byte / 100);
			outIp[position++] = static_cast<unsigned char>('0' + (byte /  10) % 10);
			outIp[position++] = static_cast<unsigned char>('0' +  byte		  % 10);
		}
		else if (byte >= 10)
		{
			outIp[position++] = static_cast<unsigned char>('0' + (byte / 10) % 10);
			outIp[position++] = static_cast<unsigned char>('0' +  byte		 % 10);
		}
		else
		{
			outIp[position++] = static_cast<unsigned char>('0' + byte);
		}
	}
	outIp[position] = '\0';
}

void IPv4Obfuscation::RevertToShell(
	IN  unsigned char *inIp,
	OUT unsigned char *outBytes)
{
	constexpr  unsigned char zeroAscii = { 48 };	// 0 ascii
	unsigned  char currentValue		   = { 0 };		// one byte number 
	size_t byteIndex				   = { 0 };		// index of byte 
	
	for (size_t i = 0 ; i < Constant::IPV4_ARRAY_CAPACITY ; ++i)
	{

		char c = inIp[i];
		if (c == 0 || c =='.')
		{
			outBytes[byteIndex++] = currentValue;
			currentValue = 0;

			if (c == '\0' || byteIndex == 4) break;
		}
		else 
		{
			currentValue = static_cast<unsigned char>(currentValue * 10 + (c - zeroAscii));
		}

	}
}



void IPv4Obfuscation::PrintEncryptionInstructions()
{

}

void IPv4Obfuscation::PrintDecryptionCode()
{
}


void IPv4Obfuscation::DeleteAndZero()
{
}

bool IPv4Obfuscation::Transform(
	IN unsigned char* pShellcode,
	IN size_t sShellcodeSize,
	OUT ObfuscatedMatrix& matrix)
{
	unsigned char** ppMatrix     = { nullptr };
	unsigned char* pPaddedBuffer = { nullptr };
	size_t stringCapacity        = { Constant::IPV4_ARRAY_CAPACITY };
	size_t chunkSize			 = { 0 };
	size_t paddedSize			 = { 0 };
	size_t paddingSize		     = { 0 };

	if (!pShellcode || sShellcodeSize == 0) 
		return false;
	

	if(!_padder.PKCS7PadBuffer(pShellcode, sShellcodeSize)) 
		return false;
	
	paddedSize    = _padder.GetSize();
	chunkSize	  = _padder.GetSize() / Constant::IPV4;
	paddingSize   = _padder.GetPaddingSize();
	pPaddedBuffer = _padder.GetPaddedBuffer();
	
	matrix.SetChunkSize(chunkSize);
	matrix.SetStringSize(stringCapacity);
	matrix.SetPaddingSize(paddingSize);
	
	if (!matrix.AllocateMemory()) return false;

	ppMatrix = matrix.GetPayload();

	for (size_t i = { 0 }, j = { 0 }; i < paddedSize && j < chunkSize; i += 4, ++j)
	{
		
		GenerateIpv4(pPaddedBuffer + i, ppMatrix[j]);
	}

	return true;
}

bool IPv4Obfuscation::Reverse(
	IN ObfuscatedMatrix& matrix,
	IN unsigned char* shellCode,
	OUT size_t* initSize)
{
	size_t chunk			= matrix.GetChunkSize();
	size_t stringSize		= matrix.GetStringSize();
	size_t paddingSize		= matrix.GetPaddingSize();
	size_t arrayPaddedSize  = chunk * 4;
	size_t finalArraySize   = arrayPaddedSize - paddingSize;


	unsigned char** m  = matrix.GetPayload();
	if (!shellCode && !initSize) return false;
	if(chunk   == 0     ||
	   stringSize  == 0 ||
	   paddingSize == 0 ||
	   !m)
	return false;

	for(size_t i = 0, j=0 ; i < chunk && j < arrayPaddedSize ; ++i, j+=4)
	{
		RevertToShell(m[i], (shellCode + j));
	}
	for(size_t i = finalArraySize ; i< arrayPaddedSize ; ++i )
	{
		shellCode[i] = '\0';
	}
	*initSize = finalArraySize;
	return true;
}



