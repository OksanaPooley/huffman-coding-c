/**
 * Main entry point for the Huffman Coding program.
 * Takes commands:
 * ./huffman.out encode input.txt output.txt
 * ./huffman.out decode input.txt output.txt
 * ./huffman.out encodestring "aaabbc"
 * ./huffman.out encodebinary input.txt output.bin
 * ./huffman.out decodebinary input.bin output.txt
 * ./huffman.out performance data/batch1.txt data/performance.csv
 * STRETCH GOAL ./huffman.out decodestring "0010011". This requires keeping record of the 
 * code table to decode the bit string into original text. Need to come up with ways to transport
 * it with string.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "huffman.h"
#include "fileprocessor.h"
#include "performance.h"

/**
 * Print usage help message in case of error.
 */
void printUsage() {
    printf("Usage: ./huffman.out encode input.txt output.txt\n");
    printf("       ./huffman.out decode input.txt output.txt\n");
    printf("       ./huffman.out encodebinary input.txt encodedoutput.bin\n");
    printf("       ./huffman.out decodebinary encodedinput.bin output.txt\n");
    printf("       ./huffman.out encodestring \"aaabbc\"\n");
    printf("       ./huffman.out performance data/batch1.txt data/performance.csv\n");
}

/**
 * Main function. Reads command line arguments and
 * calls the appropriate encode or decode function.
 * @param argc The number of command line arguments.
 * @param argv The array of command line arguments.
 * @return 0 if successful, 1 if an error occurred.
 */
int main(int argc, char *argv[]) {

    /* Check that the correct number of arguments were passed.
     * We expect 4 arguments in case of working with files:
     * 1. the program name (./huffman.out)
     * 2. the mode (encode or decode; encodebinary or decodebinary)
     * 3. the input file name
     * 4. the output file name
     * We expect 3 arguments when working with strings.
     * 1. the program name (./huffman.out)
     * 2. the mode (encodestring)
     * 3. the input string ("cats")
     */
    if (argc < 2) {
        printUsage();
        return 1;
    }

    /* Store the arguments in named variables for clarity */
    char *mode      = argv[1];

    /* Call the appropriate function based on the mode */
    if (strcmp(mode, "encode") == 0 && argc == 4) {
        printf("Encoding %s to %s\n", argv[2], argv[3]);
        encodeFile(argv[2], argv[3]);
    } else if (strcmp(mode, "decode") == 0 && argc == 4) {
        printf("Decoding %s to %s\n", argv[2], argv[3]);
        decodeFile(argv[2], argv[3]);
    } else if (strcmp(mode, "encodestring") == 0 && argc == 3) {
        char *encoded = encodeString(argv[2]);
        printf("Encoded: %s\n", encoded);
        free(encoded);
    } else if (strcmp(mode, "encodebinary") == 0 && argc == 4) {
        printf("Binary encoding %s to %s\n", argv[2], argv[3]);
        encodeFileBinary(argv[2], argv[3]);
    } else if (strcmp(mode, "decodebinary") == 0 && argc == 4) {
        printf("Binary decoding %s to %s\n", argv[2], argv[3]);
        decodeFileBinary(argv[2], argv[3]);
    } else if (strcmp(mode, "performance") == 0 && argc == 4) {
        runPerformance(argv[2], argv[3]);
    } else {
        printUsage();
        return 1;
    }

    return 0;
}