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
void calculateFrequencies(char *text, MinHeap *heap);
Node *buildHuffmanTree(MinHeap *heap);
void generateCodes(Node *root, char codes[][MAX_TREE_HEIGHT], int arr[], int top);
void HuffmanCodes(char data[], int freq[], int size);

// Encode and decode functions:
char *encodeString(char *text);
char *decodeString(Node *root, char *encoded);

#endif // HUFFMAN_H