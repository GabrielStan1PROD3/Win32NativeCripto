#pragma once
#include "ObfuscatedMatrix.h"
#include "LookupTables.h"
#include "InputParser.h"
class CliController
{
public:

private:
	ObfuscatedMatrix	 _obfuscatedMatrix = {};
	HANDLE				 _hConsoleOut = { nullptr };
	HANDLE				 _hConsoleIn = { nullptr };
	LookupTables		 _tables = {};
	InputParser			 _parsedBuffer = {};
	int					 _userChoices[3] = {};
};

