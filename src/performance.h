/**
 * Header file for performance.c
 */
#ifndef PERFORMANCE_H
#define PERFORMANCE_H

#include <stdio.h>

long getFileSize(char *filename);
void calculateCompressionMetrics(long inputSize, long encodedTextSize, long encodedBinarySize,
    double *textEncodedRatio, double *binaryEncodedRatio);
void writeCSVRow(FILE *csv, char *inputFile, long inputSize,
    long encodedTextSize, long encodedBinarySize,
    double textEncodedRatio, double binaryEncodedRatio,
    double textEncodeTimeMs, double textDecodeTimeMs,
    double binaryEncodeTimeMs, double binaryDecodeTimeMs);
void runPerformance(char *configFile, char *csvFile);

#endif