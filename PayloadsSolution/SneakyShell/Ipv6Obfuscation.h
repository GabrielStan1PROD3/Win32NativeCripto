#pragma once
#include "Interfaces.h"
#include "Pkcs7Padder.h"
#include "Constants.h"
#include "InputParser.h"
class Ipv6Obfuscation:public ITransformer
{
   
private:
	Pkcs7Padder _padder;
	InputParser _parser{};
	void GenerateIpv6(
		IN  unsigned char* bytes,
		OUT unsigned char* outIp
	);
	void RevertToShell(
		IN  unsigned char* inIp,
		OUT unsigned char* outBytes
	);
public:
	Ipv6Obfuscation() : _padder{Constant::IPV6}
	{ }
	

	// Inherited via ITransformer
	bool Transform(
		IN unsigned char* pShellcode,
		IN size_t sShellcodeSize,
		OUT ObfuscatedMatrix& matrix
	) override;

	bool Reverse(
		IN ObfuscatedMatrix& matrix, 
		IN_OUT unsigned char* shellCode,
		IN_OUT size_t* initSize
	) override;

	void PrintEncryptionInstructions() override;

	void PrintDecryptionCode() override;

};

