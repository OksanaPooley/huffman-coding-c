.PHONY: all huffman tests clean

# Command line arguments format:
# Encode: ./huffman.out encode input.txt output.txt
# Decode: ./huffman.out decode input.txt output.txt
# Encode String: ./huffman.out encodestring "aaabbc"

CC = gcc   # This variable is which compiler to use, we will use the variable later by $(CC)
CFLAGS = -Wall  # this variable is command line arguments
CFILES =  src/huffman.c src/fileprocessor.c src/main.c # this variable is the list of files to compile - UPDATE THIS LINE with your files

all: huffman  #runs target huffman if nothing is passed into make

huffman: # compiles to >>>huffman.out<<<!
	$(CC) $(CFLAGS) -o huffman.out $(CFILES)  
	
tests:
	$(CC) $(CFLAGS) -o testHuffman tests/testHuffman.c src/huffman.c tests/testFileprocessor.c tests/fileprocessor.c -Isrc
	./testHuffman


clean: #this is a clean target, it removes all the .out files, called via > make clean
	rm  *.out