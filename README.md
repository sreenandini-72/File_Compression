# File Compression Tool using Huffman Encoding

A lossless file compression tool built in C++ that compresses text files using the Huffman Encoding algorithm. Achieving an 100% accurate reconstruction of the original file.

## How It Works

```text
Input File (test.txt)
        ↓
Frequency Analysis → Hash Map
        ↓
Min-Heap → Huffman Tree
        ↓
Code Generation → Hash Map
        ↓
compressed.txt 
        ↓
Huffman Tree Traversal
        ↓
decompressed.txt (100% accurate)

```
The core idea: characters that appear more frequently are assigned shorter binary codes, and characters that appear less frequently are assigned longer binary codes — minimizing the total number of bits needed to represent the file.

## Features

Frequency analysis of input file characters

Min-Heap based Huffman Tree construction

Variable-length binary code generation using Hash Map (O(1) lookup)

Lossless encoding and decoding pipeline

Compression statistics display (original size, compressed size, ratio)

100% accurate file reconstruction verified automatically

## Project Structure

```text
├── main.cpp        ← Entry point: runs the full encode-decode pipeline
├── huffman.h       ← Core logic: tree node, Min-Heap, encode, decode
├── test.txt        ← Input file to compress
├── compressed.txt  ← Output: encoded binary string
└── decompressed.txt← Output: reconstructed original file
```

## Getting Started

Prerequisites:

g++ compiler (C++11 or later)

Build and Run:

bash:
g++ -o huffman main.cpp

./huffman

## Sample Output

```text
Character Frequencies:
a: 5
b: 5
c: 4
d: 2
e: 2
Root frequency: 18

Huffman Codes:
a: 11
b: 10
c: 00
d: 011
e: 010

Compression Statistics:
Original size:    144 bits
Compressed size:  40 bits
Compression ratio: 72.22%

Encoded file saved to compressed.txt

Decoding Results:
Original text:     aaaaabbbbbccccddee
Decompressed text: aaaaabbbbbccccddee
Accuracy: 100%

Decompressed file saved to decompressed.txt
```
