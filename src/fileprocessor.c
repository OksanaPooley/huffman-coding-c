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
            fprintf(output, "%d:%s\n", i, codes[i]);
        }
    }
    fprintf(output, "-1:END\n"); //marker to signify end of code table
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
    int charVal;
    char codeStr[MAX_TREE_HEIGHT];
    while (fscanf(input, "%d:%s\n", &charVal, codeStr) == 2) {
        if (charVal == -1) { //end marker
            break;
        }
        strcpy(codes[charVal], codeStr); // saves code in correspoding slot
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
                int bit = (codeByte >> i) & 1;
                if (bit == 1) {
                    codes[charByte][codeIndex++] = '1';
                } else {
                    codes[charByte][codeIndex++] = '0';
                }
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
        int bitsToProcess;
        if (hasNext) {
            bitsToProcess = 8;
        } else {
            bitsToProcess = validBitsInLastByte;
        }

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
