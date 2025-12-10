#include "Huffman.h"
#include <queue>

Huffman::Huffman() : root(nullptr) {}
Huffman::~Huffman() {}

void Huffman::buildHuffmanTree(const string& text) {
    freqTable.clear();
    for (char c : text) freqTable[c]++;

    priority_queue<Node*, vector<Node*>, Compare> pq;
    for (auto& p : freqTable) pq.push(new Node(p.first, p.second));

    if (pq.size() == 1) {
        Node* single = pq.top();
        root = new Node(single, new Node('\0', 0));
    } else {
        while (pq.size() > 1) {
            Node* left = pq.top(); pq.pop();
            Node* right = pq.top(); pq.pop();
            pq.push(new Node(left, right));
        }
        root = pq.top();
    }
}

void Huffman::buildHuffmanTree(const unordered_map<char, int>& freqMap) {
    freqTable = freqMap;

    priority_queue<Node*, vector<Node*>, Compare> pq;
    for (auto& p : freqTable) pq.push(new Node(p.first, p.second));

    if (pq.size() == 1) {
        Node* single = pq.top();
        root = new Node(single, new Node('\0', 0));
    } else {
        while (pq.size() > 1) {
            Node* left = pq.top(); pq.pop();
            Node* right = pq.top(); pq.pop();
            pq.push(new Node(left, right));
        }
        root = pq.top();
    }
}

void Huffman::generateCodes(Node* node, const string& str) {
    if (node == root) huffmanCodes.clear();
    if (!node) return;

    if (!node->left && !node->right)
        huffmanCodes[node->data] = str;

    generateCodes(node->left, str + "0");
    generateCodes(node->right, str + "1");
}

string Huffman::encode(const string& text) {
    string result;
    result.reserve(text.size() * 2);

    for (char c : text)
        result += huffmanCodes[c];

    return result;
}

string Huffman::decode(const string& encodedStr) {
    string result;
    if (!root) return result;
    
    Node* curr = root;

    for (char bit : encodedStr) {
        curr = (bit == '0') ? curr->left : curr->right;

        if (curr && !curr->left && !curr->right) {
            result += curr->data;
            curr = root;
        }
    }
    return result;
}
 