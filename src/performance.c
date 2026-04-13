/**
 * Measures performance for this Huffman Coding program.
 * Encodes files of increasing size and records their:
 * - Input file size in bytes.
 * - Encoded file size in bytes.
 * - Estimated binary size of encoded file (encoded size / 8).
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
 * @return Decoding time in milliseconds.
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
 * Manages performance calculations for a single file.
 * Records file sizes, compression ratios and encoding time
 * to csv output file.
 * @param inputFile File path to the input file.
 * @param encodedFile File path to file where coded output is written.
 * @param decodedFile File path to file where decoded output is written.
 * @param csv Filepath to CSV file where the results are written.
 */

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
