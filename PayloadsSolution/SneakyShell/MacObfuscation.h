#pragma once
#include "InputParser.h"
#include "Interfaces.h"
#include "Pkcs7Padder.h"
class MacObfuscation : public ITransformer
{
private:
	Pkcs7Padder _padder;
	InputParser _parser{};
	void GenerateMac(
		IN  unsigned char* bytes,
		OUT unsigned char* outMac
	);

	void RevertToShell(
		IN  unsigned char* inMac,
		OUT unsigned char* outBytes
	);

public:
	MacObfuscation() : _padder{Constant::MAC}
	{ }
	// Inherited via ITransformer
	bool Transform(IN unsigned char* pShellcode, IN size_t sShellcodeSize, OUT ObfuscatedMatrix& matrix) override;
	bool Reverse(IN ObfuscatedMatrix& matrix, IN_OUT unsigned char* shellCode, IN_OUT size_t* initSize) override;
	void PrintEncryptionInstructions() override;
	void PrintDecryptionCode() override;
};

