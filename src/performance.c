/**
 * Measures performance for this Huffman Coding program.
 * Encodes files of increasing size and records their:
 * - Input file size in bytes.
 * - Encoded in text file size in bytes.
 * - Encoded in binary file size in bytes.
 * - Text compression ratio (encoded text size / input size).
 * - Binary compression ratio (encoded bin size / input size).
 * - Text encoding time in milliseconds.
 * - Text decoding time in milliseconds.
 * - Binary encoding time in milliseconds.
 * - Binary decoding time in milliseconds.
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
    FILE *file = fopen(filename, "rb");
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
 * Accepts a function pointer so that it can measure both
 * encodeFile and encodeFileBinary.
 * @param inputFile File path to input file to be encoded.
 * @param encodedFile File path to file where encoded output is written.
 * @param encodeFn Function pointer to the encode function to use.
 * @return Encoding time in milliseconds.
 */
double measureEncodeTime(char *inputFile, char *encodedFile, void (*encodeFn)(char*, char*)) {
    clock_t start = clock();
    encodeFn(inputFile, encodedFile); // file is saved
    clock_t end = clock();
    return ((double) (end - start) / CLOCKS_PER_SEC) * 1000;
}

/**
 * Measures the time it takes to decode a file.
 * Accepts a function pointer so that it can measure both
 * decodeFile and decodeFileBinary.
 * @param encodedFile File path to the encoded input file.
 * @param decodedFile File path to write the decoded file.
 * @param decodeFn Function pointer to the decode function to use.
 * @return Decoding time in milliseconds.
 */
double measureDecodeTime(char *encodedFile, char *decodedFile, void (*decodeFn)(char*, char*)) {
    clock_t start = clock();
    decodeFn(encodedFile, decodedFile); // file is saved
    clock_t end = clock();
    return ((double) (end - start) / CLOCKS_PER_SEC) * 1000;
}

/**
 * Calculates compression metrics from file sizes.
 * Results stored in provided output parameters (passed in
 * as pointers, function writes results into them).
 * @param inputSize Size of the input file in bytes.
 * @param encodedTextSize Size of the encoded file in bytes.
 * @param encodedBinarySize Size of the binary-encoded file in bytes.
 * @param textEncodedRatio Output: ratio of text-encoded size to input size.
 * @param binaryEncodedRatio Output: ratio of binary-encoded size to input size.
 */
void calculateCompressionMetrics(long inputSize, long encodedTextSize, long encodedBinarySize
    , double *textEncodedRatio, double *binaryEncodedRatio) {
        *textEncodedRatio = (double)encodedTextSize / inputSize;
        *binaryEncodedRatio = (double)encodedBinarySize / inputSize;
    }

/**
 * Writes a single row of performance results to the CSV file.
 * @param csv File where the results are to be written.
 * @param inputFile File path to the original input file.
 * @param inputSize Size of the input file in bytes.
 * @param encodedTextSize Size of the text-encoded file in bytes.
 * @param encodedBinarySize Size of the binary-encoded file in bytes.
 * @param textEncodedRatio Compression ratio of text encoded file.
 * @param binaryEncodedRatio Compression ratio of binary encoded file.
 * @param textEncodeTimeMs Time it took to text encode file in milliseconds.
 * @param textDecodeTimeMs Time it took to text decode file in milliseconds.
 * @param binaryEncodeTimeMs Time it took to binary encode file in milliseconds.
 * @param binaryDecodeTimeMs Time it took to binary decode file in milliseconds.
 */
void writeCSVRow(FILE *csv, char *inputFile, long inputSize,
    long encodedTextSize, long encodedBinarySize,
    double textEncodedRatio, double binaryEncodedRatio,
    double textEncodeTimeMs, double textDecodeTimeMs,
    double binaryEncodeTimeMs, double binaryDecodeTimeMs) {
        fprintf(csv, "%s,%ld,%ld,%ld,%.2f,%.2f,%.4f,%.4f,%.4f,%.4f\n",
            inputFile, inputSize, encodedTextSize, encodedBinarySize,
            textEncodedRatio, binaryEncodedRatio,
            textEncodeTimeMs, textDecodeTimeMs,
            binaryEncodeTimeMs, binaryDecodeTimeMs);
}

