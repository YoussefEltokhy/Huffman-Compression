#pragma once
#include <string>
#include <vector>
using namespace std;

struct Node
{
	unsigned char ch;
	unsigned long long freq;
	Node* left;
	Node* right;
	Node(unsigned char ch, unsigned long long freq);
	Node(Node* left, Node* right);
	bool isleaf() const;
};

class MinHeap
{
public :
	void push(Node* node);
	Node* pop();
	int size() const;
	bool empty() const;

private:
	vector<Node*> data;
	void heapifyUp(int index);
	void heapifyDown(int index);
};

bool countFrequencies(const string& inputpath, unsigned long long freq[256]);
