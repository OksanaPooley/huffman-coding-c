/**
 * Unit Tests for Huffman Coding
 * file testHuffman.c testing huffman.c
 */

#include <stdio.h>
#include <stdlib.h>
#include "huffman.h"

/**
 * Create Node Tests.
 * Testing for correct initialization with given
 * character and freqency. Both child pointers must be
 * set to NULL.
 */

 int passed = 0; // Initialize counter for passed tests.
 int failed = 0; // Initialize counter for failed tests
/**
 * Tests that the character value is correctly assigned.
 */
void test_createNode_charValue() {
    Node *node = createNode('a', 5);
    if(node->charValue == 'a') {
        printf("PASS: test_createNode_charValue\n");
        passed++;
    } else {
        printf("FAIL: test_createNode_charValue\n");
        failed++;
    }
    freeTree(node);
}

/**
 * Tests that the frequency is correctly assigned to the new node.
 */
void test_createNode_freq() {
    Node *node = createNode('a', 5);
    if (node->freq == 5){
        printf("PASS: test_createNode_freq\n");
        passed++;
    } else {
        printf("FAIL: test_createNode_freq\n");
        failed++;
    }
    freeTree(node);
}

/**
 * Tests that the left child is initialized to NULL.
 */
void test_createNode_leftChildNULL() {
    Node *node = createNode('a', 5);
    if(node->left == NULL) {
        printf("PASS: test_createNode_leftChildNull\n");
        passed++;
    } else {
        printf("FAIL: test_createNode_leftChildNull\n");
        failed++;
    }
    freeTree(node);
}

/**
 * Tests that the right child is initialized to NULL.
 */
void test_createNode_rightChildNULL() {
    Node *node = createNode('a', 5);
    if(node->right == NULL) {
        printf("PASS: test_createNode_rightChildNull\n");
        passed++;
    } else {
        printf("FAIL: test_createNode_rightChildNull\n");
        failed++;
    }
    freeTree(node);
}

/**
 * Tests that a node with no children is correctly identified 
 * as a leaf node.
 */
void test_isLeaf_true() {
    Node *node = createNode('a', 5);
    if(isLeaf(node) == 1){
        printf("PASS: test_isLeaf_true\n");
        passed++;
    } else {
        printf("FAIL: test_isLeaf_true\n");
        failed++;
    }
    freeTree(node);
}

/**
 * Tests that a node with at least one child is correctly
 * identified as an internal node, and not a leaf.
 */
void test_isLeaf_false() {
    Node *parent = createNode('a', 5);
    parent->left = createNode('b', 3);
    if(isLeaf(parent) == 0) {
        printf("PASS: test_isLeaf_false\n");
        passed++;
    } else {
        printf("FAIL: test_isLeaf_false\n");
        failed++;
    }
    freeTree(parent);
}

/* Tests for calcualting frequencies. */

/**
 * Tests that a single character string has a frequency of 1.
 */
void test_calculateFrequencies_singleChar() {
    MinHeap *heap = createMinHeap(256);
    calculateFrequencies("a", heap);
    if (heap->size == 1 && heap->array[0]->freq == 1 && heap->array[0]->charValue == 'a') {
        printf("PASS: test_calculateFrequencies_singleChar\n");
        passed++;
    } else {
        printf("FAIL: test_calculateFrequencies_singleChar\n");
        failed++;
    }
    free(heap->array);
    free(heap);
}

/**
 * Tests that repeated characters are counted correctly.
 */
void test_calculateFrequencies_repeatedChar() {
    MinHeap *heap = createMinHeap(256);
    calculateFrequencies("aaa", heap);
    if (heap->size == 1 && heap->array[0]->freq == 3 && heap->array[0]->charValue == 'a') {
        printf("PASS: test_calculateFrequencies_repeatedChar\n");
        passed++;
    } else {
        printf("FAIL: test_calculateFrequencies_repeatedChar\n");
        failed++;
    }
    free(heap->array);
    free(heap);
}

/**
 * Tests that multiple different characters are counted correctly.
 */
void test_calculateFrequencies_multipleChar() {
    MinHeap *heap = createMinHeap(256);
    calculateFrequencies("aaabbc", heap);
    if (heap->size == 3 && heap->array[0]->freq == 1 && heap->array[0]->charValue == 'c') {
        printf("PASS: test_calculateFrequencies_multipleChar\n");
        passed++;
    } else {
        printf("FAIL: test_calculateFrequencies_multipleChar\n");
        failed++;
    }
    free(heap->array);
    free(heap);
}

/*Mini Heap Tests*/

