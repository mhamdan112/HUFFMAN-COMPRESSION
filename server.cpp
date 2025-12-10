#include "httplib.h"
#include "Huffman.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

using namespace httplib;
using namespace std;

vector<unsigned char> binaryStringToBytes(const string& binaryStr) {
    vector<unsigned char> bytes;
    size_t numBytes = (binaryStr.length() + 7) / 8;
    bytes.reserve(numBytes);
    
    for (size_t i = 0; i < binaryStr.length(); i += 8) {
        unsigned char byte = 0;
        for (size_t j = 0; j < 8 && (i + j) < binaryStr.length(); ++j) {
            if (binaryStr[i + j] == '1') {
                byte |= (1 << (7 - j));
            }
        }
        bytes.push_back(byte);
    }
    return bytes;
}

string bytesToBinaryString(const vector<unsigned char>& bytes, size_t numBits) {
    string result;
    result.reserve(numBits);
    
    for (size_t i = 0; i < bytes.size(); ++i) {
        for (int j = 7; j >= 0; --j) {
            if (result.length() < numBits) {
                result += ((bytes[i] >> j) & 1) ? '1' : '0';
            }
        }
    }
    return result;
}

int main() {
    Server svr;

    svr.Get("/", [](const Request& req, Response& res) {
        ifstream file("index.html");
        if (!file) {
            res.set_content("Error: index.html not found", "text/plain");
            res.status = 404;
            return;
        }
        stringstream buffer;
        buffer << file.rdbuf();
        res.set_content(buffer.str(), "text/html");
    });

    svr.Post("/encode", [](const Request& req, Response& res) {
        try {
            if (!req.form.has_file("inputFile")) {
                res.set_content("Error: No file uploaded", "text/plain");
                res.status = 400;
                return;
            }
            
            auto files = req.form.get_files("inputFile");
            if (files.empty()) {
                res.set_content("Error: No file data", "text/plain");
                res.status = 400;
                return;
            }
            
            string content = files[0].content;
            if (content.empty()) {
                res.set_content("Error: Empty file", "text/plain");
                res.status = 400;
                return;
            }

            Huffman h;
            h.buildHuffmanTree(content);
            h.generateCodes(h.getRoot(), "");
            string encoded = h.encode(content);
            
            uint64_t originalBits = content.size() * 8;
            uint64_t compressedBits = encoded.length();
            auto codeTable = h.getCodeTable();

            stringstream compressedData;
            
            uint32_t tableSize = codeTable.size();
            compressedData.write(reinterpret_cast<const char*>(&tableSize), sizeof(tableSize));

            for (const auto& p : codeTable) {
                compressedData.put(p.first);
                uint32_t codeLen = p.second.length();
                compressedData.write(reinterpret_cast<const char*>(&codeLen), sizeof(codeLen));
                compressedData.write(p.second.c_str(), codeLen);
            }

            uint64_t numBits = encoded.length();
            compressedData.write(reinterpret_cast<const char*>(&numBits), sizeof(numBits));

            vector<unsigned char> encodedBytes = binaryStringToBytes(encoded);
            compressedData.write(reinterpret_cast<const char*>(encodedBytes.data()), encodedBytes.size());

            double spaceSavedPercent = (1.0 - ((double)compressedBits / originalBits)) * 100.0;
            double ratioValue = (double)originalBits / compressedBits;

            res.set_header("X-Original-Bits", to_string(originalBits));
            res.set_header("X-Compressed-Bits", to_string(compressedBits));
            res.set_header("X-Space-Saved-Percent", to_string(spaceSavedPercent));
            res.set_header("X-Ratio-Value", to_string(ratioValue));
            res.set_content(compressedData.str(), "application/octet-stream");
            res.set_header("Content-Disposition", "attachment; filename=\"compressed.huff\"");

            cout << "\n--- Compression Report ---\n";
            cout << "Original Size     : " << originalBits << " bits\n";
            cout << "Compressed Size   : " << compressedBits << " bits\n";
            cout << "Compression Ratio : " << ratioValue << " : 1\n";
            cout << "Space Saved       : " << spaceSavedPercent << "%\n";

        } catch (const exception& e) {
            res.set_content(string("Error: ") + e.what(), "text/plain");
            res.status = 500;
        }
    });

    svr.Post("/decode", [](const Request& req, Response& res) {
        try {
            if (!req.form.has_file("compressedFile")) {
                res.set_content("Error: No file uploaded", "text/plain");
                res.status = 400;
                return;
            }
            
            auto files = req.form.get_files("compressedFile");
            if (files.empty()) {
                res.set_content("Error: No file data", "text/plain");
                res.status = 400;
                return;
            }
            
            string compressedData = files[0].content;
            if (compressedData.empty()) {
                res.set_content("Error: Empty file", "text/plain");
                res.status = 400;
                return;
            }

            stringstream ss(compressedData);

            uint32_t tableSize;
            ss.read(reinterpret_cast<char*>(&tableSize), sizeof(tableSize));

            unordered_map<string, char> reverseCodeTable;
            for (uint32_t i = 0; i < tableSize; ++i) {
                char ch;
                ss.get(ch);
                uint32_t codeLen;
                ss.read(reinterpret_cast<char*>(&codeLen), sizeof(codeLen));
                
                string code(codeLen, '\0');
                ss.read(&code[0], codeLen);
                reverseCodeTable[code] = ch;
            }

            uint64_t numBits;
            ss.read(reinterpret_cast<char*>(&numBits), sizeof(numBits));

            vector<unsigned char> encodedBytes;
            char byte;
            while (ss.get(byte)) {
                encodedBytes.push_back(static_cast<unsigned char>(byte));
            }

            string encoded = bytesToBinaryString(encodedBytes, numBits);

            string decoded;
            string currentCode;
            for (char bit : encoded) {
                currentCode += bit;
                
                auto it = reverseCodeTable.find(currentCode);
                if (it != reverseCodeTable.end()) {
                    decoded += it->second;
                    currentCode.clear();
                }
            }

            res.set_content(decoded, "text/plain");
            res.set_header("Content-Disposition", "attachment; filename=\"decompressed.txt\"");

            cout << "Decoded file - Size: " << decoded.size() << " bytes\n";

        } catch (const exception& e) {
            res.set_content(string("Error: ") + e.what(), "text/plain");
            res.status = 500;
        }
    });

    cout << "======================================\n";
    cout << "  Huffman Coding Server\n";
    cout << "======================================\n";
    cout << "Server running at http://localhost:8080\n";
    cout << "Press Ctrl+C to stop the server\n";
    cout << "======================================\n\n";

    svr.listen("0.0.0.0", 8080);

    return 0;
}
