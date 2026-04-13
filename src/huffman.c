/**
 * Huffman Coding Alorithm Implementation.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "huffman.h"

/**
 * Create a new node with the given character value and frequency.
 * Left and Right children are initialized to NULL.
 * @param charValue Character value of the node.
 * @param freq Frequency integer value.
 * @return node The newly created node, or NULL
 *          if allocation fails.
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
 * @param node The node to be evaluated.
 * @return 1 if node is a leaf, 0 otherwise.
 */
int isLeaf(Node* node) {
    return (node->left == NULL && node->right == NULL);
}

/**
 * Recursively frees all nodes in the tree.
 * First the children are freed, then the parent node.
 * @param node The root of the tree to be freed.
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
 * @param capacity Maximum number of nodes that the heap can hold.
 * @return heap The newly created heap, or NULL if allocation fails.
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
 * @param a Pointer to the first node.
 * @param b Pointer to the second node.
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
 * @param heap The min heap.
 * @param index Index of the node to heapify down from.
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
 * @param heap The min heap.
 * @param index Index of the node to heapify up from.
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
 * @param heap The min heap
 * @param node The node to insert.
 */
void insertNodeMinHeap(MinHeap *heap, Node* node) {
    heap->array[heap->size] = node;
    heap->size++;
    heapifyUp(heap, heap->size -1);
}

/**
 * Extracts and returns the node with the minimum frequency from
 * the heap and restores heap property.
 * @param heap The min heap.
 * @return min The node with the minimum frequency.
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
 * @param heap The min heap to build.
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
 * Maps to the Q = C step of the Huffman Coding Algorithm.
 * @param text Input string to calculate char frequencies from.
 * @param heap The min heap to insert the nodes into.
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

/**
 * Builds the Huffman tree from the min heap priority queue.
 * Implements the CLRS Huffman Algorithm:
 * while there is more than one node in the queue,
 * extract the two minimum nodes, merge them into a new,
 * internal node, and insert back into the queue.
 * The last remaining node is the root of the Huffman tree.
 * @param heap The heap that contains the nodes to be used for the tree.
 * @return The root of the completed Huffman tree.
 */
Node *buildHuffmanTree(MinHeap *heap) {
    while (heap->size > 1) {
        Node *x = extractMinNode(heap); // x <- Extract-Min(Q)
        Node *y = extractMinNode(heap); // y <- Extract-Min(Q)
        Node *z = createNode('\0', x->freq + y->freq); // new internal node z, freq of x + freq of y
        z->left = x; // assign x as left node
        z->right = y; // assign y as right node
        insertNodeMinHeap(heap, z); // insert z into Queue
    }
    return extractMinNode(heap); //return the root of the Huffman Tree
}

/**
 * Recursively traverses the Huffman Tree and generates 
 * binary codes for each character.
 * Assigns 0 for left branch step and 1 for right branch step.
 * When a leaf is reached, the code is stored in the codes array.
 * @param root The current node in the tree.
 * @param codes A 2D array to store the binary code for each char.
 * @param arr Array to store the current path of 0s and 1s.
 * @param top Current depth/index in the arr array.
 */
void generateCodes(Node *root, char codes[][MAX_TREE_HEIGHT], int arr[], int top) {
    if (isLeaf(root) && top == 0) { // handling single character 
        codes[(unsigned char)root->charValue][0] = '0';
        codes[(unsigned char)root->charValue][1] = '\0';
        return;
    }
    if (root->left != NULL) { // assign 0 for left branch and recurse
        arr[top] = 0;
        generateCodes(root->left, codes, arr, top + 1);
    }
    if (root->right != NULL) { // assign 1 for right branch and recurse
        arr[top] = 1;
        generateCodes(root->right, codes, arr, top + 1);
    }
    if (isLeaf(root)) {
        for (int i = 0; i < top; i++) {
            codes[(unsigned char)root->charValue][i] = arr[i] + '0';
        }
        codes[(unsigned char)root->charValue][top] = '\0'; 
    }
}
/**
 * Encodes a string using Huffman Coding Algorithm.
 * @param text String that is to be encoded.
 * @return The encoded bit string, or NULL if allocation fails.
 */
