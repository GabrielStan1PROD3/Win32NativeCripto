#pragma once
#include <windows.h>
#include "Constants.h"
using namespace Constant;
 class ConsoleManager
{
	  HANDLE	_hConsoleIn  = nullptr;
public:
inline void PrintIntro()
	{
		printf("[#] Enter your choice \n");
		printf("[#] 1. Encryption  Algorithms\n");
		printf("[#] 2. Obfuscation Algorithms\n");
	}
 inline void PrintOperationsOptions()
 {
	 printf("[#] Press < 1 > for Memory Dump\n");;
	 printf("[#] Press < 2 > for Raw Hex Dump\n");
	 printf("[#] Press < 3 > for Algorithm Info\n");
	 printf("[#] Press < 4 > for Reverse Operation Code\n");
	 printf("[#] Press < 0 > for Exit\n");
 }
	 void PrintChoosenAlgorithm(int userChoice,const LookupTableManager &manager)
	{

		if (userChoice == ENCRYPTION_TYPE)
			for (size_t i = 0; i < manager.GetEncryptionCount(); ++i)
				printf("[#] Press < %zu > for %s\n", i + 1, manager.GetEncryptionName(i));


		if (userChoice == OBFUSCATION_TYPE)
			for (size_t i = 0; i < manager.GetObfuscationCount(); ++i)
				printf("[#] Press < %zu > for %s\n", i + 1, manager.GetObfuscationName(i));

	}

  
	size_t ReadFromConsole(unsigned char* outBuffer, DWORD outBufferSize)
	{
		DWORD readChars = 0;
		if (!outBuffer || outBufferSize < 2) return 0;
		if (!_hConsoleIn || _hConsoleIn == INVALID_HANDLE_VALUE)
		{
			_hConsoleIn = GetStdHandle(STD_INPUT_HANDLE);
		}

		if (!_hConsoleIn || _hConsoleIn == INVALID_HANDLE_VALUE) return 0;

		if (!ReadConsoleA(_hConsoleIn, outBuffer, (outBufferSize - 1), &readChars, nullptr))
		{
			outBuffer[0] = '\0';
			readChars	 =    0;
			return 0;
		}
		outBuffer[readChars] = '\0';
		FlushConsoleInputBuffer(_hConsoleIn);
		return readChars;
	}
};