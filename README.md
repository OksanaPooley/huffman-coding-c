
# Huffman Coding in C

A from-scratch implementation of the Huffman coding algorithm in C with a custom bit-packed binary file format, a benchmarking harness, and an accompanying research paper covering a proof of optimality and an empirical analysis of performance.

On English-like text, binary encoding shrinks files to **about 54% of their original size**, and every file decodes back to a byte-for-byte match with the original.

📄 **[Read the full research paper →](research_paper.md)**
---

## Features

- **Huffman tree construction** using a hand-written binary min-heap priority queue, following the CLRS algorithm
- **Binary compression** with a compact, self-describing `.bin` format (code table + bit-packed data)
- **Human-readable encoding** that writes codes as `0`/`1` text, useful for inspecting and debugging the output
- **Two-pass file processing**: frequencies are counted on the first pass and data is encoded on the second, so the input is never fully loaded into memory
- **Performance harness** that runs batches of files and records sizes, compression ratios, and encode/decode times to CSV
- **Unit tests** for the core algorithm, file I/O, and performance modules

## Quick start

Requires `gcc` and `make`.

```bash
git clone https://github.com/OksanaPooley/huffman-coding-c.git
cd huffman-coding-c
make
```

Compress and decompress a file:

```bash
./huffman.out encodebinary data/data_samples/21input500000bytes.txt out.bin
./huffman.out decodebinary out.bin restored.txt
```

Encode a string and see the bit sequence:

```bash
$ ./huffman.out encodestring "abracadabra"
Encoded: 01011001110011110101100
```

## Usage

| Command | Description |
|---|---|
| `./huffman.out encodebinary <input> <output.bin>` | Compress a file to the binary format |
| `./huffman.out decodebinary <input.bin> <output>` | Decompress a binary file |
| `./huffman.out encode <input> <output.txt>` | Encode to a readable text file of `0`s and `1`s |
| `./huffman.out decode <input.txt> <output>` | Decode a readable text-encoded file |
| `./huffman.out encodestring "<text>"` | Print the Huffman bit string for a short string |
| `./huffman.out performance <config> <results.csv>` | Benchmark a batch of files and write results to CSV |

For the `performance` command, each line of the config file lists five paths: the input file, then the text-encoded, text-decoded, binary-encoded, and binary-decoded output files. See `data/003configFile100to500k.txt` for an example.

## How it works

1. **Count frequencies.** Read the input once and tally how often each of the 256 possible byte values appears.
2. **Build the tree.** Insert a leaf node for each byte that appears into a min-heap. Repeatedly remove the two lowest-frequency nodes, join them under a new parent whose frequency is their sum, and insert the parent back. The last node left is the root.
3. **Generate codes.** Walk the tree from the root, appending `0` for each left branch and `1` for each right branch. Frequent bytes end up near the root and get short codes. Because every byte sits at a leaf, no code is a prefix of another, so decoding is never ambiguous.
4. **Encode.** Read the input a second time and replace each byte with its code.
5. **Decode.** Rebuild the tree from the stored code table, then read the bits one at a time, stepping left or right until reaching a leaf, which gives the next byte.
### Binary file format

```
┌──────────────────────── code table (one entry per unique byte) ───────────────────────┐
│ [1 byte: symbol] [1 byte: code length in bits] [code bits, packed and zero-padded]   │
└────────────────────────────────────────────────────────────────────────────────────────┘
[1 byte: 255] [1 byte: 0]          ← end-of-table marker (a real code is never length 0)
[1 byte: valid bits in last byte]  ← lets the decoder ignore padding at the end
[packed encoded data ...]
```

## Results

Benchmarked on 21 Lorem Ipsum text files from 100 bytes to 500 KB. Compression ratio is encoded size ÷ original size, so lower is better.

| Input size | Binary encoded | Compression ratio | Encode time | Decode time |
|---:|---:|---:|---:|---:|
| 102 B | 133 B | 1.30 | 0.69 ms | 0.68 ms |
| 1,001 B | 642 B | 0.64 | 0.89 ms | 1.33 ms |
| 10,034 B | 5,502 B | 0.55 | 3.14 ms | 2.49 ms |
| 100,676 B | 54,193 B | 0.54 | 22.2 ms | 15.8 ms |
| 503,380 B | 270,362 B | 0.54 | 105.1 ms | 81.5 ms |

![Compression ratio: text vs. binary encoding](report_graphics/03.compression_ratio_txtvsbin_compchart.png)

Some takeaways:

- **The ratio settles at 0.54 once files reach about 5 KB.** Below that, the stored code table is a large share of the output, and the 100-byte file actually grows (ratio 1.30).
- **Encode and decode times grow roughly linearly with file size**, as expected for the algorithm.
- **The readable text format makes files about 4.3× larger**, because each bit is stored as a full `'0'` or `'1'` character. It is useful for seeing the codes, but real compression requires packing bits into bytes.

![Encoding and decoding time vs. file size](report_graphics/EncodingDecodingAllData.png)

The [research paper](PAPER.md) covers the full dataset, trendline fitting, and analysis of small vs. large inputs.

## Running the tests

```bash
make tests              # Huffman core: heap, tree, code generation, encode/decode
make testfileprocessor  # File encode/decode round trips (text and binary)
make testperformance    # Benchmark harness and CSV output
```

## Project structure

```
src/
  huffman.c / .h         Node and min-heap structures, tree building, code generation
  fileprocessor.c / .h   File encoding/decoding in text and binary formats
  performance.c / .h     Batch benchmarking and CSV export
  main.c                 Command-line entry point
tests/                   Unit tests and test fixtures
data/data_samples/       Input files used for benchmarking
report_graphics/         Charts used in the README and paper
PAPER.md                 Full research paper
```

## Research paper

This project began as a research paper for an algorithms course (Spring 2026). The [paper](PAPER.md) includes:

- The history of Huffman coding and its use in JPEG, PNG, and DEFLATE (ZIP/gzip)
- Time and space complexity analysis
- A proof by induction that Huffman coding produces an optimal prefix code
- An empirical analysis of compression ratios and run times across three data batches
- A walkthrough of the implementation

## Author

**Oksana Pooley** · [GitHub](https://github.com/OksanaPooley)
