#pragma once
#include "Interfaces.h"
#include "Pkcs7Padder.h"
#include "Constants.h"
#include "ObfuscatedMatrix.h"
class IPv4Obfuscation  : public ITransformer
{
private:
	Pkcs7Padder _padder;
	void GenerateIpv4
	(
		IN  unsigned char *bytes, 
		OUT unsigned char *outIp
	);

	void RevertToShell(
		IN  unsigned char *inIp, 
		OUT unsigned char *outBytes
	);
	
public:
	IPv4Obfuscation() : _padder{ Constant::IPV4 } { }
	// Inherited via ITransformer
	void PrintEncryptionInstructions() override;
	void PrintDecryptionCode()		   override;
	void DeleteAndZero() override;

	
	bool Transform(
		IN unsigned char* pShellcode, 
		IN size_t sShellcodeSize, 
		OUT ObfuscatedMatrix& matrix) override;

	bool Reverse(
		IN ObfuscatedMatrix& matrix, 
		IN unsigned char** shellCode, 
		OUT size_t* initSize) override;

};

