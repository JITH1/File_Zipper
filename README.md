<img width="3732" height="5192" alt="jith1-file_zipper-diagram" src="https://github.com/user-attachments/assets/575ca616-2a65-4b85-aab8-03e8230f30fc" /># 🗜️ FZIP – File Compression & Decompression

A command-line **File Compression and Decompression Utility** implemented in C using the **Huffman Coding Algorithm**. The project performs lossless compression by analyzing byte frequencies, constructing an optimized Huffman Tree, and encoding data using variable-length binary codes.

The application uses a **Min Heap, Binary Tree, Bit Manipulation, and Binary File Handling** to implement the complete compression and decompression process. A custom binary file format with a header stores the information required to reconstruct the original file.

---

## 🚀 Features

- 🗜️ Lossless file compression using Huffman Coding.
- 🔄 Decompression and reconstruction of the original file.
- 📊 Byte frequency analysis using a 256-element frequency table.
- 🌳 Dynamic Huffman Tree construction.
- ⚙️ Min Heap implementation for efficient minimum-frequency extraction.
- 🔢 Variable-length binary code generation.
- 💾 Bit-level encoding and decoding using bitwise operations.
- 📦 Custom binary file format with `FZIP` magic identifier.
- 📋 Stores original file size, unique byte count, and byte frequencies in the file header.
- 📉 Estimates the compressed file size before encoding.
- 🔍 Validates command-line arguments and input file formats.
- 🚫 Handles invalid arguments, empty files, and file access errors.
- 🎨 Colored terminal messages using ANSI escape sequences.

---

## 🛠️ Technologies & Core Concepts

### Language
- C

### Core Concepts

- Data Structures – Min Heap and Binary Tree
- Algorithms – Huffman Coding Algorithm
- Heap Operations – Insertion, Extraction and Heapify
- Tree Traversal – Recursive Traversal
- Frequency Analysis – Byte Frequency Counting
- Bit Manipulation – Bitwise AND, OR and Shift Operations
- Binary File Handling – `fopen()`, `fread()`, `fwrite()`, `fgetc()`, `fputc()`
- Dynamic Memory Allocation – `malloc()`
- Structures and Pointers
- Arrays and Enumerations
- Command-Line Argument Processing (`argc`, `argv`)
- String Handling and Validation
- Modular Programming
- Error Handling and Status Checking

### Development Tools
- GCC
- Linux
- GNU Make (optional build automation)

---

--- 

<img width="3732" height="5192" alt="jith1-file_zipper-diagram" src="https://github.com/user-attachments/assets/ea33f18d-d2ae-4bcb-8290-fa93a96ba483" />


--- 

## 🧱 Data Structures

The project uses multiple data structures to implement the Huffman Coding algorithm efficiently.

### Huffman Tree Node (`tree`)

```c
typedef struct node
{
    unsigned char ch;
    uint64_t freq;

    struct node *left;
    struct node *right;

} tree;
```

| Field | Description |
|---|---|
| `ch` | Stores the byte represented by the leaf node |
| `freq` | Frequency of the corresponding byte or subtree |
| `left` | Pointer to the left child |
| `right` | Pointer to the right child |

### Min Heap (`Mini_heap`)

```c
typedef struct heap
{
    tree **arr;
    int size;

} Mini_heap;
```

| Field | Description |
|---|---|
| `arr` | Array of pointers to Huffman Tree nodes |
| `size` | Current number of elements in the heap |

The Min Heap maintains the minimum-frequency node at its root, allowing efficient extraction during Huffman Tree construction.

### Huffman Code Table

```c
typedef struct type
{
    unsigned char Huff_code[256];
    int length;

} Huffman_code;
```

Stores the generated binary code and its corresponding length for each possible byte.

### Bit Management Structure

```c
typedef struct bit
{
    FILE *op_file;
    unsigned char buffer;
    int bit_count;
    char ext_char;

} bit_man;
```

Used for managing bit-level encoding and decoding operations.

---

## ⚙️ Working Methodology

The application is divided into two major operations: Compression and Decompression.

### 1. Compression Workflow

**1. Input Validation**

- Validate command-line arguments.
- Identify the requested operation using `-c`.
- Validate the input file extension.
- Verify file accessibility and reject empty files.

**2. Byte Frequency Analysis**

- Open the input file in binary read mode.
- Read every byte using `fgetc()`.
- Calculate the frequency of each byte.
- Store frequency information in a 256-element array.

**3. Min Heap Construction**

