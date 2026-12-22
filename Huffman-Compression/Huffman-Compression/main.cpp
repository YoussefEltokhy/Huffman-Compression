#include <iostream>
#include "node.h"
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

    for (int i = 0; i < 256; i++)
        if (freq[i] > 0)
            cout << (char)i << ": " << freq[i] << endl;

    return 0;
}