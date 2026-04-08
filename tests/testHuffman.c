/**
 * Unit Tests for Huffman Coding
 * file testHuffman.c testing huffman.c
 */

#include <stdio.h>
#include <assert.h>
#include "huffman.h"

/**
 * Create Node Tests.
 * Testing for correct initialization with given
 * character and freqency. Both child pointers must be
 * set to NULL.
 */

/**
 * Tests that the character value is correctly assigned.
 */
void test_createNode_charValue() {
    Node *node = createNode('a', 5);
    assert(node->charValue == 'a');
    printf("PASS: test_createNode_charValue\n");
    freeTree(node);
}

/**
 * Tests that the frequency is correctly assigned to the new node.
 */
void test_createNode_freq() {
    Node *node = createNode('a', 5);
    assert(node->freq == 5);
    printf("PASS: test_createNode_freq\n");
    freeTree(node);
}

/**
 * Tests that the left child is initialized to NULL.
 */
void test_createNode_leftChildNULL() {
    Node *node = create('a', 5);
    assert(node->left == NULL);
    printf("PASS: test_createNode_leftChildNull\n");
    freeTree(node);
}

/**
 * Tests that the right child is initialized to NULL.
 */
void test_createNode_rightChildNULL() {
    Node *node = create('a', 5);
    assert(node->right == NULL);
    printf("PASS: test_createNode_rightChildNull\n");
    freeTree(node);
}

/**
 * Tests that a node with no children is correctly identified 
 * as a leaf node.
 */
void test_isLeaf_true() {
    Node *node = createNode('a', 5);
    assert(isLeaf(node) == 1);
    printf("PASS: test_isLeaf_true\n");
    freeTree(node);
}

/**
 * Tests that a node with at least one child is correctly
 * identified as an internal node, and not a leaf.
 */
void test_isLeaf_false() {
    Node *parent = createNode('a', 5);
    parent->left = createNode('b', 3);
    assert(isLeaf(parent) == 0);
    printf("PASS: test_isLeaf_false\n");
    freeTree(parent);
}

