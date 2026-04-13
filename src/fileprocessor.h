/**
 * File processor for Huffman Coding Algorithm.
 * Handles reading and writing of files for encoding and decoding.
 */

#ifndef FILEPROCESSOR_H
#define FILEPROCESSOR_H
#include <stdio.h>

void encodeFile(char *inputFile, char *outputFile);
void decodeFile(char *inputFile, char *outputFile);
void encodeFileBinary(char *inputFile, char *outputFile);
void decodeFileBinary(char *inputFile, char *outputFile);

#endif //FILEPROCESSOR_H