#include <iostream>
#include <string>
#include "node.h"
#include "huffman.h"
using namespace std;

int main() {
    int freq[256];
    string name;
     cout << "File name: ";
         getline(cin, name);

    if (!countFrequencies(name, freq)) {
        cout << "Could not open file" << endl;
        return 0;
    }

    Node* root = buildHuffmanTree(freq);
       int total = 0;
     if (root != nullptr)
            total = root->freq;

    string codes[256];
    generateCodes(root, "", codes);

    if (!saveCodes(name + ".cod", codes, total)) {
          cout << "Could not save codes" << endl;
           deleteTree(root);
        return 0;
    }
    cout << "Saved " << name << ".cod" << endl;

    string loaded[256];
    int loadedTotal;
         if (!loadCodes(name + ".cod", loaded, loadedTotal)) {
           cout << "Could not load codes" << endl;
         deleteTree(root);
           return 0;
    }

    cout << "Total chars: " << loadedTotal << endl;
     for (int i = 0; i < 256; i++)
        if (loaded[i] != "")
              cout << (char)i << " = " << loaded[i] << endl;

      deleteTree(root);
        return 0;
}