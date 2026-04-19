.PHONY: all huffman tests clean

# Command line arguments format:
# Encode: ./huffman.out encode input.txt output.txt
# Decode: ./huffman.out decode input.txt output.txt
# Encode String: ./huffman.out encodestring "aaabbc"
# Encode into binary: ./huffman.out encodebinary input.txt output.bin
# Decode from binary: ./huffman.out decodebinary input.bin output.txt
# Process batch of files, record results in .csv: ./huffman.out performance data/batch1.txt data/performance.csv

CC = gcc   # This variable is which compiler to use
CFLAGS = -Wall  # this variable is command line arguments
CFILES = src/huffman.c src/fileprocessor.c src/performance.c src/main.c # this variable is the list of files to compile - UPDATE THIS LINE with your files

all: huffman  #runs target huffman if nothing is passed into make

huffman: # compiles to >>>huffman.out<<<!
	$(CC) $(CFLAGS) -o huffman.out $(CFILES)  

tests:
	$(CC) $(CFLAGS) -o testHuffman tests/testHuffman.c src/huffman.c -Isrc
	./testHuffman

testfileprocessor:
	$(CC) $(CFLAGS) -o testFileprocessor tests/testFileprocessor.c src/huffman.c src/fileprocessor.c -Isrc
	./testFileprocessor

testperformance:
	$(CC) $(CFLAGS) -o testPerformance tests/testPerformance.c src/huffman.c src/fileprocessor.c src/performance.c -Isrc
	./testPerformance

clean: #this is a clean target, it removes all the .out files, called via > make clean
	rm  *.out