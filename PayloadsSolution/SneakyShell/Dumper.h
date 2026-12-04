#pragma once
#include <Windows.h>
#include <stdio.h>

static void DumpHexMemory(IN const unsigned char* data,IN size_t bufferSize)
{
	if (!data || bufferSize == 0) return;


	for (size_t i = 0 ; i< bufferSize ; i+=16)
	{
		printf("%08llX  ", static_cast<unsigned long long>(i));
		for(size_t j = 0 ; j < 16; ++j)
		{
			if (i + j  < bufferSize)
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
		for (size_t j = 0; j < 16 && j + i < bufferSize; ++j)
		{
			unsigned char bChar = data[i + j];

			printf("%c", (bChar >= 0x20 && bChar <= 0x7E) ? bChar : '.');
		}
		printf("|\n");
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