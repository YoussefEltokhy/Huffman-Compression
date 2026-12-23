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

Node* rebuildTree(string codes[256]) {
    Node* root = new Node(0, 0);

    for (int i = 0; i < 256; i++) {
        if (codes[i] == "")
            continue;

        Node* current = root;
        for (int j = 0; j < (int)codes[i].length(); j++) {
            if (codes[i][j] == '0') {
                if (current->left == nullptr)
                    current->left = new Node(0, 0);
                current = current->left;
            }
            else {
                if (current->right == nullptr)
                    current->right = new Node(0, 0);
                current = current->right;
            }
        }
        current->ch = (unsigned char)i;
    }

    return root;
}

bool decompressFile(string comName) {
    string originalName = comName;
    if (comName.length() > 4 && comName.substr(comName.length() - 4) == ".com")
        originalName = comName.substr(0, comName.length() - 4);
    else
        comName = comName + ".com";

    string codes[256];
    int total;
    if (!loadCodes(originalName + ".cod", codes, total))
        return false;

    ifstream in(comName, ios::binary);
    if (!in)
        return false;

    ofstream out(originalName, ios::binary);
    if (!out)
        return false;

    Node* root = rebuildTree(codes);
    BitReader reader(in);
    Node* current = root;
    int written = 0;
    int bit;

    while (written < total) {
        if (!reader.readBit(bit))
            break;

        if (bit == 0)
            current = current->left;
        else
            current = current->right;

        if (current == nullptr)
            break;

        if (current->left == nullptr && current->right == nullptr) {
            out.put(current->ch);
            written++;
            current = root;
        }
    }

    in.close();
    out.close();
    deleteTree(root);
    return written == total;
}