/**
 * Manages performance calculations for a single file.
 * Records file sizes, compression ratios and encoding time
 * for both .txt and .bin files to a .csv output file.
 * @param inputFile File path to the input file.
 * @param encodedTextFile File path to text file where coded output is written.
 * @param encodedBinaryFile File path to .bin file where binary encoded output is written.
 * @param decodedTextFile File path to text file where decoded output is written.
 * @param decodedBinaryFile File path to binary file where decoded is written.
 * @param csv CSV file where the results are written.
 */
void measurePerformance(char *inputFile, char *encodedTextFile, char *decodedTextFile
    , char *encodedBinaryFile, char *decodedBinaryFile, FILE *csv) {
    long inputSize = getFileSize(inputFile); // get input file size
    if (inputSize < 0) {
        return;
    }
    // get encoding and decoding times - to .txt encoding
    double textEncodeTimeMs = measureEncodeTime(inputFile, encodedTextFile, encodeFile);
    double textDecodeTimeMs = measureDecodeTime(encodedTextFile, decodedTextFile, decodeFile);

    // get encoding and decoding times - binary encoding
    double binaryEncodeTimeMs = measureEncodeTime(inputFile, encodedBinaryFile, encodeFileBinary);
    double binaryDecodeTimeMs = measureDecodeTime(encodedBinaryFile, decodedBinaryFile, decodeFileBinary);
    
    // get encoded file sizes
    long encodedTextSize = getFileSize(encodedTextFile);
    if (encodedTextSize < 0) {
        return;
    }
    long encodedBinarySize = getFileSize(encodedBinaryFile);
    if (encodedBinarySize < 0) {
        return;
    }
    //compression metrics
    double textEncodedRatio;
    double binaryEncodedRatio;
    calculateCompressionMetrics(inputSize, encodedTextSize, encodedBinarySize, &textEncodedRatio, &binaryEncodedRatio);

    writeCSVRow(csv, inputFile, inputSize, encodedTextSize, encodedBinarySize,
        textEncodedRatio, binaryEncodedRatio,
        textEncodeTimeMs, textDecodeTimeMs,
        binaryEncodeTimeMs, binaryDecodeTimeMs);

    printf("Processed: %s\n", inputFile);

}

/**
 * Runs performance measurements on all files listed in the
 * config file and writes results to the output CSV file.
 * config file contains file names to be processed in the following order:
 * inputFile encodedTextFile decodedTextFile encodedBinaryFile decodedBinaryFile
 * @param configFile Path to config file listing file triplets.
 * @param csvFile Path to output CSV file.
 */
void runPerformance(char *configFile, char *csvFile) {
    FILE *config = fopen(configFile, "r");
    if (config == NULL) {
        printf("Error: could not open config file '%s'\n", configFile);
        return;
    }

    FILE *csv = fopen(csvFile, "w");
    if (csv == NULL) {
        printf("Error: could not open output file '%s'\n", csvFile);
        fclose(config);
        return;
    }

    fprintf(csv, "filename,input_size_bytes,encoded_text_size_bytes,encoded_binary_size_bytes,text_compression_ratio,binary_compression_ratio,text_encode_time_ms,text_decode_time_ms,binary_encode_time_ms,binary_decode_time_ms\n");

    char inputFile[256], encodedTextFile[256], decodedTextFile[256];
    char encodedBinaryFile[256], decodedBinaryFile[256];
    while (fscanf(config, "%s %s %s %s %s",
        inputFile, encodedTextFile, decodedTextFile,
        encodedBinaryFile, decodedBinaryFile) == 5) {
        measurePerformance(inputFile, encodedTextFile, decodedTextFile,
            encodedBinaryFile, decodedBinaryFile, csv);
    }

    fclose(config);
    fclose(csv);
    printf("Performance results written to '%s'\n", csvFile);
}