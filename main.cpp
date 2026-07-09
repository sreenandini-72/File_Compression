#include <iostream>
#include <fstream>
#include <unordered_map>
#include <string>
#include "huffman.h"
using namespace std;

unordered_map<char, int> getFrequencies(const string& filename) {
    unordered_map<char, int> freqMap;
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Error: Could not open file!" << endl;
        return freqMap;
    }

    char ch;
    while (file.get(ch)) {
        freqMap[ch]++;
    }
    file.close();
    return freqMap;
}

int main() {
    string filename = "test.txt";
    unordered_map<char, int> freqMap = getFrequencies(filename);

    cout << "Character Frequencies:" << endl;
    for (auto& pair : freqMap) {
        if (pair.first == '\n')
            cout << "newline: " << pair.second << endl;
        else
            cout << pair.first << ": " << pair.second << endl;
    }

    // Building Huffman Tree
    Node* root = buildHuffmanTree(freqMap);
    cout << "Root frequency: " << root->freq << endl;

    // Generate Codes
    unordered_map<char, string> codeMap;
    generateCodes(root, "", codeMap);

    cout << "\nHuffman Codes:" << endl;
    for (auto& pair : codeMap) {
        if (pair.first == '\n')
            cout << "newline: " << pair.second << endl;
        else
            cout << pair.first << ": " << pair.second << endl;
    }

    // Encode the file
    string encodedStr = encodeFile(filename, codeMap);
    saveEncodedFile(encodedStr, "compressed.txt");

    // Calculate compression stats
    int originalBits  = 0;
    for (auto& pair : freqMap)
        originalBits += pair.second * 8;

    int compressedBits = encodedStr.length();
    double ratio = (1.0 - (double)compressedBits / originalBits) * 100;

    cout << "\nCompression Statistics:" << endl;
    cout << "Original size:    " << originalBits    << " bits" << endl;
    cout << "Compressed size:  " << compressedBits  << " bits" << endl;
    cout << "Compression ratio: " << ratio          << "%" << endl;
    cout << "\nEncoded file saved to compressed.txt" << endl;

    // Decode the file
    string decodedStr = decodeFile(encodedStr, root);
    saveDecodedFile(decodedStr, "decompressed.txt");

    // Verify accuracy
    ifstream original(filename);
    string originalContent((istreambuf_iterator<char>(original)),
                            istreambuf_iterator<char>());
    original.close();

    cout << "\nDecoding Results:" << endl;
    cout << "Original text:    " << originalContent << endl;
    cout << "Decompressed text: " << decodedStr     << endl;

    if (originalContent == decodedStr)
        cout << "Accuracy: 100%" << endl;
    else
        cout << "Mismatch detected" << endl;

    cout << "\nDecompressed file saved to decompressed.txt" << endl;
    return 0;
}