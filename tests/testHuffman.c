/**
 * Unit Tests for Huffman Coding
 * file testHuffman.c testing huffman.c
 */

#include <stdio.h>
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

    printf("RESULTS\n");
    printf("Passed: %d.\n", passed);
    printf("Failed: %d.\n", failed);
    printf("Total tests: %d.\n", passed + failed);

    return 0;
}