- Allocate Huffman Tree nodes for bytes with non-zero frequencies.
- Insert the nodes into the Min Heap.
- Maintain the heap property using `heapify_up()`.

**4. Huffman Tree Generation**

- Extract the two minimum-frequency nodes.
- Create a new parent node by combining their frequencies.
- Attach the extracted nodes as left and right children.
- Insert the parent node back into the Min Heap.
- Repeat until a single root node remains.

**5. Huffman Code Generation**

- Traverse the Huffman Tree recursively.
- Assign `0` to the left branch.
- Assign `1` to the right branch.
- Store the generated binary codes in the Huffman Code Table.

**6. Compression Size Analysis**

- Calculate the total number of encoded bits.
- Calculate the header size.
- Estimate the final compressed file size.
- Compare the estimated size with the original file size.

**7. Header Encoding**

The compressed file begins with a custom binary header containing:

| Header Field | Description |
|---|---|
| Magic Identifier | `FZIP` |
| Original Size | Total number of bytes in the original file |
| Unique Elements | Number of unique bytes |
| Symbol | Original byte value |
| Frequency | Frequency of the corresponding byte |

**8. Bit-Level Encoding**

- Read the input file again.
- Replace every byte with its corresponding Huffman code.
- Pack individual bits into an 8-bit buffer.
- Write completed bytes into `compression.bin`.
- Flush remaining bits at the end of encoding.

### 2. Decompression Workflow

**1. Header Validation**

- Open the compressed file in binary read mode.
- Read the magic identifier.
- Verify the `FZIP` signature.
- Extract the original file size and unique byte count.
- Reconstruct the byte frequency table.

**2. Frequency Validation**

- Calculate the total frequency extracted from the header.
- Compare it with the original file size.
- Reject the file if the values do not match.

**3. Huffman Tree Reconstruction**

- Create leaf nodes using the extracted frequency information.
- Insert nodes into the Min Heap.
- Reconstruct the Huffman Tree using the same algorithm used during compression.

**4. Bit-Level Decoding**

- Read compressed data byte by byte.
- Extract individual bits using bitwise shift and AND operations.
- Traverse the Huffman Tree:
  - `0` → Left child
  - `1` → Right child
- Identify the original byte when a leaf node is reached.

**5. File Reconstruction**

- Write each decoded byte into the output file.
- Continue until the original file size is reconstructed.
- Close the files after successful decompression.

---

## 🔑 Important Functions Implemented

### Min Heap Operations

| Function | Purpose |
|---|---|
| `insert_on_heap()` | Inserts a Huffman node into the Min Heap |
| `heapify_up()` | Maintains heap property after insertion |
| `extract_min()` | Extracts the minimum-frequency node |
| `heapify_down()` | Restores heap property after extraction |
| `build_heap()` | Builds a Min Heap |

### Huffman Coding

| Function | Purpose |
|---|---|
| `create_huffman_tree()` | Constructs the Huffman Tree |
| `create_huffman_code()` | Generates binary codes through recursive traversal |
| `calculate_compressed_size()` | Estimates the final compressed file size |
| `compress_input_file()` | Controls the complete compression process |

### Bit Manipulation

| Function | Purpose |
|---|---|
| `write_huffcode()` | Writes the Huffman code into the bit buffer |
| `write_bits()` | Packs individual bits into bytes |
| `flush_bits()` | Writes remaining buffered bits |
| `encode_header()` | Writes the custom binary header |

### Decompression

| Function | Purpose |
|---|---|
| `Decompress_file()` | Controls the complete decompression process |
| `decode_comp_data()` | Decodes the compressed data |
| `decode_character()` | Reconstructs an individual byte using tree traversal |
| `read_bit()` | Extracts individual bits from the compressed file |

---

## 📂 Project Structure

```text
FZIP/
│
├── main.c
├── common.h
│
├── file.c
├── file.h
│
├── Compression.c
├── comp.h
│
├── decomp.c
├── decomp.h
│
└── README.md
```

### File Description

| File | Description |
|---|---|
| `main.c` | Entry point; handles compression and decompression operations |
| `common.h` | Common structures, enumerations, macros and header declarations |
| `file.c` | Command-line argument and input file validation |
| `file.h` | File validation function declarations |
| `Compression.c` | Frequency analysis, Min Heap, Huffman Tree, encoding and header generation |
| `comp.h` | Compression-related structures and function declarations |
| `decomp.c` | Header extraction, Huffman Tree reconstruction and bit-level decoding |
| `decomp.h` | Decompression structures and function declarations |
| `README.md` | Project documentation |

---

## 💻 Usage

