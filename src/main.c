/**
 * Main entry point for the Huffman Coding program.
 * Takes commands:
 * ./huffman.out encode input.txt output.txt
 * ./huffman.out decode input.txt output.txt
 * ./huffman.out encodestring "aaabbc"
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "huffman.h"
#include "fileprocessor.h"

/**
 * Main function. Reads command line arguments and
 * calls the appropriate encode or decode function.
 * @param argc The number of command line arguments.
 * @param argv The array of command line arguments.
 * @return 0 if successful, 1 if an error occurred.
 */
int main(int argc, char *argv[]) {

    /* Check that the correct number of arguments were passed.
     * We expect 4 arguments:
     * 1. the program name (./huffman.out)
     * 2. the mode (encode or decode)
     * 3. the input file name
     * 4. the output file name
     */
    if (argc != 4) {
        printf("Usage: ./huffman.out encode input.txt output.txt\n");
        printf("       ./huffman.out decode input.txt output.txt\n");
        return 1;
    }

    /* Store the arguments in named variables for clarity */
    char *mode      = argv[1];
    char *inputFile  = argv[2];
    char *outputFile = argv[3];

    /* Call the appropriate function based on the mode */
    if (strcmp(mode, "encode") == 0) {
        printf("Encoding %s to %s\n", inputFile, outputFile);
        encodeFile(inputFile, outputFile);
    } else if (strcmp(mode, "decode") == 0) {
        printf("Decoding %s to %s\n", inputFile, outputFile);
        decodeFile(inputFile, outputFile);
    } else {
        printf("Error: unknown mode '%s'\n", mode);
        printf("Mode must be either 'encode' or 'decode'\n");
        return 1;
    }

    return 0;
}