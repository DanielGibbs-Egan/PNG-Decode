# PNG Decoder
A program for decoding .PNG files, without the use of zlib.

## Completed:
- extracts .PNG chunk data into a basic image object.
- extracts compressed data from the IDAT chunk to decompress with the DEFLATE alogrithm 
- Builds algorithmic Huffman trees to decompress bit symbols into a custom bit stream
- Uses the LZ77 algorithm to decompress the bit stream

## Planned:
- Remove the filter from the decompressed data
- Output data using a .BMP file
