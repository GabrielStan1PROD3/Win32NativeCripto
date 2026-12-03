#include "AesOperations.h"
/* Docs from Nist.FIPS 197*/


/* Pack the bytes in an integer 4 byte */
uint32_t AesOperations::PackBytes(uint8_t (& bytesToPack)[4])
{
	uint32_t out =
		(bytesToPack[0] << 24)|
		(bytesToPack[1] << 16)|
		(bytesToPack[2] <<  8)|
		 bytesToPack[3];
	
	return out;
	}
/* unpack the bytes and put them separate in an array  */

void AesOperations::UnpackBytes(uint32_t chunk, uint8_t (&array)[4])
{
	array[0] = (chunk >> 24) & 0xFF; 
	array[1] = (chunk >> 16) & 0xFF;
	array[2] = (chunk >>  8) & 0xFF;
	array[3] =  chunk & 0xFF;
	}

/*0x1B Fips standard constant  if LSB 0 then shift if not we shift and xor with 0x1B */
uint8_t AesOperations::XTimes(uint8_t b)
{
	uint8_t value = b >> 7 == 0x00 ?
		b << 1 : static_cast<uint8_t>((b << 1) ^ 0x1B);
	return value; 
}

/*Does multiplication on bits GF(2^8) [the result remains in 8 bits (without CF)] */
uint8_t AesOperations::GFmul(uint8_t a, uint8_t b)
{
	uint8_t result = 0x00;
	for (size_t i = 0 ; i < 8 ; ++i )
	{
		if ((b & 1) != 0 )
		{
			result ^= a;
		}

		a = XTimes(a);
		b >>= 1;
	}
		return result;
}
/*Computes multiplicative inverse of a byte in GF(2^8)*/
uint8_t AesOperations::GfInv(uint8_t byte) 
{
	if (byte != 0)
	for (int i = 1 ; i < 256; ++ i)
	if (GFmul(byte, static_cast<uint8_t>(i))==1)
		return static_cast<uint8_t>(i);
		
	
	return 0;
}
/* # rotate MSB goes to LSB of in CPU instructions ROL */
uint8_t AesOperations::Rotl8(uint8_t x, uint8_t k)
{
	k &= 7;
	if (k == 0) return x; 
	return static_cast<uint8_t>((x << k) | (x >> (8 - k)));
}					  	
/*Computes the AES S-Box value: multiplicative inverse in GF(2^8) followed by the affine transformation over GF(2)*/
uint8_t AesOperations::AffineTransform(uint8_t b)
{

	uint8_t s = GfInv(b);
	return  s ^ Rotl8(s, 1) ^ Rotl8(s, 2) ^ Rotl8(s, 3) ^ Rotl8(s, 4) ^ 0x63;
	
}

/* initiates the Sbox and inv_Sbox tables */
void AesOperations::InitSboxes(uint8_t(&sbox)[256], uint8_t(&inv_sbox)[256])
{
	for (int i = 0; i < 256; ++i)
	{
		uint8_t input = static_cast<uint8_t>(i);
		uint8_t output = AffineTransform(input);

		sbox[input] = output;
		inv_sbox[output] = input;
	}
	}

/* Puts the elements from array in the matrix and arange them in column order*/
void AesOperations::PlaceInMatrix(uint8_t(&inputArray)[16], uint8_t(&state)[4][4])
{
	for (size_t i = 0 ; i < 4 ; ++i)
	{
		for(size_t j = 0 ; j < 4 ; ++j)
		{
			state[i][j] = inputArray[i + 4 * j];
		}
	}
}

/*Arange the elements back how they were in the array */
void AesOperations::PlaceInArray(uint8_t(&state)[4][4], uint8_t(&outArray)[16])
{

	for (size_t i = 0; i < 4; ++i)
	{
		for (size_t j = 0; j < 4; ++j)
		{
			outArray[i + 4 * j] = state[i][j];
		}
	}
	}

