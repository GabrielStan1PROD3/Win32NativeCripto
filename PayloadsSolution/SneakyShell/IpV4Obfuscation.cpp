#include "IpV4Obfuscation.h"

void IpV4Obfuscation::GenerateIpv4(IN unsigned char (& bytes)[Constant::IPV4],
	OUT unsigned char (&outIp)[Constant::IPV4_ARRAY_CAPACITY])
{
	size_t position = 0;
	for (size_t i = 0 ; i < 4 ; ++i)
	{
		
		unsigned char byte = bytes[i];
		if (i > 0) outIp[i] = '.';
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

void IpV4Obfuscation::RevertToShell(
	IN unsigned char(&inIp)[Constant::IPV4_ARRAY_CAPACITY],
	OUT unsigned char(&pOutBytes)[Constant::IPV4])
{
	constexpr  unsigned char zeroAscii = { 48 }; // 0 ascii
	unsigned  char currentValue		   = { 0 };	 // one byte number 
	size_t byteIndex				   = { 0 };   // index of byte 
	
	for (size_t i = 0 ; i < Constant::IPV4_ARRAY_CAPACITY ; ++i)
	{

		char c = inIp[i];
		if (c == 0 || c =='.')
		{
			pOutBytes[byteIndex++] = currentValue;
			currentValue = 0;

			if (c == '\0' || byteIndex == 4) break;
		}
		else 
		{
			currentValue = static_cast<unsigned char>(currentValue * 10 + (c - zeroAscii));
		}

	}
}



void IpV4Obfuscation::DeleteAndZero()
{
}

bool IpV4Obfuscation::Transform(
	IN unsigned char* pShellcode,
	IN size_t sShellcodeSize,
	IN bool allocateBySystem,
	IN_OUT unsigned char** pPaddedObfuscated,
	IN_OUT size_t finalSize)
{
	return false;
}

bool IpV4Obfuscation::Reverse(
	IN unsigned char* pIpArray,
	IN size_t sIpArraySize,
	IN bool allocateBySystem,
	IN_OUT unsigned char** shellCode,
	IN_OUT size_t initSize)
{
	return false;
}


