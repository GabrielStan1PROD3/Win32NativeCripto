#include "InputParser.h"
#include <windows.h>
#include "Constants.h"
int InputParser::HexToNibble(char c)
	{
		if (c >= '0' && c <= '9') return c - '0';
		if (c >= 'a' && c <= 'f') return c - 'a' + 10;
		if (c >= 'A' && c <= 'F') return c - 'A' + 10;
		return -1;
	}

void InputParser::closeBuffer(unsigned char* parsedBuffer, size_t size)
{
	if (parsedBuffer && capacity > 0) 
	{
		RtlSecureZeroMemory(parsedBuffer, capacity);
		::VirtualFree(parsedBuffer, 0 , MEM_RELEASE);
		
		forceDefault();
	}
}

void InputParser::forceDefault()
{
	parsedBuffer = nullptr;
	size		 =		 0;
	capacity	 =		 0;
}




void InputParser::ParseInput(const  unsigned char* buffer, size_t bufferSize)
{
	closeBuffer(parsedBuffer, bufferSize);
	
	parsedBuffer = static_cast<unsigned char*>(
	::VirtualAlloc(nullptr, Constant::INPUT_CAPACITY,
		MEM_RESERVE | MEM_COMMIT,PAGE_READWRITE)
		);


	if(!parsedBuffer)	   return;

	capacity			  = Constant::INPUT_CAPACITY;
	int highPart		  = { 0 };
	int lowPart			  = { 0 };
	size_t outputSize	  = { 0 };
	
	for(size_t i = 0 ; i < bufferSize ; ++ i)
	{

	  highPart = HexToNibble(buffer[i]);
	  
	  if (i + 1 < bufferSize) { lowPart = HexToNibble(buffer[i + 1]); }
	  else { lowPart = -1; };

		if ( highPart != -1 && lowPart != -1)
		{
			
			if (outputSize >= capacity) break;
			parsedBuffer[outputSize] = static_cast<unsigned char>( (highPart << 4) | lowPart );
			++outputSize;
			++i; 
		}
	}
	size = outputSize;
}

InputParser::InputParser(const InputParser& other)
{
	if (other.parsedBuffer && other.capacity > 0 && other.size > 0)
	{
		unsigned char* temp = static_cast<unsigned char*>(
			::VirtualAlloc(nullptr, Constant::INPUT_CAPACITY, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE)
			);

		if (temp)
		{
			for (size_t i = 0; i < other.size; ++i)
				temp[i] = other.parsedBuffer[i];

			parsedBuffer = temp;
			size = other.size;
			capacity = Constant::INPUT_CAPACITY;
		}


	}
}

InputParser::InputParser(InputParser&& other) noexcept :
	parsedBuffer	 { other.parsedBuffer },
	size			 { other.size },
	capacity		 { other.capacity }
{
	other.forceDefault();
}

InputParser& InputParser::operator = (const InputParser& other)
{
	if (other.parsedBuffer && other.capacity > 0 && other.size > 0) {
		if (this != &other)
		{
			unsigned char* temp = static_cast<unsigned char*>(
				::VirtualAlloc(nullptr, Constant::INPUT_CAPACITY, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE)
				);

			if (temp)
			{
				for (size_t i = 0; i < other.size; ++i)
				{
					temp[i] = other.parsedBuffer[i];
				}
				closeBuffer(parsedBuffer, capacity);
				parsedBuffer = temp;
				size = other.size;
				capacity = Constant::INPUT_CAPACITY;
			}
		}
	}
	else 
	{
		closeBuffer(parsedBuffer, capacity);
	}
	return *this;
}

InputParser& InputParser::operator=(InputParser&& other) noexcept
{

	if (this != &other)
	{
		closeBuffer(parsedBuffer,size);
		parsedBuffer = other.parsedBuffer;
		size = other.size;
		capacity = other.capacity;
		other.forceDefault();
	}
	return *this;
}

unsigned char** InputParser::GetBuffer()
{
	return &parsedBuffer;
}

size_t* InputParser::GetSize()
{
	return &size;
}

bool InputParser::TryParseUInt32(unsigned char* str, int& out)
{

		if (!str || *str < '0' || *str > '9') return false;

		int val = 0;
		while (*str >= '0' && *str <= '9') {
			if (val >= INT_MAX) break;
			val = val * 10 + (int)(*str - '0');
			++str;
		}
		out = val;
		return true;
	
}

InputParser::~InputParser()
{
	closeBuffer(parsedBuffer,size);
}
