#pragma once
#include <string>
#include <unordered_map>
#include <map>
using namespace std;

struct Node {
    char data;
    int freq;
    Node* left;
    Node* right;

    Node(char c, int f) : data(c), freq(f), left(nullptr), right(nullptr) {}
    Node(Node* l, Node* r) : data('\0'), freq(l->freq + r->freq), left(l), right(r) {}
};

struct Compare {
    bool operator()(Node* a, Node* b) const {
        return a->freq > b->freq;
    }
};

class Huffman {
public:
    Huffman();
    ~Huffman();

    void buildHuffmanTree(const string& text);
    void buildHuffmanTree(const unordered_map<char, int>& freqMap);

    Node* getRoot() { return root; }
    void generateCodes(Node* root, const string& str);

    string encode(const string& text);
    string decode(const string& encodedStr);

    unordered_map<char, int> getFrequencyTable() const { return freqTable; }
    unordered_map<char, string> getCodeTable() const { return huffmanCodes; }

private:
    Node* root;
    unordered_map<char, string> huffmanCodes;
    unordered_map<char, int> freqTable;
};

class Huffman {
public:
    Huffman();
    ~Huffman();

    void buildHuffmanTree(const string& text);
    void buildHuffmanTree(const unordered_map<char, int>& freqMap);

    Node* getRoot() { return root; }
    void generateCodes(Node* root, const string& str);

    string encode(const string& text);
    string decode(const string& encodedStr);

    unordered_map<char, int> getFrequencyTable() const { return freqTable; }
    unordered_map<char, string> getCodeTable() const { return huffmanCodes; }

private:
    Node* root;
    unordered_map<char, string> huffmanCodes;
    unordered_map<char, int> freqTable;
};
