#include "huffman.h"
#include <fstream>
using namespace std;

Node* buildHuffmanTree(int freq[256]) {
    MinHeap heap;

    for (int i = 0; i < 256; i++)
             if (freq[i] > 0)
                 heap.push(new Node((unsigned char)i, freq[i]));

    if (heap.isEmpty())
        return nullptr;

    while (heap.size() > 1) {
          Node* a = heap.pop();
         Node* b = heap.pop();

          Node* parent = new Node(0, a->freq + b->freq);
          parent->left = a;
             parent->right = b;

                   heap.push(parent);
    }

  return heap.pop();
}

void deleteTree(Node* root) {
    if (root == nullptr)
        return;
      deleteTree(root->left);
       deleteTree(root->right);
        delete root;
}

void generateCodes(Node* node, string code, string codes[256]) {
       if (node == nullptr)
            return;

    if (node->left == nullptr && node->right == nullptr) {
         if (code == "")
              code = "0";
        codes[node->ch] = code;
            return;
    }

      generateCodes(node->left, code + "0", codes);
    generateCodes(node->right, code + "1", codes);
}

bool saveCodes(string filename, string codes[256], int totalChars) {
      ofstream out(filename);
    if (!out)
        return false;

    int count = 0;
    for (int i = 0; i < 256; i++)
        if (codes[i] != "")
            count++;

    out << totalChars << endl;
      out << count << endl;
      for (int i = 0; i < 256; i++)
     if (codes[i] != "")
            out << i << " " << codes[i] << endl;

    out.close();
       return true;
}

bool loadCodes(string filename, string codes[256], int& totalChars) {
    for (int i = 0; i < 256; i++)
            codes[i] = "";

    ifstream in(filename);
    if (!in)
       return false;

    int count;
    if (!(in >> totalChars >> count))
    return false;

    for (int k = 0; k < count; k++) {
        int ch;
        string code;
          in >> ch >> code;
          if (!in || ch < 0 || ch > 255)
             return false;
      codes[ch] = code;
    }

    in.close();
    return true;
}