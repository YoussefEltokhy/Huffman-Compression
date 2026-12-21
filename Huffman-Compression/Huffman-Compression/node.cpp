#include "node.h"
#include <fstream>
#include <iostream>
#include <utility>
Node::Node(unsigned char ch, unsigned long long freq)
    : ch(ch), freq(freq), left(nullptr), right(nullptr) {}

Node::Node(Node* left, Node* right)
    : ch(0), freq(left->freq + right->freq), left(left), right(right) {}

bool Node::isleaf() const
{
    return left == nullptr && right == nullptr;
}

void MinHeap::push(Node* node)
{
    data.push_back(node);
    heapifyUp(static_cast<int>(data.size()) - 1);
}

Node* MinHeap::pop()
{
    if (data.empty())
        return nullptr;
    Node* top = data[0];
    data[0] = data.back();
    data.pop_back();
    if (!data.empty())
        heapifyDown(0);
    return top;
}