char *encodeString(char *text) {
    // Build min heap and calculate frequencies:
    MinHeap *heap = createMinHeap(256);
    calculateFrequencies(text, heap);

    // Build the Huffman tree:
    Node *root = buildHuffmanTree(heap);

    // Generate the code table:
    char codes[256][MAX_TREE_HEIGHT];
    int arr[MAX_TREE_HEIGHT];
    generateCodes(root, codes, arr, 0);

    // Calculate encoded string length:
    int encodedLength = 0;
    for (int i = 0; text[i] != '\0'; i++) {
        encodedLength += strlen(codes[(unsigned char) text[i]]);
    }

    // Allocate memory for encoded string.
    char *encoded = (char*)malloc(encodedLength + 1);
    if (encoded == NULL) {
        printf("Error: could not allocate memory for encoded string.\n");
        freeTree(root);
        free(heap->array);
        free(heap);
        return NULL;
    }

    // Build the encoded string
    encoded[0] = '\0';
    for (int i = 0; text[i] != '\0'; i++) {
        strcat(encoded, codes[(unsigned char)text[i]]);
    }

    //Free the tree and the heap
    freeTree(root);
    free(heap->array);

    return encoded;
}
/**
 * Decodes an encoded text to its original form.
 * @param root Node that is a root of the heap to be decoded.
 * @param encoded The encoded characters that are to be decoded.
 */
char *decodeString(Node *root, char *encoded) {
    char *result = malloc(strlen(encoded) + 1); // +1 for in case of '\0'
    int resultIndex = 0;
    Node *curr = root; // starting point for traversing down

    for (int i = 0; encoded[i] != '\0'; i++) {
        if (encoded[i] == '0') {
            curr = curr->left;
        } else {
            curr = curr->right;
        }

        if (curr->left == NULL && curr->right == NULL) { // leaf node reached
            result[resultIndex] = curr->charValue; // write code to index
            resultIndex++;
            curr = root;
        }
    }

    result[resultIndex] = '\0';
    return result;
}

/* Encoding and writing in full binary */

/**
 * Encodes a text file using the Huffman Coding Algorithm.
 * Writes the code table and encoded data entirely in binary.
 * File structure:
 * - Code table: for each unique character:
 *   [1 byte: char][1 byte: code length][packed code bits]
 * - End of table marker: [1 byte: 255][1 byte: 0]
 * - [1 byte: valid bits in last byte]
 * - Packed binary encoded data
 * @param inputFile The name of the input file to encode.
 * @param outputFile The name of the output binary file.
 */
void encodeFileBinary(char *inputFile, char *outputFile) {
    // Open the file for processing
    FILE *input = fopen(inputFile, "r");
    if (input == NULL) {
        printf("Error: could not open input file '%s'\n", inputFile);
        return;
    }
    // First pass: calculate character frequencies
    int count[256] = {0};
    int c;
    while ((c = fgetc(input)) != EOF) {
        count[(unsigned char)c]++;
    }
    // Count unique characters
    int unique = 0;
    for (int i = 0; i < 256; i++) {
        if (count[i] > 0) unique++;
    }
    // Build min heap and Huffman tree
    MinHeap *heap = createMinHeap(unique);
    if (heap == NULL) {
        fclose(input);
        return;
    }
    for (int i = 0; i < 256; i++) {
        if (count[i] > 0) {
            insertNodeMinHeap(heap, createNode((char)i, count[i]));
        }
    }
    Node *root = buildHuffmanTree(heap);
    if (root == NULL) {
        fclose(input);
        free(heap->array);
        free(heap);
        return;
    }
    // Generate codes
    char codes[256][MAX_TREE_HEIGHT];
    int arr[MAX_TREE_HEIGHT];
    generateCodes(root, codes, arr, 0);

    // Open output file in binary write mode
    FILE *output = fopen(outputFile, "wb");
    if (output == NULL) {
        printf("Error: could not open output file '%s'\n", outputFile);
        fclose(input);
        freeTree(root);
        free(heap->array);
        free(heap);
        return;
    }

    // Write code table in binary
    for (int i = 0; i < 256; i++) {
        if (count[i] > 0) {
            unsigned char charByte = (unsigned char)i;
            unsigned char codeLen = (unsigned char)strlen(codes[i]);
            fwrite(&charByte, 1, 1, output);  // write character
            fwrite(&codeLen, 1, 1, output);   // write code length

            // Pack code bits into bytes and write
            unsigned char byte = 0;
            int bitCount = 0;
            for (int j = 0; codes[i][j] != '\0'; j++) {
                byte = (byte << 1) | (codes[i][j] - '0');
                bitCount++;
                if (bitCount == 8) {
                    fwrite(&byte, 1, 1, output);
                    byte = 0;
                    bitCount = 0;
                }
            }
            // Write last partial byte of code if needed
            if (bitCount > 0) {
                byte = byte << (8 - bitCount);
                fwrite(&byte, 1, 1, output);
            }
        }
    }

    // Write end of table marker
    unsigned char endMarker = 255;
    unsigned char endLen = 0;
    fwrite(&endMarker, 1, 1, output);
    fwrite(&endLen, 1, 1, output);

    // Calculate total bits to determine valid bits in last byte
    rewind(input);
    int totalBits = 0;
    while ((c = fgetc(input)) != EOF) {
        totalBits += strlen(codes[(unsigned char)c]);
    }
    unsigned char validBitsInLastByte = totalBits % 8;
    if (validBitsInLastByte == 0) validBitsInLastByte = 8;
    fwrite(&validBitsInLastByte, 1, 1, output);

    // Write packed binary encoded data
    rewind(input);
    unsigned char byte = 0;
    int bitCount = 0;
    while ((c = fgetc(input)) != EOF) {
        char *code = codes[(unsigned char)c];
        for (int i = 0; code[i] != '\0'; i++) {
            byte = (byte << 1) | (code[i] - '0');
            bitCount++;
            if (bitCount == 8) {
                fwrite(&byte, 1, 1, output);
                byte = 0;
                bitCount = 0;
            }
        }
    }
    // Write last partial byte if any bits remain
    if (bitCount > 0) {
        byte = byte << (8 - bitCount);
        fwrite(&byte, 1, 1, output);
    }

    fclose(input);
    fclose(output);
    freeTree(root);
    free(heap->array);
    free(heap);

    printf("Binary encoding completed.\n");
    printf("Output written to '%s'\n", outputFile);
}
/* Decode binary file into text.*/
/**
 * Decodes a binary Huffman encoded file back to its original text.
 * Reads the binary code table, reconstructs the Huffman tree,
 * reads the valid bit count, then unpacks binary bytes and
 * decodes by walking the tree.
 * @param inputFile The name of the encoded binary input file.
 * @param outputFile The name of the output decoded text file.
 */
