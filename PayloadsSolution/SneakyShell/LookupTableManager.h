#pragma once
#include "LookupTables.h"
class LookupTableManager
{
private:
	LookupTables _tables = {};
public:

	 IEncryptor* GetEncryptionEntry(size_t choice);
	 ITransformer* GetTransformationEntry(size_t choice);
	
	const size_t GetObfuscationCount() const;
	const size_t GetEncryptionCount()  const;

	const char* GetObfuscationName(size_t index) const;
	const char* GetEncryptionName(size_t choice) const;
};


