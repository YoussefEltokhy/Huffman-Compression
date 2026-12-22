#pragma once
#include <string>
using namespace std;

struct Node {
    unsigned char ch;
    int freq;
    Node* left;
    Node* right;

    Node(unsigned char c, int f) {
        ch = c;
        freq = f;
        left = nullptr;
        right = nullptr;
    }
};



bool countFrequencies(string filename, int freq[256]);