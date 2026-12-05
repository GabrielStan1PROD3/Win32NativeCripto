#pragma once
#include <Windows.h>
#include <stdio.h>
#include "ObfuscatedMatrix.h"
static void DumpHexMemory(IN const unsigned char* data,IN size_t bufferSize)
{
	if (!data || bufferSize == 0) return;

	for (size_t i = 0; i < bufferSize; i += 16)
	{
		printf("%08llX  ", static_cast<unsigned long long>(i));
		for (size_t j = 0; j < 16; ++j)
		{
			if (i + j < bufferSize)
			{
				printf("%02X ", data[i + j]);
			}
			else
			{
				printf("   ");
			}
			if (j == 7) printf(" ");
		}
		printf(" |");
		for (size_t j = 0; j < 16; ++j)
		{
			if (i + j < bufferSize)
			{
				unsigned char bChar = data[i + j];
				printf("%c", (bChar >= 0x20 && bChar <= 0x7E) ? bChar : '.');
			}
			else
			{
				printf(".");
			}
		}
		printf("|\n");
	}
}
static void DumpHexMemory(IN ObfuscatedMatrix& m)
{
	size_t chunks = m.GetChunkSize();
	size_t stringSize = m.GetStringSize();
	unsigned char** payload = m.GetPayload();
	if (!payload || chunks == 0 || stringSize == 0) return;
		for (size_t i = { 0 }; i < chunks; ++i)
		{	if (!payload[i]) continue;
			
			DumpHexMemory(payload[i], stringSize);
		}
}


static void DumpRawBytes(IN const unsigned char* data, IN size_t bufferSize)
{

	if (!data || bufferSize == 0) return;

	printf("unsigned char hiddenArray[%zu] ={ \n",bufferSize);
	for (size_t i = 0; i < bufferSize; ++i)
	{
	  if (i > 0 && i % 16 == 0) printf("\n");
      
	  i == bufferSize -1 ? printf("0x%02X", data[i]) : printf("0x%02X, ", data[i]);
			
	};	
	printf("\n};\n");
};
static void DumpRawStrings(IN ObfuscatedMatrix& m)
{
	size_t chunks			= m.GetChunkSize();
	size_t stringSize		= m.GetStringSize();
	unsigned char** payload = m.GetPayload();
	if (!payload || chunks == 0 || m.GetStringSize() == 0) return;

	printf("const char hiddenArray[%zu][%zu] = {\n",chunks,stringSize);
	for(size_t i = 0 ;  i < chunks ; ++ i)
	{
		if (i > 0&&i % 2 == 0) printf("\n");
		i == chunks - 1 ? printf("\"%s\"", payload[i]) : printf("\"%s\", ", payload[i]);
	}
	printf("\n};\n");
}