/**
 * File Processor for Huffman Coding Algorithm.
 * Handles reading and writing files for encoding and decoding.
 */

 #include <string.h>
 #include <stdio.h>
 #include "huffman.h"
 #include "fileprocessor.h"

/**
 * Encodes a text file using the Huffman Coding Algorithm.
 * To avoid loading the entire file into memory at once, it uses
 * a two-pass appraoch. The first pass calculates character
 * frequencies. The second pass encodes the text.
 * The output file contains the code table followed by 
 * the encoded bit string.
 */
void encodeFile(char *inputFile, char*outputFile) {
    // Open the file for processing.
    FILE *input = fopen(inputFile, "r");
    if (input == NULL) {
        printfI("Error: could not open input file '%s'\n", inputFile);
        return;
    }
    // First pass through file: calculate character frequencies.
    int count[256] = {0}; //array of 256 int int to 0, each slot==one possible ASCII char
    int c;
    while ((c = fgetc(input)) != EOF) {
        count[(unsigned char)c]++; // increments for each char separately
    }
    // Count unique characters to know heap capacity
    int unique = 0;
    for (int i = 0; i < 256; i++) {
        if (count[i] > 0) {
            unique++;
        }
    }
    //Build min heap from frequency info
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
    //Build Huffman Tree
    Node *root = buildHuffmanTree(heap);
    if (root == NULL) {
        fclose(input);
        free(heap->array);
        free(heap);
        return;
    }
    //Generate code
    char codes[256][MAX_TREE_HEIGHT];
    int arr[MAX_TREE_HEIGHT];
    generateCodes(root, codes, arr, 0);

    //Open the output file for writing
    FILE *output = fopen(outputFile, "w");
    if (output == NULL) {
        printf("Error: could not open output file '%s'\n", outputFile);
        fclose(input);
        freeTree(root);
        free(heap->array);
        free(heap);
        return;
    }

    //Write code table to top of output file, one entry per line,
    //char and code, separated by ':'.
    for (int i = 0; i < 256; i++) {
        if (count[i] > 0) {
            fprintf(output, "%c:%s\n", (char)i, codes[i]);
        }
    }
    //Encode text and write output to file.
    rewind(input);
    while ((c = fgetc(input)) != EOF) {
        fprintf(output, "%s", codes[(unsigned char)c]);
    }
    fclose(input);
    fclose(output);
    freeTree(root);
    free(heap->array);
    free(heap);

    printf("Encoding completed.\n");
    printf("Output written to '%s'\n", outputFile);
}

