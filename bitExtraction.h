#ifndef BITEXTRACTION_H
#define BITEXTRACTION_H

const uint8_t BYTE_MASK = 255;
const uint64_t FILETYPE_MASK = ((((((
                 0ULL
         << 8) | BYTE_MASK)
         << 8) | BYTE_MASK)
         << 8) | BYTE_MASK)
         << 32;

const uint64_t FILETYPE_PNG = (((((
          0ULL | 'P')
         << 8) | 'N')
         << 8) | 'G')
         << 32;

class BitStream
{
private:
	// array of data in bytes
	uint8_t* byteArray;
	// number of bytes
	int size;
	// location in the file data in bytes
	int currentByte = 0;
	// location in the current byte
	int offset = 0;

public:

	// create a new bitstream on an array of bytes
	BitStream(uint8_t* byteArray, int size)
	{
		this->byteArray = byteArray;
		this->size = size;
	}

	// outputs the number of bytes read over the number of original bytes
	void printCompletion()
	{
		cout << "bytes consumed: " << currentByte << "/" << size << "\n";
	}

	// checks if the given number of bits can be extracted from the stream
	bool checkBits(int nbits)
	{
		return offset + nbits < (size - currentByte) * 8;
	}

	// read (n) bits into the stream without progressing the stream
	int peekBits(int nbits)
	{
		// cap (n) to the number of bits in an integer 
		if (nbits > (int)sizeof(int) * 8)
			nbits = (int)sizeof(int) * 8;

		// extract the current byte
		int result = byteArray[currentByte] & 255;

		// determine the number of bytes needed to obtain all bits
		int extraBytes = (nbits + offset - 1) / 8 + 1;

		// loop through each byte and copy it to the result to the left of the previous byte
		for (int i = 1; i < extraBytes; i++)
		{
			result |= (byteArray[currentByte + i] & 255) << (8 * i);
		}

		// (result >> offset): remove previously read bits
		// ((1 << nbits) - 1): create a mask to output only the (n) bits
		return (result >> offset) & ((1 << nbits) - 1);
	}

	int readBits(int nbits)
	{
		// cap (n) to the number of bits in an integer 
		if (nbits > (int)sizeof(int) * 8)
			nbits = (int)sizeof(int) * 8;

		// read (n) bits into the stream
		int result = peekBits(nbits);

		// progress the stream
		offset += nbits;
		currentByte += offset / 8;
		offset %= 8;

		return result;
	}

};


template <typename T>
void printBits(T data)
{
  T backwards;

  for (int i = 0; i < 8 * (int)sizeof(T); i++)
  {
    backwards = backwards << 1;
    backwards |= ((data >> i) & 1);
  }
  
  for (int i = 0; i < 8 * (int)sizeof(T); i++)
  {
    std::cout << ((backwards >> i) & 1);
    if (i % 8 == 7) std::cout << " ";
  }

  std::cout << '\n';
}
template void printBits<uint32_t>(uint32_t);
template void printBits<uint64_t>(uint64_t);


template <typename T>
void readBigEndian(std::ifstream& file, T& data)
{
  char input[(int)sizeof(T)];
  file.read(input, sizeof(T));

  data = 0;
  for (int i = 0; i < (int)sizeof(T); i++)
  {
    data = data << 8;
	data |= ((T)input[i] & 255);
  }
}
template void readBigEndian<uint32_t>(std::ifstream&, uint32_t&);
template void readBigEndian<uint64_t>(std::ifstream&, uint64_t&);

#endif
