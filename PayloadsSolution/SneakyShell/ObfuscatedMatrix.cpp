#include "ObfuscatedMatrix.h"

void ObfuscatedMatrix::_releaseMemory()
{
	if (_payload)
	{
		HANDLE hHeap = GetProcessHeap();

		if (hHeap) 
		{
			for (size_t i = 0; i < _chunks; ++i)
			{
				if (_payload[i])
					HeapFree(hHeap, 0, _payload[i]);
			}
			HeapFree(hHeap, 0, _payload);
			_payload = nullptr;
		}
	}
	
}

void ObfuscatedMatrix::_forceDefault()
{
		_payload = nullptr;
		_chunks  = 0;
		_size    = 0;
	
}

ObfuscatedMatrix::ObfuscatedMatrix(const ObfuscatedMatrix& other)
{
	if (other._chunks > 0 && other._size > 0 && other._payload) {
		_chunks = other._chunks;
		_size   = other._size;
		
		if (AllocateMemory()) 
		{
			for (size_t i = 0; i < _chunks; ++i)
			{
				for (size_t j = 0; j < _size; ++j)
				{
					_payload[i][j] = other._payload[i][j];
				}
			}
		}
		else
		{
			_forceDefault();
		}
	}
}

ObfuscatedMatrix::ObfuscatedMatrix(ObfuscatedMatrix&& other) noexcept
	:_payload{other._payload}, _chunks{other._chunks}, _size{other._size}
{
	other._forceDefault();
}

ObfuscatedMatrix& ObfuscatedMatrix::operator = (const ObfuscatedMatrix& other)
{
	if (this != &other)
	{   
		if (other._chunks > 0 && other._size > 0 && other._payload)
		{
			_chunks = other._chunks;
			_size   = other._size;
			if (AllocateMemory())
			{
				for (size_t i = 0; i < _chunks; ++i)
				{
					for (size_t j = 0; j < _size; ++j)
					{
						_payload[i][j] = other._payload[i][j];
					}
				}
			}
			else
			{   
				_forceDefault();
			}
		}
	}
	return *this;
}

ObfuscatedMatrix& ObfuscatedMatrix::operator = (ObfuscatedMatrix&& other) noexcept
{
	if (this != &other)
	{
		_releaseMemory();

		_payload = other._payload;
		_chunks  = other._chunks;
		_size	 = other._size;

		other._forceDefault();
	}
	return *this;
}

ObfuscatedMatrix::~ObfuscatedMatrix()
{
		_releaseMemory();
		_forceDefault();
}

bool ObfuscatedMatrix::AllocateMemory()
{
		_releaseMemory();
		
		HANDLE hHeap = GetProcessHeap();
		if (!hHeap) return false;

		_payload = reinterpret_cast<unsigned char**>(
			HeapAlloc(GetProcessHeap(),
			HEAP_ZERO_MEMORY, _chunks * sizeof(unsigned char*))
			);

		if (!_payload) return false;
		for (size_t i = 0; i < _chunks; ++i)
		{
			_payload[i] = reinterpret_cast<unsigned char*>(HeapAlloc(hHeap, 0, _chunks));
			if (!_payload[i])
			{
					for (size_t j = 0; j < i; ++j)
					{
						HeapFree(hHeap, 0, _payload[j]);
					}
					HeapFree(hHeap, 0, _payload);
					_payload = nullptr;
					return false;
			}
		}
		return true;
}
