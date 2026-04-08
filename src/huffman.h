#ifndef HUFFMAN_H
#define HUFFMAN_H

#define MAX_TREE_HEIGHT 256 // based on ASCII having 256 characters

typedef struct Node {
    char charValue;
    int freq;
    struct Node *left;
    struct Node *right;
} Node;

typedef struct MinHeap {
    int size;
    int capacity;
    Node **array;
} MinHeap;

// Node functions:
Node *createNode(char data, int freq);
int isLeaf (Node *node);
void freeTree(Node *node);

// Heap functions:
MinHeap *createMinHeap(int capacity);
void insertNodeMinHeap(MinHeap *heap, Node *node);
Node *extractMinNode(MinHeap *heap);
void buildMinHeap(MinHeap *heap);

// Huffman functions:
Node *buildHuffmanTree(char data[], int freq[], int size);
void generateCodes(Node *root, int arr[], int top[]);
void HuffmanCodes(char data[], int freq[], int size);
void calculateFrequencies(char *text, MinHeap *heap);


#endif // HUFFMAN_H