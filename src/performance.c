/**
 * Measures performance for this Huffman Coding program.
 * Encodes files of increasing size and records their:
 * - Input file size in bytes.
 * - Encoded file size in bytes.
 * - Estimated binary size of encoded file (encoded size / 8).
 *      This estimate arose from the fact that the encoded file is not
 *      written in binary, as it is "in the wild", but as a string representation
 *      of '0' and '1', which gives each char a weight of 8 bits, instead of 1 bit.
 * - Actual compression ratio (encoded size / input size).
 * - Estimated compression ratio (estimated bin size / input size).
 * - Encoding time in milliseconds.
 * - Decoding time in milliseconds.
 * The results are written to data/performance.csv for further
 * analysis.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "huffman.h"
#include "fileprocessor.h"

/**
 * Calculates and returns the size of a file in bytes.
 * @param filename File path to the file.
 * @return Size of the file in bytes.
 */
long getFileSize(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", filename);
        return -1;
    }
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fclose(file);
    return size;
}

/**
 * Measures the time it takes to encode a file.
 * @param inputFile File path to input file to be encoded.
 * @param encodedFile File path to file where encoded output is written.
 * @return Encoding time in milliseconds.
 */
double measureEncodeTime(char *inputFile, char *encodedFile) {
    clock_t start = clock();
    encodeFile(inputFile, encodedFile); // file is saved
    clock_t end = clock();
    return ((double) (end - start) / CLOCKS_PER_SEC) * 1000;
}

/**
 * Measures the time it takes to decode a file.
 * @param encodedFile File path to the encoded input file.
 * @param decodedFile File path to write the decoded file.
 * @return Decoding time in milliseconds.
 */
double measureDecodeTime(char *encodedFile, char *decodedFile) {
    clock_t start = clock();
    decodeFile(encodedFile, decodedFile); // file is saved
    clock_t end = clock();
    return ((double) (end - start) / CLOCKS_PER_SEC) * 1000;
}

/**
 * Calculates compression metrics from file sizes.
 * Results stored in provided output parameters (passed in
 * as pointers, function writes results into them).
 * @param inputSize Size of the input file in bytes.
 * @param encodedSize Size of the encoded file in bytes.
 * @param encodedBinarySize Output: encoded size divided by 8.
 *      The need for this calculation arises from encoded file
 *      written in bit string, but not actual binary code.
 * @param actualRatio Output: ratio of encoded size to input size.
 * @param estimatedRatio Output: ratio of estimated binary size to input size.
 */
void calculateCompressionMetrics(long inputSize, long encodedSize, long *encodedBinarySize
    , double *actualRatio, double *estimatedRatio) {
        *encodedBinarySize = encodedSize / 8;
        *actualRatio = (double)encodedSize / inputSize;
        *estimatedRatio = (double)*encodedBinarySize / inputSize;
    }

/**
 * Writes a single row of performance results to the CSV file.
 * @param csv File where the results are to be written.
 * @param inputFile File path to the original input file.
 * @param inputSize Size of the input file in bytes.
 * @param encodedSize Size of the encoded file in bytes.
 * @param encodedBinarySize Estimated size if file were written in binary.
 * @param actualRatio Actual compression ratio.
 * @param estimatedRatio Estimated compression ratio in binary.
 * @param encodeTimeMs Time it took to encode file in milliseconds.
 * @param decodeTimeMs Time it took to decode file in milliseconds.
 */
void writeCSVRow(FILE *csv, char *inputFile, long inputSize, long encodedSize
    , long encodedBinarySize, double actualRatio, double estimatedRatio
    , double encodeTimeMs, double decodeTimeMs) {
        fprintf(csv, "%s,%ld,%ld,%ld,%.2f,%.2f,%.4f,%.4f\n", inputFile
        , inputSize, encodedSize, encodedBinarySize, actualRatio
    , estimatedRatio, encodeTimeMs, decodeTimeMs);
}

/**
 * Manages performance calculations for a single file.
 * Records file sizes, compression ratios and encoding time
 * to csv output file.
 * @param inputFile File path to the input file.
 * @param encodedFile File path to file where coded output is written.
 * @param decodedFile File path to file where decoded output is written.
 * @param csv Filepath to CSV file where the results are written.
 */
void measurePerformance(char *inputFile, char *encodedFile, char *decodedFile, FILE *csv) {
    long inputSize = getFileSize(inputFile); // get input file size
    if (inputSize < 0) {
        return;
    }
    //get encoding and decoding times
    double encodeTimeMs = measureEncodeTime(inputFile, encodedFile);
    double decodeTimeMs = measureDecodeTime(encodedFile, decodedFile);

    long encodedSize = getFileSize(encodedFile);
    if (encodedSize < 0) {
        return;
    }
    //compression metrics
    long encodedBinarySize;
    double actualRatio;
    double estimatedRatio;
    calculateCompressionMetrics(inputSize, encodedSize, &encodedBinarySize, &actualRatio, &estimatedRatio);

    writeCSVRow(csv, inputFile, inputSize, encodedSize, encodedBinarySize, actualRatio, estimatedRatio, encodeTimeMs, decodeTimeMs);
    printf("Processed: %s\n", inputFile);
}

/**
 * Main. Runs performance measurements on all test files and writes
 * the results to data/performance.csv.
 */
int main() {
    FILE *csv = fopen("data/performance.csv", "w");
    if (csv == NULL ) {
        printf("Error: could not open file data/performance.csv for writing.\n");
        return 1;
    }

    fprintf(csv, "inputFile,inputSize,encodedSize,encodedBinarySize,actualRatio,estimatedRatio,encodeTimeMs,decodeTimeMs\n");

    char *files[][3] = {
        {"data/input100bytes.txt",   "data/encode100.txt",   "data/decode100.txt"},
        {"data/input500bytes.txt",   "data/encode500.txt",   "data/decode500.txt"},
        {"data/input1000bytes.txt",  "data/encode1000.txt",  "data/decode1000.txt"},
        {"data/input2000bytes.txt",  "data/encode2000.txt",  "data/decode2000.txt"},
        {"data/input3000bytes.txt",  "data/encode3000.txt",  "data/decode3000.txt"},
        {"data/input4000bytes.txt",  "data/encode4000.txt",  "data/decode4000.txt"},
        {"data/input5000bytes.txt",  "data/encode5000.txt",  "data/decode5000.txt"},
        {"data/input7500bytes.txt",  "data/encode7500.txt",  "data/decode7500.txt"},
        {"data/input10000bytes.txt", "data/encode10000.txt", "data/decode10000.txt"},
        {"data/input15000bytes.txt", "data/encode15000.txt", "data/decode15000.txt"},
        {"data/input20000bytes.txt", "data/encode20000.txt", "data/decode20000.txt"},
        {"data/input30000bytes.txt", "data/encode30000.txt", "data/decode30000.txt"},
        {"data/input40000bytes.txt", "data/encode40000.txt", "data/decode40000.txt"},
        {"data/input50000bytes.txt", "data/encode50000.txt", "data/decode50000.txt"},
    };

    int numFiles = sizeof(files) / sizeof(files[0]);
    for (int i = 0; i < numFiles; i++) {
        measurePerformance(files[i][0], files[i][1], files[i][2], csv);
    }

    fclose(csv);
    printf("Performance results written to data/performance.csv\n");
    return 0;
}