/**
 * Tests that a min heap is created correctly with the given capacity.
 */
void test_createMinHeap() {
    MinHeap *heap = createMinHeap(10);
    if (heap != NULL && heap->size == 0 && heap->capacity == 10) {
        printf("PASS: test_createMinHeap\n");
        passed++;
    } else {
        printf("FAIL: test_createMinHeap\n");
        failed++;
    }
    free(heap->array);
    free(heap);
}

/**
 * Test that multiple nodes are inserted correctly, and that
 * the node with the lowest frequency is always at the root
 * of the heap.
 */
void test_insertNodeMinHeap() {
    MinHeap *heap = createMinHeap(10);
    insertNodeMinHeap(heap, createNode('a', 5));
    insertNodeMinHeap(heap, createNode('b', 2));
    insertNodeMinHeap(heap, createNode('c', 8));
    if (heap->size == 3 && heap->array[0]->freq == 2) {
        printf("PASS: test_insertNodeMinHeap\n");
        passed++;
    } else {
        printf("FAIL: test_insertNodeMinHeap\n");
        failed++;
    }
    free(heap->array);
    free(heap);
}

/**
 * Tests that extractMinNode returns the node with 
 * the lowest frequency from the heap.
 */
void test_extractMinNode() {
    MinHeap *heap = createMinHeap(10);
    insertNodeMinHeap(heap, createNode('a', 5));
    insertNodeMinHeap(heap, createNode('b', 2));
    insertNodeMinHeap(heap, createNode('c', 8));
    Node *min = extractMinNode(heap);
    if (min->freq == 2 && min->charValue == 'b') {
        printf("PASS: test_extractMinNode\n");
        passed++;
    } else {
        printf("FAIL: test_extractMinNode\n");
        failed++;
    }
    freeTree(min);
    free(heap->array);
    free(heap);
}
/*Build Huffman Tree Tests*/

/**
 * Tests that the root of the Huffman Tree is not NULL.
 */
void test_buildHuffmanTree_rootNotNull() {
    MinHeap *heap = createMinHeap(256);
    calculateFrequencies("aaabbc", heap);
    Node *root = buildHuffmanTree(heap);
    if (root != NULL) {
        printf("PASS: test_buildHuffmanTree_rootNotNull\n");
        passed++;
    } else {
        printf("FAIL: test_buildHuffmanTree_rootNotNull\n");
        failed++;
    }
    freeTree(root);
    free(heap->array);
    free(heap);
}

/**
 * Tests that the root frequency equals the sum of all
 * character frequencies.
 */
void test_buildHuffmanTree_rootFreq() {
    MinHeap *heap = createMinHeap(256);
    calculateFrequencies("aaabbc", heap);
    Node *root = buildHuffmanTree(heap);
    if (root->freq == 6) {
        printf("PASS: test_buildHuffmanTree_rootFreq\n");
        passed++;
    } else {
        printf("FAIL: test_buildHuffmanTree_rootFreq\n");
        failed++;
    }
    freeTree(root);
    free(heap->array);
    free(heap);
}

/**
 * Tests that a single character input returns a leaf as root.
 */
void test_buildHuffmanTree_singleChar() {
    MinHeap *heap = createMinHeap(256);
    calculateFrequencies("aaa", heap);
    Node *root = buildHuffmanTree(heap);
    if (isLeaf(root) && root->charValue == 'a' && root->freq == 3) {
        printf("PASS: test_buildHuffmanTree_singleChar\n");
        passed++;
    } else {
        printf("FAIL: test_buildHuffmanTree_singleChar\n");
        failed++;
    }
    freeTree(root);
    free(heap->array);
    free(heap);
}

/**
 * Main. Runs all tests and prints 
 * a summary of the outcome.
 */
int main() {
    printf("Running tests for nodes.\n");

    test_createNode_charValue();
    test_createNode_freq();
    test_createNode_leftChildNULL();
    test_createNode_rightChildNULL();
    test_isLeaf_true();
    test_isLeaf_false();

    test_calculateFrequencies_singleChar();
    test_calculateFrequencies_repeatedChar();
    test_calculateFrequencies_multipleChar();

    test_createMinHeap();
    test_createMinHeap();
    test_extractMinNode();

    test_buildHuffmanTree_rootNotNull();
    test_buildHuffmanTree_rootFreq();
    test_buildHuffmanTree_singleChar();

    printf("RESULTS\n");
    printf("Passed: %d.\n", passed);
    printf("Failed: %d.\n", failed);
    printf("Total tests: %d.\n", passed + failed);

    return 0;
}