/*Applies the non linear Aes Substitution*/
void AesOperations::SubBytes(uint8_t(&state)[4][4], uint8_t(&sbox)[256])
{
	for (int i = 0; i < 4; ++i)
	{
		for (int j = 0; j < 4; ++j)
		{
			state[i][j] = sbox[state[i][j]];
		}
	}
}
/*Restores non linear Aes Subtitution*/
void AesOperations::InvSubBytes(uint8_t(&state)[4][4], uint8_t(&inv_sbox)[256])
{
	for (int i = 0; i < 4; ++i)
	{
		for (int j = 0; j < 4; ++j)
		{
			state[i][j] = inv_sbox[state[i][j]];
		}
	}
}

/*Shifts the rows in the state - matrix */
void AesOperations::ShiftRows(uint8_t(&state)[4][4])
{
	uint8_t temp =state[1][0];
	state[1][0] = state[1][1]; state[1][1] = state[1][2];
	state[1][2] = state[1][3]; state[1][3] = temp;

	temp = state[2][0];
	state[2][0] = state[2][2]; state[2][2] = temp;
	temp = state[2][1];
	state[2][1] = state[2][3]; state[2][3] = temp;
	temp = state[3][3];
	state[3][3] = state[3][2]; state[3][2] = state[3][1];
	state[3][1] = state[3][0]; state[3][0] = temp;

}

/*Reverse the shifting from state-matrix */
void AesOperations::InvShiftRows(uint8_t(&state)[4][4])
{
	uint8_t temp = state[3][0];
	state[3][0] = state[3][1]; state[3][1] = state[3][2];
	state[3][2] = state[3][3]; state[3][3] = temp;

	temp = state[2][0];
	state[2][0] = state[2][2]; state[2][2] = temp;
	temp = state[2][1];
	state[2][1] = state[2][3]; state[2][3] = temp;
	temp = state[1][3];
	state[1][3] = state[1][2]; state[1][2] = state[1][1];
	state[1][1] = state[1][0]; state[1][0] = temp;
}

/* mix of the state - matrix columns*/
void AesOperations::MixColumns(uint8_t(&state)[4][4])
{
	for (int col = 0; col < 4; ++col)
	{
		uint8_t a = state[0][col];
		uint8_t b = state[1][col];
		uint8_t c = state[2][col];
		uint8_t d = state[3][col];

		state[0][col] = static_cast<uint8_t>(GFmul(0x02, a) ^ GFmul(0x03, b) ^ c ^ d);
		state[1][col] = static_cast<uint8_t>(a ^ GFmul(0x02, b) ^ GFmul(0x03, c) ^ d);
		state[2][col] = static_cast<uint8_t>(a ^ b ^ GFmul(0x02, c) ^ GFmul(0x03, d));
		state[3][col] = static_cast<uint8_t>(GFmul(0x03, a) ^ b ^ c ^ GFmul(0x02, d));

		}
}

/*restores  the state - matrix columns */
void AesOperations::InvMixColumns(uint8_t(&state)[4][4])
{
	for (int col = 0; col < 4; ++col)
	{
		uint8_t a = state[0][col];
		uint8_t b = state[1][col];
		uint8_t c = state[2][col];
		uint8_t d = state[3][col];

		state[0][col] = static_cast<uint8_t>(GFmul(0x0E, a) ^ GFmul(0x0B, b) ^ GFmul(0x0D, c) ^ GFmul(0x09, d));
		state[1][col] = static_cast<uint8_t>(GFmul(0x09, a) ^ GFmul(0x0E, b) ^ GFmul(0x0B, c) ^ GFmul(0x0D, d));
		state[2][col] = static_cast<uint8_t>(GFmul(0x0D, a) ^ GFmul(0x09, b) ^ GFmul(0x0E, c) ^ GFmul(0x0B, d));
		state[3][col] = static_cast<uint8_t>(GFmul(0x0B, a) ^ GFmul(0x0D, b) ^ GFmul(0x09, c) ^ GFmul(0x0E, d));

	}
}
