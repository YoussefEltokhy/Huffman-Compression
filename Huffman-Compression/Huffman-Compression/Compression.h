#pragma once
#include <string>
#include <fstream>
#include "node.h"
#include "huffman.h"
using namespace std;

class BitWriter {
private:
    ofstream& out;
    unsigned char buffer;
    int bitCount;

public:
    BitWriter(ofstream& file);
    void writeBit(int bit);
    void flush();
};

class BitReader {
private:
    ifstream& in;
    unsigned char buffer;
    int bitsLeft;

public:
    BitReader(ifstream& file);
    bool readBit(int& bit);
};

bool compressFile(string inputName);
bool decompressFile(string comName);