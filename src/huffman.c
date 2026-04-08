/**
 * Huffman Coding Alorithm Implementation.
 */

#include <stdio.h>
#include <stdlib.h>
#include "huffman.h"

/**
 * Create a new node with the given character value and frequency.
 * Left and Right children are initialized to NULL.
 * @param char Character value of the node.
 * @param freq Frequency integer value.
 */
Node *createNode(char charValue, int freq) {
    Node *node = (Node*)malloc(sizeof(Node));
    if (node == NULL) {
        printf("Error: could not allocate memory for node.\n");
        return NULL;
    }
    node->charValue = charValue;
    node->freq = freq;
    node->left = NULL;
    node->right = NULL;
    return node;
}

/**
 * Evaluates whether a node is a leaf.
 * Returns 1 if the node is a leaf(no children),
 * or 0 otherwise.
 */
int isLeaf(Node* node) {
    return (node->left == NULL && node->right == NULL);
}

/**
 * Recursively frees all nodes in the tree.
 * First the children are freed, then the parent node.
 */
void freeTree(Node *node) {
    if (node == NULL) {
        return;
    }
    freeTree(node->left);
    freeTree(node->right);
    free(node);
}

/*Min Heap Functions*/

/**
 * Creates a new min heap with given capacity.
 */
MinHeap *createMinHeap(int capacity) {
    MinHeap *heap = (MinHeap*)malloc(sizeof(MinHeap));
    if (heap == NULL) {
        printf("Error: could not allocate memory for heap.\n");
        return NULL;
    }
    heap->size = 0;
    heap->capacity = capacity;
    heap->array = (Node**)malloc(capacity *sizeof(Node *));
    if (heap->array == NULL) {
        printf("Error: could not allocate memory for heap array.\n");
        free(heap); // to avoid memory leak, the heap needs to be freed
        return NULL;
    }
    return heap;
}

/**
 * Swap two nodes in the heap.
 */
void swapNodes(Node **a, Node **b) {
    Node *temp = *a;
    *a = *b;
    *b = temp;
}

/**
 * Restores the min heap property by pushing a node 
 * down from the given index until it is in the
 * correct position.
 */
void heapifyDown(MinHeap *heap, int index) {
    int smallest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

    if (left < heap->size && heap->array[left]->freq < heap->array[smallest]->freq) {
        smallest = left;
    }
    if (right < heap->size && heap->array[right]->freq < heap->array[smallest]->freq) {
        smallest = right;
    }
    if (smallest != index) {
        swapNodes(&heap->array[smallest], &heap->array[index]);
        heapifyDown(heap, smallest);
    }
}

/**
 * Restores the min heap property by bubbling up a node
 * from the given index until it is in its correct position.
 */
void heapifyUp(MinHeap *heap, int index) {
    int parent = (index -1) / 2;
    if (index > 0 && heap->array[index]->freq < heap->array[parent]->freq) {
        swapNodes(&heap->array[index], &heap->array[parent]);
        heapifyUp(heap, parent);
    }
}

/**
 * Inserts a node into the min heap and restores heap property.
 */
void insertNodeMinHeap(MinHeap *heap, Node* node) {
    heap->array[heap->size] = node;
    heap->size++;
    heapifyUp(heap, heap->size -1);
}

/**
 * Extracts and returns the node with the minimum frequency from
 * the heap and restores heap property.
 */
Node *extractMinNode(MinHeap *heap) {
    Node *min = heap->array[0];
    heap->array[0] = heap->array[heap->size - 1];
    heap->size--;
    heapifyDown(heap, 0);
    return min;
}

/**
 * Builds a min heap from an unordered array of nodes.
 */
void buildMinHeap(MinHeap *heap) {
    int n = heap->size - 1;
    for (int i = (n -1) /2; i >= 0; i--) {
        heapifyDown(heap, i);
    }
}

/* Huffman Functions */

/**
 * Counts the frequency of each character in a given string, 
 * builds a leaf node for each unique character, and inserts it 
 * directly into the min heap priority queue.
 */
void calculateFrequencies(char *text, MinHeap *heap) {
    int count[256] = {0}; // initialize all 256 elements to 0

    for (int i = 0; text[i]; i++) { // count frequency of each char using ASCII as index
        count[(unsigned char)text[i]]++;
    }
    for (int i = 0; i < 256; i++) { // build a leaf node for each unique character, insert into heap
        if (count[i] > 0) {
            insertNodeMinHeap(heap, createNode((char)i, count[i]));
        }
    }

}