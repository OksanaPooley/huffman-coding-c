/**
 * Unit Tests for File Processor.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "huffman.h"
#include "fileprocessor.h"

int passed = 0;
int failed = 0;

/**
 * Function used to compare two files byte by byte.
 * Returns 1 if the files are the same, 0 otherwise.
 * @param file1 Filepath to the first file.
 * @param file 2 Filepath to the second file.
 * @return int Return 1 if similar, 0 if not.
 */
int compareFiles (char *file1, char *file2) {
    FILE *f1 = fopen(file1, "r");
    FILE *f2 = fopen(file2, "r");
    if (f1 == NULL || f2 == NULL) {
        printf("Error: couldn not open files for comparison.\n");
        return 0;
    }
    int char1;
    int char2;
    while (1) {
        char1 = fgetc(f1);
        char2 = fgetc(f2);
        if (char1 != char2) {
            fclose(f1);
            fclose(f2);
            return 0;
        }
        if (char1 == EOF) {
            break;
        }
    }
    fclose(f1);
    fclose(f2);
    return 1;
}
/**
 * Test that encoding and then decoding a file 
 * produces output the same as the original input.
 * @param inputFile The original file to encode.
 * @param encodedFile The file to write the encoded output to.
 * @param decodedFile The file to write the decoded output to.
 */
void test_encodeDecodeRoundTrip(char *inputFile, char *encodedFile, char *decodedFile) {
    encodeFile(inputFile, encodedFile);
    decodeFile(encodedFile, decodedFile);
    if (compareFiles(inputFile, decodedFile)) {
        printf("PASS: test_encodeDecodeRoundTrip (%s)\n", inputFile);
        passed++;
    } else {
        printf("FAIL: test_encodeDecodeRoundTrip (%s)\n", inputFile);
        failed++;
    }
}

/**
 * Tests that binary encoding and then decoding a file
 * produces output identical to the original input.
 * @param inputFile The original file to encode.
 * @param encodedFile The file to write the binary encoded output to.
 * @param decodedFile The file to write the decoded output to.
 */
void test_encodeDecodeBinaryRoundTrip(char *inputFile, char *encodedFile, char *decodedFile) {
    printf("Running binary roundtrip test on %s\n", inputFile);
    encodeFileBinary(inputFile, encodedFile);
    printf("Encoding done.\n");
    decodeFileBinary(encodedFile, decodedFile);
    printf("Decoding done.\n");

    if (compareFiles(inputFile, decodedFile)) {
        printf("PASS: test_encodeDecodeBinaryRoundTrip (%s)\n", inputFile);
        passed++;
    } else {
        printf("FAIL: test_encodeDecodeBinaryRoundTrip (%s)\n", inputFile);
        failed++;
    }
}

int main() {
    printf("Running file processor tests.\n");

    char *file1 = "tests/testing_encoding.txt";
    char *file2 = "tests/testing_encoding_output.txt";
    char *file3 = "tests/decoding_testing_encoding_output.txt";
    char *file4 = "tests/input_text.txt";
    char *file5 = "tests/encoded_text.txt";
    char *file6 = "tests/decoded_text.txt";
    test_encodeDecodeRoundTrip(file1, file2, file3);
    test_encodeDecodeRoundTrip(file4, file5, file6);

    //binary tests
    char *file10 = "tests/testing_encoding.txt";
    char *file11 = "tests/temp_binary_encoded.bin";
    char *file12 = "tests/temp_binary_decoded.txt";
    test_encodeDecodeBinaryRoundTrip(file10, file11, file12);

    printf("RESULTS\n");
    printf("Passed: %d.\n", passed);
    printf("Failed: %d.\n", failed);
    printf("Total tests: %d.\n", passed + failed);

    return 0;
}