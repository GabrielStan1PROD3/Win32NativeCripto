#pragma once
#include <stdint.h>
static class AesOperations
{
	//# per byte operations
	uint32_t PackBytes	(uint8_t  (&bytesToPack)[4]);
	void UnpackBytes(uint32_t chunk, uint8_t(& array)[4]);
	uint8_t XTimes(uint8_t b);
	uint8_t GFmul  (uint8_t a, uint8_t b);
	uint8_t GfInv (uint8_t byte);
	uint8_t Rotl8 (uint8_t x, uint8_t k);
	uint8_t AffineTransform(uint8_t b);
	//#  sbox
	void InitSboxes(uint8_t(&sbox)[256], uint8_t(&inv_sbox)[256]);

	//#  state operations 
	void PlaceInMatrix(uint8_t(&inputArray)[16], uint8_t(&state)[4][4]);
	void PlaceInArray (uint8_t(&state)[4][4],	 uint8_t(&outArray)[16]);
	void SubBytes     (uint8_t(&state)[4][4],	 uint8_t(&sbox)    [256]);
	void InvSubBytes  (uint8_t(&state)[4][4],	 uint8_t(&inv_sbox)[256]);
	void ShiftRows    (uint8_t(&state)[4][4]);
	void InvShiftRows (uint8_t(&state)[4][4]);
	void MixColumns   (uint8_t(&state)[4][4]);
	void InvMixColumns(uint8_t(&state)[4][4]);
};
