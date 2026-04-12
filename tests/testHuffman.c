/**
 * Unit Tests for Huffman Coding
 * file testHuffman.c testing huffman.c
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

/* Generate Codes tests*/

/**
 * Tests that a single character input gets code "0".
 */
void test_generateCodes_singleChar() {
    MinHeap *heap = createMinHeap(256);
    calculateFrequencies("aaa", heap);
    Node *root = buildHuffmanTree(heap);
    char codes[256][MAX_TREE_HEIGHT];
    int arr[MAX_TREE_HEIGHT];
    generateCodes(root, codes, arr, 0);
    if (codes['a'][0] == '0' && codes['a'][1] == '\0') {
        printf("PASS: test_generateCodes_singleChar\n");
        passed++;
    } else {
        printf("FAIL: test_generateCodes_singleChar\n");
        failed++;
    }
    freeTree(root);
    free(heap->array);
    free(heap);
}

/**
 * Tests that the most frequent character gets the shortest code.
 */
void test_generateCodes_shortestCode() {
    MinHeap *heap = createMinHeap(256);
    calculateFrequencies("aaabbc", heap);
    Node *root = buildHuffmanTree(heap);
    char codes[256][MAX_TREE_HEIGHT];
    int arr[MAX_TREE_HEIGHT];
    generateCodes(root, codes, arr, 0);
    if (strlen(codes['a']) < strlen(codes['b']) && strlen(codes['a']) < strlen(codes['c'])) {
        printf("PASS: test_generateCodes_shortestCode\n");
        passed++;
    } else {
        printf("FAIL: test_generateCodes_shortestCode\n");
        failed++;
    }
    freeTree(root);
    free(heap->array);
    free(heap);
}

/**
 * Tests that the ordering of character frequency
 * works with the codes generated. This means that
 * a more frequent character will have a shorter or equal
 * length code compared to a less frequent character.
 * The test uses <= because even if two characters have
 * different frequencies, they may still have the same
 * code length.
 */
void test_codeLength_byFrequency() {
    MinHeap *heap = createMinHeap(256);
    calculateFrequencies("aaabbc", heap); // a=3, b=2, c=1
    Node *root = buildHuffmanTree(heap);
    char codes[256][MAX_TREE_HEIGHT];
    int arr[MAX_TREE_HEIGHT];
    generateCodes(root, codes, arr, 0);

    int lengthA = strlen(codes['a']);
    int lengthB = strlen(codes['b']);
    int lengthC = strlen(codes['c']);

    int pass;
    if (lengthA <= lengthB && lengthB <= lengthC) {
        pass = 1;
    } else {
        pass = 0;
    }

    if (pass == 1) {
        printf("PASS: test_codeLength_byFrequency\n");
        passed++;
    } else {
        printf("FAIL: test_codeLength_byFrequency\n");
        failed++;
    }

    freeTree(root);
    free(heap->array);
    free(heap);
}
/**
 * Tests that the codes generated are prefix free, 
 * meaning that no code is a prefix of a larger code 
 * of another character.
 */
void test_prefixFree() {
    MinHeap *heap = createMinHeap(256);
    calculateFrequencies("aaabbc", heap);
    Node *root = buildHuffmanTree(heap);
    char codes[256][MAX_TREE_HEIGHT];
    int arr[MAX_TREE_HEIGHT];
    generateCodes(root, codes, arr, 0);

    // Check every pair of codes
    char *chars = "abc";
    int pass = 1;
    for (int i = 0; chars[i]; i++) {
        for (int j = 0; chars[j]; j++) {
            if (i == j) continue;
            int li = strlen(codes[(unsigned char)chars[i]]);
            int lj = strlen(codes[(unsigned char)chars[j]]);
            
            int shorter;
            if (li < lj) {
                shorter = li;
            } else {
                shorter = lj;
            }

            if (strncmp(codes[(unsigned char)chars[i]],
                        codes[(unsigned char)chars[j]],
                        shorter) == 0) {
                pass = 0;
            }
        }
    }
    if (pass == 1) {
        printf("PASS: test_prefixFree\n");
        passed++;
    } else {
        printf("FAIL: test_prefixFree\n");
        failed++;
    }

    freeTree(root);
    free(heap->array);
    free(heap);
}
 
/**
 * Tests that the encoded text can be decoded to its 
 * original form.
 */
void test_roundTrip() {
    char *text = "aaabbc";
    MinHeap *heap = createMinHeap(256);
    calculateFrequencies(text, heap);
    Node *root = buildHuffmanTree(heap);
    char codes[256][MAX_TREE_HEIGHT];
    int arr[MAX_TREE_HEIGHT];
    generateCodes(root, codes, arr, 0);

    // Encode the text into a bit string
    char encoded[1024] = "";
    for (int i = 0; text[i]; i++) {
        strcat(encoded, codes[(unsigned char)text[i]]);
    }

    // Decode the bit string back into text
    char *decoded = decodeString(root, encoded);

    // Compare decoded result to original
    int pass;
    if (strcmp(decoded, text) == 0) {
        pass = 1;
    } else {
        pass = 0;
    }

    if (pass == 1) {
        printf("PASS: test_roundTrip\n");
        passed++;
    } else {
        printf("FAIL: test_roundTrip\n");
        failed++;
    }

    free(decoded);
    freeTree(root);
    free(heap->array);
    free(heap);
}

/**
 * Tests encodeString with a single repeated character ("aaaa").
 * Verifies the edge case where only one unique character exists,
 * which should produce a code of '0' for each occurrence.
 */
void test_encodeString_singleRepeatedChar() {
    char *encoded = encodeString("aaaa");
    if (encoded != NULL && strcmp(encoded, "0000") == 0) {
        printf("PASS: test_encodeString_singleRepeatedChar\n");
        passed++;
    } else {
        printf("FAIL: test_encodeString_singleRepeatedChar\n");
        failed++;
    }
    free(encoded);
}

/**
 * Tests encodeString with a known frequency distribution ("aab").
 * 'a' appears twice and 'b' once, so 'a' should receive the shorter code.
 * Verifies the encoded length is 3 bits (2 bits for 'a','a' + 1 bit for 'b').
 * Length is checked rather than exact bits since symbol received
 * may vary '0' vs '1'.
 */
void test_encodeString_knownFrequencies() {
    char *encoded = encodeString("aab");
    if (encoded != NULL && strlen(encoded) == 3) {
        printf("PASS: test_encodeString_knownFrequencies\n");
        passed++;
    } else {
        printf("FAIL: test_encodeString_knownFrequencies\n");
        failed++;
    }
    free(encoded);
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
    test_insertNodeMinHeap();
    test_extractMinNode();

    test_buildHuffmanTree_rootNotNull();
    test_buildHuffmanTree_rootFreq();
    test_buildHuffmanTree_singleChar();

    test_generateCodes_singleChar();
    test_generateCodes_shortestCode();
    test_codeLength_byFrequency();
    test_prefixFree();
    test_roundTrip();

    test_encodeString_singleRepeatedChar();
    test_encodeString_knownFrequencies();

    printf("RESULTS\n");
    printf("Passed: %d.\n", passed);
    printf("Failed: %d.\n", failed);
    printf("Total tests: %d.\n", passed + failed);

    return 0;
}

