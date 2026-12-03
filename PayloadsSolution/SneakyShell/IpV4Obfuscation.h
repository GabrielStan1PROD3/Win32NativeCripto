#pragma once
#include "Interfaces.h"
#include "Pkcs7Padder.h"
#include "Constants.h"
class IpV4Obfuscation  : public ITransformer
{
private:
	Pkcs7Padder padder;
	void GenerateIpv4(IN unsigned char(&pBytes)[Constant::IPV4], OUT  unsigned char(&outIp)[Constant::IPV4_ARRAY_CAPACITY]);
	void RevertToShell(IN unsigned char(&inIp)[Constant::IPV4_ARRAY_CAPACITY], OUT unsigned char(&pOutBytes)[Constant::IPV4]);
	
public:
	IpV4Obfuscation() : padder{ Constant::IPV4 } {}
	// Inherited via ITransformer

	void DeleteAndZero() override;

	// Inherited via ITransformer
	bool Transform(
		IN unsigned char* pShellcode, 
		IN size_t sShellcodeSize, 
		IN bool allocateBySystem, 
		IN_OUT unsigned char** pPaddedObfuscated, 
		IN_OUT size_t finalSize) override;
	bool Reverse(
		IN unsigned char* pIpArray,
		IN size_t sIpArraySize,
		IN bool allocateBySystem,
		IN_OUT unsigned char** shellCode, 
		IN_OUT size_t initSize) override;
};

