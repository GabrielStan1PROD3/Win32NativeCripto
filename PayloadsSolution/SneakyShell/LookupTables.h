#pragma once
#include <windows.h>
#include "XorEncryption.h"
#include "XorRollingKeyEncryption.h"
#include "XorPositionDependendEncryption.h"
#include "Rc4Encryptor.h"
#include "IpV4Obfuscation.h"
#include "Ipv6Obfuscation.h"
#include "MacObfuscation.h"
//# grows or shrinks just adjust here 
#include "Constants.h"
using namespace Constant;
class LookupTables
{

public:

	TransformerEntry _obfuscationEntryes[OBF_ARR_SIZE]   = { };
	EncryptorEntry   _encryptorEntryes[ENC_ARR_SIZE]	 = { };
	LookupTables()
	{
		_encryptionInstances();
		_obfuscationInstances();
	}
	~LookupTables()
	{
		_freeTables();
	}
	//# deleted move & copy constructions 
	LookupTables(const LookupTables&  other) = delete;
	LookupTables(	   LookupTables&& other) = delete;

	LookupTables& operator = (const LookupTables&  other) = delete;
	LookupTables& operator =	   (LookupTables&& other) = delete;

private:
	void _encryptionInstances()
	{
		_encryptorEntryes[0].instance = new XorEncryption();
		_encryptorEntryes[0].name	  = "Xor Encryption";

		_encryptorEntryes[1].instance = new XorPositionDependendEncryption();
		_encryptorEntryes[1].name	  = "Xor Position Dependent Encryption";

		_encryptorEntryes[2].instance = new XorRollingKeyEncryption();
		_encryptorEntryes[2].name	  = "Xor Rolling Key Encryption";

		_encryptorEntryes[3].instance = new Rc4Encryptor();
		_encryptorEntryes[3].name	  = "Rc4 Encryption";
	}

	void _obfuscationInstances()
	{
		_obfuscationEntryes[0].instance = new IPv4Obfuscation();
		_obfuscationEntryes[0].name	    = "IPv4 Obfuscation";
		_obfuscationEntryes[1].instance = new Ipv6Obfuscation();
		_obfuscationEntryes[1].name		= "IPv6 Obfuscation";
		_obfuscationEntryes[2].instance = new MacObfuscation();
		_obfuscationEntryes[2].name		= "MAC Obfuscation";
	}
	void _freeTables()
	{

		constexpr size_t mainValue = OBF_ARR_SIZE >= ENC_ARR_SIZE ? OBF_ARR_SIZE : ENC_ARR_SIZE;

		for (size_t i = 0; i < mainValue; ++i)
		{
			if (_encryptorEntryes[i % ENC_ARR_SIZE].instance)
			{
				delete _encryptorEntryes[i % ENC_ARR_SIZE].instance;
				_encryptorEntryes[i % ENC_ARR_SIZE].instance = nullptr;
			}
			if (_obfuscationEntryes[i % OBF_ARR_SIZE].instance)
			{
				delete _obfuscationEntryes[i % OBF_ARR_SIZE].instance;
				_obfuscationEntryes[i % OBF_ARR_SIZE].instance = nullptr;
				
			}
		}
	}

};
