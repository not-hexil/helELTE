# RLE Compression

## Task Description
The task is to create a command-line C program that can compress text files of arbitrary length using the RLE (Run-Length Encoding) algorithm, save the result into a text-based archive protected by a checksum, read it back intact, and produce statistics. The program must detect if the archive file has been modified by hand!

## Task Details
* Course Name: Imperative Programming
* Course Language: C
* Task Type: Mandatory Homework
* Platform: Canvas
* Submission Type: Zipped Solution
* Academic Year 2026/27/1

---

## Mandatory Data Structure
The following structures must be used in the program. Using fixed-size arrays anywhere in the project is **forbidden**; all data growth must be handled dynamically!

```c
typedef struct RleBlock {
    char character;          // The repeated character
    int count;               // How many times it repeats consecutively
} RleBlock;

typedef struct CompressedData {
    int block_count;        // The current size of the dynamic array
    unsigned int checksum;  // The checksum protecting data integrity
    RleBlock* blocks;       // Dynamically allocated array of blocks
} CompressedData;
```

---

## Key Requirementss:

1. Dynamic File Reading
2. Compression and Dynamic Array Handling
3. Data Integrity and File Handling
4. Decompression with Pointer Arithmetic
5. Main and Statistics

### Checksum Calculation and Test
The initial value of the checksum `cs` is fixed at `0`. For each `RleBlock` element processed, the following operations are performed:
  * `cs = cs * 31;` (to ensure position dependence)
  * `cs = cs + (unsigned int)p->character + (unsigned int)p->count;`
  * `cs = cs % 1000000007;` (to prevent overflow and to keep a fixed range)

If the input text is the string `AAAAABBBCC`, 3 blocks are produced after compression (`A:5`, `B:3`, `C:2`).
The correct mathematical algorithm yields the following intermediate results:
1. **Block 1 ('A', 5):** `cs = (0 * 31) + 65 + 5 = 70`; `70 % 1000000007 = 70`
2. **Block 2 ('B', 3):** `cs = (70 * 31) + 66 + 3 = 2239`; `2239 % 1000000007 = 2239`
3. **Block 3 ('C', 2):** `cs = (2239 * 31) + 67 + 2 = 69478`; `69478 % 1000000007 = 69478`

The first line of a correctly generated `<original_filename>.archive` file must look exactly like this: `HEADER: 3;CS:69478`


### Archive Details
The file format must be text-based:
    *   First line (Header): `HEADER: <number_of_blocks>;CS:<calculated_checksum>`
    *   Further lines: `<ascii_code_of_character>;<count>` (Characters must be saved as ASCII codes so that spaces or newlines do not break the structure of the text file).
*   **Loading and Validation:** When reading, the program must recalculate the checksum from the blocks read. If the calculated value does not match the one in the file header, the program must **report a critical error (manual modification detected), free the memory, and refuse to decompress!**

### Constraints
*   Readable, clear source code!
*   Avoid using global variables!
*   Split source code into multiple files!
*   Watch out for memory leaks!
*   The source must compile without warnings using the following flags: -W -Wall -Wextra -pedantic
*   The program must communicate with the user! It should report if it received incorrect or insufficient input!

---
