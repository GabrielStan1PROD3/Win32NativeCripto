	#pragma once
	#define ENCRYPTION_TYPE 1
	#define OBFUSCATION_TYPE 2
	

namespace Constant 
	{
		constexpr size_t OBF_ARR_SIZE				 =	  3;
		constexpr size_t ENC_ARR_SIZE				 =	  4;
		
		constexpr size_t IPV4	     				 =    4;
		constexpr size_t MAC						 =	  6;
		constexpr size_t IPV6						 =   16;
		constexpr size_t IPV4_ARRAY_CAPACITY		 =   16;
		constexpr size_t IPV6_ARRAY_CAPACITY		 =	 40;
		constexpr size_t MAC_ARRAY_CAPACITY			 =	 18;

		constexpr size_t AES_IV_SIZE				 =   16;
		constexpr size_t AES_BLOCK_SIZE				 =	 16;
		constexpr size_t AES_KEY_SIZE				 =   32;
		
		constexpr size_t LOOKUP_NAME_SIZE			 =	 64;
		constexpr size_t MAX_KEY_SIZE				 =	 64;
		constexpr size_t RC4_KEY_SIZE			   	 =	256;
		constexpr size_t INPUT_CAPACITY				 = 8192;
	}