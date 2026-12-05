#pragma once
class InputParser
{
	unsigned char* parsedBuffer = { nullptr };
	size_t size					= { 0 };
	size_t capacity			    = { 0 };
	

public:
	InputParser() = default;
	void ParseInput(const unsigned char* buffer, size_t bufferSize);
	
	InputParser(const InputParser& inputParser);
	InputParser(InputParser&& inputParser) noexcept;
	InputParser& operator =(const InputParser& inputParser);
	InputParser& operator =(InputParser&& inputParser) noexcept;
	
	int HexToNibble(char c);
	unsigned char** GetBuffer();
	size_t*  GetSize();
	static bool TryParseUInt32(unsigned char* str, int& out);
	
	~InputParser();

private:
	void closeBuffer(unsigned char* parsedBuffer, size_t size);
	void forceDefault();
};



