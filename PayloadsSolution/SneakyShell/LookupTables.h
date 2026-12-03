#pragma once
#include <windows.h>
#include "XorEncryption.h"
#include "XorRollingKeyEncryption.h"
#include "XorPositionDependendEncryption.h"
#include "Rc4Encryptor.h"
#include "IpV4Obfuscation.h"
class LookupTables
{
	TransformerEntry _obfuscationEntryes[1]{};
	EncryptorEntry   _encryptorEntryes[4]{};
	void _encryptionInstances()
	{
		_encryptorEntryes[0].instance = new XorEncryption();
		_encryptorEntryes[0].name = "Xor Encryption";

		_encryptorEntryes[1].instance = new XorPositionDependendEncryption();
		_encryptorEntryes[1].name = "Xor Position Dependent Encryption";

		_encryptorEntryes[2].instance = new XorRollingKeyEncryption();
		_encryptorEntryes[2].name = "Xor Rolling Key Encryption";

		_encryptorEntryes[3].instance = new Rc4Encryptor();
		_encryptorEntryes[3].name = "Rc4 Encryption";
	}
	void _obfuscationInstances()
	{
		_obfuscationEntryes[0].instance = new IpV4Obfuscation();
		_obfuscationEntryes[0].name = "Ip v4 Obfuscation";
	}
	void _freeTables()
	{
		constexpr int obArrLen = sizeof(_obfuscationEntryes) / sizeof(_obfuscationEntryes[0]);
		constexpr int encArrLen = sizeof(_encryptorEntryes) / sizeof(_encryptorEntryes[0]);

		constexpr int mainValue = obArrLen >= encArrLen ? obArrLen : encArrLen;

		for (size_t i = 0; i < mainValue; ++i)
		{
			if (_encryptorEntryes[i % encArrLen].instance)
			{
				delete _encryptorEntryes[i % encArrLen].instance;
				_encryptorEntryes[i % encArrLen].instance = nullptr;
			}
			if (_obfuscationEntryes[i % obArrLen].instance)
			{
				if (_obfuscationEntryes[i % obArrLen].instance)
				{
					delete _obfuscationEntryes[i % obArrLen].instance;
					_obfuscationEntryes[i % obArrLen].instance = nullptr;
				}
			}
		}
	}
public:
	LookupTables()
	{
		_encryptionInstances();
		_obfuscationInstances();
	}

	~LookupTables()
	{
		_freeTables();
	}
};