#include "LookupTableManager.h"

 IEncryptor* LookupTableManager::GetEncryptionEntry(size_t choice)
{
	int index = 0;
	if (choice < 1 || choice > ENC_ARR_SIZE) return nullptr;

	index = choice - 1;
	return _tables._encryptorEntryes[index].instance;
}

 ITransformer* LookupTableManager::GetTransformationEntry(size_t choice)
{
	int index = 0;
	if (choice < 1 || choice > OBF_ARR_SIZE) return nullptr;
	index = choice - 1;
	return _tables._obfuscationEntryes[index].instance;
}

const size_t LookupTableManager::GetObfuscationCount() const 
{
	return OBF_ARR_SIZE;
}

const size_t LookupTableManager::GetEncryptionCount() const 
{
	return ENC_ARR_SIZE;
}

const char* LookupTableManager::GetObfuscationName(size_t choice) const
{
	if (choice <= 0 || choice >= OBF_ARR_SIZE) return nullptr;
	return _tables._obfuscationEntryes[choice].name;
}
const char* LookupTableManager::GetEncryptionName(size_t choice) const
{
	if (choice <= 0 || choice >= ENC_ARR_SIZE) return nullptr;
	return _tables._encryptorEntryes[choice].name;
}




