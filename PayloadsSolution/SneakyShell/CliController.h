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
	bool EncryptionOrObfuscation()
	{
		unsigned char choiceBuffer[16]{};
		DWORD wrote	 = 0;
		int	choiceNumber = 0;
		_consoleManager.PrintIntro();
	  	wrote =_consoleManager.ReadFromConsole(choiceBuffer,sizeof(choiceBuffer));
		if (wrote < 1) return false;

		if(!_parser.TryParseUInt32(choiceBuffer,choiceNumber)) return false;
		if (choiceNumber < ENCRYPTION_TYPE || choiceNumber > OBFUSCATION_TYPE) return false;
		_userChoices[0] = choiceNumber;
		return true;
	}

	bool UserAlgorithmChoice()
	{
		DWORD wrote					   = { 0 };
		int	choiceNumber			   = { 0 };
		unsigned char choiceBuffer[16] = {   };
		_consoleManager.PrintChoosenAlgorithm(_userChoices[0], _tableManager);
		
		wrote = _consoleManager.ReadFromConsole(choiceBuffer, sizeof(choiceBuffer));
		if (wrote < 1)															  return false;
		if (!_parser.TryParseUInt32(choiceBuffer, choiceNumber))				  return false;
		if (choiceNumber < 1)													  return false;

		if( _userChoices[0] == ENCRYPTION_TYPE )
			if ( choiceNumber >_tableManager.GetEncryptionCount() )  return false;
		
		if( _userChoices[0] == OBFUSCATION_TYPE )
			if ( choiceNumber > _tableManager.GetObfuscationCount() ) return false;

		_userChoices[1] = choiceNumber;
		return true;
	}
	bool UserInputQuestion()
	{
		unsigned char userPayload[Constant::INPUT_CAPACITY]  = { };
		unsigned char userKey[Constant::MAX_KEY_SIZE]        = { };
		unsigned char userOperationChoice[16]				 = { };
		int	 operationChoice								 = { 0 };
		DWORD written							   			 = { 0 };
		DWORD keyWritten									 = { 0 };

		printf("[#] Enter your payload (in one line)\n");
		written = _consoleManager.ReadFromConsole(userPayload, sizeof(userPayload));
		
		if (written == 0) return false;
		_parser.ParseInput(userPayload, written);
		if(_userChoices[0] == ENCRYPTION_TYPE)
		{
			printf("[#] Enter encryption key:\n");
			
			keyWritten = _consoleManager.ReadFromConsole(userKey, sizeof(userKey));
			
			if (keyWritten < 1) return false;
			 IEncryptor* encryptor = _tableManager.GetEncryptionEntry(_userChoices[1]);
			 if (!encryptor) return false;
			 encryptor->Encrypt(
				 *_parser.GetBuffer(),
				 *_parser.GetSize(),
				 userKey, keyWritten, false,
				 _parser.GetBuffer(),
				 _parser.GetSize());

			 do
			 {
				 _consoleManager.PrintOperationsOptions();
				 _consoleManager.ReadFromConsole(userOperationChoice, sizeof(userOperationChoice));
				 if (!_parser.TryParseUInt32(userOperationChoice, operationChoice)) return false;
				 if (operationChoice < 0 || operationChoice > 4) return false;
				 switch (operationChoice)
				 {
				 case 1:
					 printf("\n");
					 DumpHexMemory(*_parser.GetBuffer(),*_parser.GetSize());
					 printf("\n");
					 break;
				 case 2:
					 printf("\n");
					 DumpRawBytes(*_parser.GetBuffer(), *_parser.GetSize());
					 printf("\n");
					 break;
				 case 3:
					 printf("\n");
					 encryptor->PrintEncryptionInstructions();
					 printf("\n");
					 break;
				 case 4:
					 printf("\n");
					 encryptor->PrintDecryptionCode();
					 printf("\n");
					 break;
				 }
			 } while (operationChoice != 0);
		}

		if(_userChoices[0] == OBFUSCATION_TYPE)
		{
			 ITransformer* transformer = _tableManager.GetTransformationEntry(_userChoices[1]);
			 if (!transformer) return false;
			 transformer->Transform(
				 *_parser.GetBuffer(), 
				 *_parser.GetSize(),
				 _obfuscatedMatrix);
			 do
			 {
				 _consoleManager.PrintOperationsOptions();
				 _consoleManager.ReadFromConsole(userOperationChoice, sizeof(userOperationChoice));
				 if (!_parser.TryParseUInt32(userOperationChoice,operationChoice))	return false;
				 if (operationChoice < 0 || operationChoice > 4)					return false;
				 switch (operationChoice)
				 {
				 case 1:
					 printf("\n");
					 DumpHexMemory(_obfuscatedMatrix);
					 printf("\n");
					 break;
				 case 2:
					 printf("\n");
					 DumpRawStrings(_obfuscatedMatrix);
					 printf("\n");
					 break;
				 case 3:
					 printf("\n");
					 transformer->PrintEncryptionInstructions();
					 printf("\n");
					 break;
				 case 4:
					 printf("\n");
					 transformer->PrintDecryptionCode();
					 printf("\n");
					 break;
				 }
			 } while (operationChoice != 0);
		}
		return true;
	}

private:
	
	ObfuscatedMatrix	 _obfuscatedMatrix = { };
	InputParser			 _parser		   = { };
	LookupTableManager   _tableManager     = { };
	ConsoleManager		 _consoleManager   = { };
	int					 _userChoices[3]   = { };
	
};

