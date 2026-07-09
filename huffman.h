#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <iostream>
#include <unordered_map>
#include <queue>
#include <string>
using namespace std;

// Tree Node
struct Node {
    char ch;
    int freq;
    Node* left;
    Node* right;

    Node(char c, int f) : ch(c), freq(f), left(nullptr), right(nullptr) {}
};

// Comparator for Min-Heap
struct Compare {
    bool operator()(Node* a, Node* b) {
        return a->freq > b->freq;
    }
};

// Building Huffman Tree
Node* buildHuffmanTree(unordered_map<char, int>& freqMap) {
    priority_queue<Node*, vector<Node*>, Compare> minHeap;

    // Insert all characters into Min-Heap
    for (auto& pair : freqMap) {
        minHeap.push(new Node(pair.first, pair.second));
    }

    // Merge nodes until one root remains
    while (minHeap.size() > 1) {
        Node* left  = minHeap.top(); minHeap.pop();
        Node* right = minHeap.top(); minHeap.pop();

        Node* parent = new Node('\0', left->freq + right->freq);
        parent->left  = left;
        parent->right = right;

        minHeap.push(parent);
    }

    return minHeap.top(); 
}
// Generate Huffman Codes
void generateCodes(Node* root, string code, 
                   unordered_map<char, string>& codeMap) {
    if (!root) return;
    if (!root->left && !root->right) {
        codeMap[root->ch] = code;
        return;
    }

    generateCodes(root->left,  code + "0", codeMap);
    generateCodes(root->right, code + "1", codeMap);
}
// Encode the file
string encodeFile(const string& filename, 
                  unordered_map<char, string>& codeMap) {
    ifstream file(filename);
    string encodedStr = "";
    char ch;

    while (file.get(ch)) {
        encodedStr += codeMap[ch];
    }
    file.close();
    return encodedStr;
}

// Save encoded string to file
void saveEncodedFile(const string& encodedStr, 
                     const string& outputFile) {
    ofstream file(outputFile);
    file << encodedStr;
    file.close();
}

// Decode the encoded string using Huffman Tree
string decodeFile(const string& encodedStr, Node* root) {
    string decodedStr = "";
    Node* current = root;

    for (char bit : encodedStr) {
        if (bit == '0')
            current = current->left;
        else
            current = current->right;

        // Reached a leaf node
        if (!current->left && !current->right) {
            decodedStr += current->ch;
            current = root; // Start from root again
        }
    }
    return decodedStr;
}

// Save decoded string to file
void saveDecodedFile(const string& decodedStr,
                     const string& outputFile) {
    ofstream file(outputFile);
    file << decodedStr;
    file.close();
}
#endif