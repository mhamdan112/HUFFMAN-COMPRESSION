# Simple one-command build and run script
g++ -std=c++11 -O2 server.cpp Huffman.cpp -o server.exe -lws2_32; if ($?) { .\server.exe }



