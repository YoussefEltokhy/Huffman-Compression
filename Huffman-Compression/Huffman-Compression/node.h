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

class MinHeap {
private:
    Node* arr[256];
    int count;
    void heapifyUp(int i);
    void heapifyDown(int i);

public:
    MinHeap();
    void push(Node* n);
    Node* pop();
    int size();
    bool isEmpty();
};

bool countFrequencies(string filename, int freq[256]);

