#.PHONY: all huffman tests clean

CC = gcc   # This variable is which compiler to use, we will use the variable later by $(CC)
CFLAGS = -Wall  # this variable is command line arguments
CFILES =  src/huffman.c src/main.c # this variable is the list of files to compile - UPDATE THIS LINE with your files

all: huffman  #runs target huffman if nothing is passed into make

huffman: # compiles to >>>huffman.out<<<!
	$(CC) $(CFLAGS) -o huffman.out $(CFILES)  
	
tests:
	$(CC) $(CFLAGS) -o testHuffman tests/testHuffman.c src/huffman.c -Isrc
	./testHuffman


clean: #this is a clean target, it removes all the .out files, called via > make clean
	rm  *.out