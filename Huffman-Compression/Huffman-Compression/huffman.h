#pragma once
#include <string>
#include "Node.h"
using namespace std;

Node* buildHuffmanTree(int freq[256]);
   void deleteTree(Node* root);
    void generateCodes(Node* node, string code, string codes[256]);

bool saveCodes(string  filename , string codes[256], int totalChars);
   bool loadCodes(string filename, string codes[256], int& totalChars);