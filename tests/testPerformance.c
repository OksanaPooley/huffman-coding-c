/**
 * Unit Tests for Performance Measuremet.
 */

 #include <stdio.h>
 #include <stdlib.h>
 #include <string.h>
 #include "huffman.h"
 #include "fileprocessor.h"

 int passed = 0;
 int failed = 0;

/**
 * Tests that getFileSize returns the correct size 
 * for a valid file.
 */
void