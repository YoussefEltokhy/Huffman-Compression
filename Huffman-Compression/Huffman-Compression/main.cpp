#include <iostream>
#include <string>
#include "node.h"
#include "huffman.h"
#include "Compression.h"
using namespace std;

void doCompress(string name) {
    if (compressFile(name))
        cout << "Done. Created " << name << ".com and " << name << ".cod" << endl;
    else
        cout << "Error: could not compress " << name << endl;
}

void doDecompress(string name) {
    if (decompressFile(name))
        cout << "Done. Original file rebuilt from " << name << endl;
    else
        cout << "Error: could not decompress " << name << endl;
}

void showUsage() {
    cout << "Usage:" << endl;
    cout << "  Application.exe -c inputfile" << endl;
    cout << "  Application.exe -d filename.com" << endl;
}

int main(int argc, char* argv[]) {
    if (argc == 3) {
        string option = argv[1];
        string name = argv[2];

        if (option == "-c")
            doCompress(name);
        else if (option == "-d")
            doDecompress(name);
        else
            showUsage();
        return 0;
    }

    if (argc != 1) {
        showUsage();
        return 0;
    }

    while (true) {
        cout << endl;
        cout << "  HUFFMAN COMPRESSION" << endl;
        cout << "1 Compress a file" << endl;
        cout << "2 Decompress a file" << endl;
        cout << "3 Exit" << endl;
        cout << "Choice: ";

        string choice;
        getline(cin, choice);

        if (choice == "1") {
            string name;
            cout << "File path to compress: ";
            getline(cin, name);
            doCompress(name);
        }
        else if (choice == "2") {
            string name;
            cout << "Path of the .com file: ";
            getline(cin, name);
            doDecompress(name);
        }
        else if (choice == "3") {
            cout << "UNTIL WE MEET NEXT TIME" << endl;
            break;
        }
        else {
            cout << "Invalid choice, enter 1 2 or 3" << endl;
        }
    }

    return 0;
}