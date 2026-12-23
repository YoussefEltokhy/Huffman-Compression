#include "Compression.h"
using namespace std;

BitWriter::BitWriter(ofstream& file) : out(file) {
    buffer = 0;
    bitCount = 0;
}

void BitWriter::writeBit(int bit) {
    buffer = (buffer << 1) | bit;
    bitCount++;

    if (bitCount == 8) {
        out.put(buffer);
        buffer = 0;
        bitCount = 0;
    }
}

void BitWriter::flush() {
    if (bitCount > 0) {
        buffer = buffer << (8 - bitCount);
        out.put(buffer);
        buffer = 0;
        bitCount = 0;
    }
}

bool compressFile(string inputName) {
    int freq[256];
    if (!countFrequencies(inputName, freq))
        return false;

    Node* root = buildHuffmanTree(freq);
    int total = 0;
    if (root != nullptr)
        total = root->freq;

    string codes[256];
    generateCodes(root, "", codes);

    if (!saveCodes(inputName + ".cod", codes, total)) {
        deleteTree(root);
        return false;
    }

    ifstream in(inputName, ios::binary);
    ofstream out(inputName + ".com", ios::binary);
    if (!in || !out) {
        deleteTree(root);
        return false;
    }

    BitWriter writer(out);
    char c;
    while (in.get(c)) {
        string code = codes[(unsigned char)c];
        for (int i = 0; i < (int)code.length(); i++) {
            if (code[i] == '1')
                writer.writeBit(1);
            else
                writer.writeBit(0);
        }
    }
    writer.flush();

    in.close();
    out.close();
    deleteTree(root);
    return true;
}

BitReader::BitReader(ifstream& file) : in(file) {
    buffer = 0;
    bitsLeft = 0;
}

bool BitReader::readBit(int& bit) {
    if (bitsLeft == 0) {
        char c;
        if (!in.get(c))
            return false;
        buffer = (unsigned char)c;
        bitsLeft = 8;
    }

    bit = (buffer >> (bitsLeft - 1)) & 1;
    bitsLeft--;
    return true;
}