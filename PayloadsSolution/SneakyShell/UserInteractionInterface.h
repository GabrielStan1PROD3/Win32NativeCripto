#pragma once
#include <windows.h>
#include "LookupTables.h"




class UserInteractionInterface
{
private:
	UserData			 _userData		 =  { };
	LookupTables		 _tables		 =  { };
	HANDLE				 _consoleHandle	 = { 0 };
	
public:
	UserInteractionInterface& EncryptionOrObfuscation(bool (*predicate)(int userChoice))
	{
		int value = 0;
		printf("[#] 1. Encryption Options\n");
		printf("[#] 2. Obfuscation Options\n");
		scanf_s("%d", &value);
		if (predicate(value))
		{

		}
		

		return *this;
	}
};