void decodeFileBinary(char *inputFile, char *outputFile) {
    // Open file in binary read mode
    FILE *input = fopen(inputFile, "rb");
    if (input == NULL) {
        printf("Error: could not open input file '%s'\n", inputFile);
        return;
    }

    // Read binary code table
    char codes[256][MAX_TREE_HEIGHT];
    for (int i = 0; i < 256; i++) {
        codes[i][0] = '\0';
    }

    unsigned char charByte, codeLen;
    while (fread(&charByte, 1, 1, input) == 1) {
        fread(&codeLen, 1, 1, input);

        // End of table marker
        if (charByte == 255 && codeLen == 0) break;

        // Read packed code bits and unpack into code string
        int bitsRead = 0;
        int codeIndex = 0;
        int bytesNeeded = (codeLen + 7) / 8;
        for (int b = 0; b < bytesNeeded; b++) {
            unsigned char codeByte;
            fread(&codeByte, 1, 1, input);
            for (int i = 7; i >= 0 && bitsRead < codeLen; i--) {
                codes[charByte][codeIndex++] = ((codeByte >> i) & 1) ? '1' : '0';
                bitsRead++;
            }
        }
        codes[charByte][codeIndex] = '\0';
    }

    // Rebuild Huffman tree from code table
    Node *root = createNode('\0', 0);
    for (int i = 0; i < 256; i++) {
        if (codes[i][0] != '\0') {
            Node *curr = root;
            for (int j = 0; codes[i][j] != '\0'; j++) {
                if (codes[i][j] == '0') {
                    if (curr->left == NULL) {
                        curr->left = createNode('\0', 0);
                    }
                    curr = curr->left;
                } else {
                    if (curr->right == NULL) {
                        curr->right = createNode('\0', 0);
                    }
                    curr = curr->right;
                }
            }
            curr->charValue = (char)i;
        }
    }

    // Read valid bits in last byte
    unsigned char validBitsInLastByte;
    fread(&validBitsInLastByte, 1, 1, input);

    // Open output file
    FILE *output = fopen(outputFile, "w");
    if (output == NULL) {
        printf("Error: could not open output file '%s'\n", outputFile);
        fclose(input);
        freeTree(root);
        return;
    }

    // Read binary bytes, unpack bits, walk tree
    Node *curr = root;
    unsigned char byte;
    unsigned char nextByte;
    int hasNext = fread(&nextByte, 1, 1, input);

    while (hasNext) {
        byte = nextByte;
        hasNext = fread(&nextByte, 1, 1, input);
        int bitsToProcess = hasNext ? 8 : validBitsInLastByte;

        for (int i = 7; i >= 8 - bitsToProcess; i--) {
            int bit = (byte >> i) & 1;
            if (bit == 0) {
                curr = curr->left;
            } else {
                curr = curr->right;
            }
            if (curr->left == NULL && curr->right == NULL) {
                fprintf(output, "%c", curr->charValue);
                curr = root;
            }
        }
    }

    fclose(input);
    fclose(output);
    freeTree(root);

    printf("Binary decoding complete.\n");
    printf("Output written to '%s'\n", outputFile);
}
