/**
 * Unit Tests for Performance Measuremet.
 */

 #include <stdio.h>
 #include <stdlib.h>
 #include <string.h>
 #include "huffman.h"
 #include "fileprocessor.h"
 #include "performance.h"

 int passed = 0;
 int failed = 0;

/**
 * Tests that getFileSize returns the correct size 
 * for a valid file.
 */
void test_getFileSize_validFile() {
    FILE *f = fopen("data/temp_size_test.txt", "w");
    fprintf(f, "hello");
    fclose(f);
    long size = getFileSize("data/temp_size_test.txt");
    if (size == 5) {
        printf("PASS: test_getFileSize_validFile\n");
        passed++;
    } else {
        printf("FAIL: test_getFileSize_validFile\n");
        failed++;
    }
}

/**
 * Tests that getFileSize returns -1 for a file
 * that does not exist.
 */
void test_getFileSize_invalidFile() {
    long size = getFileSize("data/nonexistent_file.txt");
    if (size == -1) {
        printf("PASS: test_getFileSize_invalidFile\n");
        passed++;
    } else {
        printf("FAIL: test_getFileSize_invalidFile\n");
        failed++;
    }
}

/**
 * Tests that calculateCompressionMetrics produces
 * correct ratios for known input and encoded sizes.
 * inputSize = 1000, encodedTextSize = 4000, encodedBinarySize = 500
 * Expected: textEncodedRatio = 4.0, binaryEncodedRatio = 0.5
 */
void test_calculateCompressionMetrics() {
    double textEncodedRatio;
    double binaryEncodedRatio;
    calculateCompressionMetrics(1000, 4000, 500, &textEncodedRatio, &binaryEncodedRatio);
    if (textEncodedRatio == 4.0 && binaryEncodedRatio == 0.5) {
        printf("PASS: test_calculateCompressionMetrics\n");
        passed++;
    } else {
        printf("FAIL: test_calculateCompressionMetrics\n");
        failed++;
    }
}

/**
 * Tests that writeCSVRow writes columns in the correct
 * order to the CSV file. Writes a row with known values,
 * reads it back and checks the format and order.
 */
void test_writeCSVRow() {
    FILE *csv = fopen("data/temp_csv_test.csv", "w");
    long inputSize = 1000;
    long encodedTextSize = 4000;
    long encodedBinarySize = 500;
    double textEncodedRatio = 4.00;
    double binaryEncodedRatio = 0.50;
    double textEncodeTimeMs = 1.2345;
    double textDecodeTimeMs = 0.5678;
    double binaryEncodeTimeMs = 0.9999;
    double binaryDecodeTimeMs = 0.4444;

    writeCSVRow(csv, "data/input100bytes.txt", inputSize, encodedTextSize, encodedBinarySize,
        textEncodedRatio, binaryEncodedRatio,
        textEncodeTimeMs, textDecodeTimeMs,
        binaryEncodeTimeMs, binaryDecodeTimeMs);
    fclose(csv);

    FILE *f = fopen("data/temp_csv_test.csv", "r");
    char line[512];
    fgets(line, sizeof(line), f);
    fclose(f);

    char expected[] = "data/input100bytes.txt,1000,4000,500,4.00,0.50,1.2345,0.5678,0.9999,0.4444\n";
    if (strcmp(line, expected) == 0) {
        printf("PASS: test_writeCSVRow\n");
        passed++;
    } else {
        printf("FAIL: test_writeCSVRow\n");
        failed++;
    }
}

/**
 * Main. Runs all performance tests and prints
 * a summary of the outcome.
 */
int main() {
    printf("Running performance tests.\n");

    test_getFileSize_validFile();
    test_getFileSize_invalidFile();
    test_calculateCompressionMetrics();
    test_writeCSVRow();

    printf("RESULTS\n");
    printf("Passed: %d.\n", passed);
    printf("Failed: %d.\n", failed);
    printf("Total tests: %d.\n", passed + failed);

    return 0;
}