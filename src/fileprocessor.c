/**
 * File Processor for Huffman Coding Algorithm.
 * Handles reading and writing files for encoding and decoding.
 */

 #include <string.h>
 #include <stdio.h>
 #include <stdlib.h>
 #include "huffman.h"
 #include "fileprocessor.h"

/**
 * Encodes a text file using the Huffman Coding Algorithm.
 * To avoid loading the entire file into memory at once, it uses
 * a two-pass approach. The first pass calculates character
 * frequencies. The second pass encodes the text.
 * The output file contains the code table followed by 
 * the encoded bit string.
 */
void encodeFile(char *inputFile, char*outputFile) {
    // Open the file for processing.
    FILE *input = fopen(inputFile, "r");
    if (input == NULL) {
        printf("Error: could not open input file '%s'\n", inputFile);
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
    fprintf(output, "....\n"); //marker line to signify end of code table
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

/**
 * Decodes a Huffman encoded file back to its original text.
 * Reads the code table from the top of the file,
 * reconstructs the codes, then decodes the bit string.
 * @param inputFile The name of the encoded input file.
 * @param outputFile The name of the output decoded text file.
 */
void decodeFile(char *inputFile, char *outputFile) {
    // Open file for reading
    FILE *input = fopen(inputFile, "r");
    if (input == NULL) {
        printf("Error: could not open input file '%s'\n", inputFile);
        return;
    }
    // Read code table at top, each line in format "a:0"
    char codes[256][MAX_TREE_HEIGHT];
    for (int i = 0; i < 256; i++) {
        codes[i][0] = '\0'; // all codes initialize as empty strings
    }
    char line[MAX_TREE_HEIGHT + 3]; //character, colon, newline
    while (fgets(line, sizeof(line), input) != NULL) {
        if (strlen(line) >= 4 && memcmp(line, "....", 4) == 0) {
            break;
        }
        if (strlen(line) < 3) {  // skip lines too short to be valid entries
            continue;
    }
    char character = line[0];
    char *code = line + 2; // skip character and ':'
    int codeLength = strlen(code);
    if (code[codeLength - 1] == '\n') {
        code[codeLength - 1] = '\0'; // remove '\n'
    }
    strcpy(codes[(unsigned char)character], code);
    }
    //Rebuild Huffman Tree from the code table.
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
            curr->charValue = (char)i; // assign character to leaf node
        }
    }
    // Open output file for writing
    FILE *output = fopen(outputFile, "w");
    if (output == NULL) {
        printf("Error: could not open output file '%s'\n", outputFile);
        fclose(input);
        freeTree(root);
        return;
    }
    // Read encoded bit string, decode by walking tree.
    // At leaf, write char to output file, restart from root.
    Node *curr = root;
    int bit;
    while ((bit = fgetc(input)) != EOF) {
        if (bit == '0') {
            curr = curr->left;
        } else if (bit == '1') {
            curr = curr->right;
        }

        if (curr->left == NULL && curr->right == NULL) {
            fprintf(output, "%c", curr->charValue); // print code to file
            curr = root; // return to root
        }
    }

    fclose(input);
    fclose(output);
    freeTree(root);

    printf("Decoding complete.\n");
    printf("Output written to '%s'\n", outputFile);
}