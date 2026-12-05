#pragma once
#include "ObfuscatedMatrix.h"
#include "LookupTableManager.h"
#include "InputParser.h"
#include "Console.h"
#include "Constants.h"
#include "Dumper.h"
class CliController
{
public:
	bool EncryptionOrObfuscation();

	bool UserAlgorithmChoice();
	bool UserInputQuestion();

private:
	
	ObfuscatedMatrix	 _obfuscatedMatrix = { };
	InputParser			 _parser		   = { };
	LookupTableManager   _tableManager     = { };
	ConsoleManager		 _consoleManager   = { };
	int					 _userChoices[3]   = { };
	
};

