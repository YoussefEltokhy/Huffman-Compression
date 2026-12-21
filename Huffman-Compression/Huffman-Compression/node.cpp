#include "node.h"
#include <fstream>
using namespace std;

bool countFrequencies(string filename, int freq[256]) {
    for (int i = 0; i < 256; i++)
        freq[i] = 0;

    ifstream in(filename, ios::binary);
    if (!in)
        return false;

    char c;
    while (in.get(c))
        freq[(unsigned char)c]++;

    in.close();
    return true;
}

