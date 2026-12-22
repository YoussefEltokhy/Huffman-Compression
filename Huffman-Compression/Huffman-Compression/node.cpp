#include "node.h"
#include <fstream>
using namespace std;

MinHeap::MinHeap() {
    count = 0;
}

void MinHeap::push(Node* n) {
    if (count == 256)
        return;
    arr[count] = n;
    heapifyUp(count);
    count++;
}

Node* MinHeap::pop() {
    if (count == 0)
        return nullptr;
    Node* top = arr[0];
    count--;
    arr[0] = arr[count];
    heapifyDown(0);
    return top;
}

void MinHeap::heapifyUp(int i) {
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (arr[i]->freq < arr[parent]->freq) {
            Node* temp = arr[i];
            arr[i] = arr[parent];
            arr[parent] = temp;
            i = parent;
        }
        else
            break;
    }
}

void MinHeap::heapifyDown(int i) {
    while (true) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int smallest = i;

        if (left < count && arr[left]->freq < arr[smallest]->freq)
            smallest = left;
        if (right < count && arr[right]->freq < arr[smallest]->freq)
            smallest = right;

        if (smallest == i)
            break;

        Node* temp = arr[i];
        arr[i] = arr[smallest];
        arr[smallest] = temp;
        i = smallest;
    }
}

int MinHeap::size() {
    return count;
}

bool MinHeap::isEmpty() {
    return count == 0;
}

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