### Compilation

Compile the project using GCC:

```bash
gcc -Wall -Wextra main.c file.c Compression.c decomp.c -o fzip
```

### Compression

```bash
./fzip -c input.txt
```

The application generates the compressed binary file:

```text
compression.bin
```

### Decompression

```bash
./fzip -d compression.bin
```

The application prompts for the decompressed output filename.

```text
Enter the output decompressed file name:

output.txt
```

---

## 📋 Example Execution

### Compression

```text
./fzip -c input.txt

The selected operation is compression...!

Command line argument validation successful...!

Input file validation successful...!

===== BYTE FREQUENCIES =====

Input File : input.txt

Byte:  65 | Frequency: 10
Byte:  66 | Frequency: 5
Byte:  67 | Frequency: 3

#1. Frequency analysis completed.

Huffman tree creation Successful....

COMPRESSION SIZE ANALYSIS:

Original Size       : [Original Size] bytes
Header Size         : [Header Size] bytes
Encoded Data Size   : [Encoded Size] bytes
Expected Final Size : [Compressed Size] bytes

Header encoded successfully...!

The Compression for the file input.txt is completed...!
```

### Decompression

```text
./fzip -d compression.bin

The selected operation is decompression...!

Command line argument validation successful...!

Input file validation successful...!

Original size of the file is matched
to frequency of bytes extracted...!

Huffman tree creation Successful....

Enter the output decompressed file name:

output.txt

The compression.bin file decompressed successfully...!

Decompressed file name output.txt

The Decompression for the file compression.bin is completed...!
```

*Note: Sample output is illustrative. Actual frequencies and file sizes depend on the input file.*

---

## 📊 Algorithm Complexity

Let:

- `N` = Number of bytes in the input file.
- `K` = Number of unique bytes (maximum 256).

| Operation | Time Complexity |
|---|---|
| Frequency Analysis | O(N) |
| Min Heap Insertion | O(log K) |
| Min Heap Extraction | O(log K) |
| Huffman Tree Construction | O(K log K) |
| Huffman Code Generation | O(K) |
| Encoding | O(N × L) |
| Decoding | O(N × L) |

Here, `L` represents the maximum Huffman code length.

**Auxiliary Space Complexity:** O(K), excluding the input/output file storage.

---

## 🧠 Learning Outcomes

This project helped strengthen practical understanding of:

- Implementation of Min Heap and Binary Tree using C.
- Huffman Coding and lossless compression techniques.
- Recursive tree traversal and dynamic tree construction.
- Bit-level data encoding and decoding.
- Binary file handling and custom file format design.
- Dynamic memory allocation and pointer management.
- Command-line argument processing.
- Modular programming and function-based code organization.
- Algorithm complexity analysis.
- Error handling in file processing applications.

---

## 🎯 Project Objective

The primary objective of this project is to understand and implement a practical lossless file compression algorithm using C.

The project combines Data Structures, Algorithms, Binary Tree Construction, Min Heap Operations, Bit Manipulation and File Handling to develop a utility capable of compressing and reconstructing files without losing the original data.

---

## 🚧 Future Improvements

- [ ] Support user-defined compressed output filenames.
- [ ] Add compression ratio and space-saving percentage reporting.
- [ ] Improve binary header portability using a defined byte order.
- [ ] Implement additional validation for corrupted compressed files.
- [ ] Improve dynamic memory cleanup and error recovery.
- [ ] Support streaming for large files.
- [ ] Compare Huffman Coding with other compression algorithms.

---

## 👨‍💻 About Me

**Jithin P**

Electronics and Communication Engineering Graduate | Embedded Systems & Firmware

I am an Electronics and Communication Engineering graduate with skills in Embedded Systems, Firmware Development, C/C++, Data Structures & Algorithms, and Linux Internals.

I focus on building strong foundations in programming and system-level development, with an emphasis on writing efficient and reliable software.

---

## 💻 Technical Skills

- C Programming
- C++
- Data Structures & Algorithms (DSA)
- Embedded Systems
- Firmware Development
- Linux Internals

---

## 🔗 Connect With Me

<p>
  <a href="https://github.com/JITH1">
    <img src="https://img.shields.io/badge/-GitHub-181717?style=for-the-badge&logo=github&logoColor=white" alt="GitHub">
  </a>
  <a href="https://www.linkedin.com/in/jithinjith">
    <img src="https://img.shields.io/badge/-LinkedIn-0A66C2?style=for-the-badge&logo=linkedin&logoColor=white" alt="LinkedIn">
  </a>
</p>
