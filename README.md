# CRYPT — File Encryption and Decryption in C

CRYPT is a command-line program written in C that encrypts and decrypts files using the **XOR operation**. It was developed as a learning project to practise C programming, file handling, command-line arguments, and splitting a program into multiple source and header files.

The program supports two operations:

- `-e` — encrypt a file
- `-d` — decrypt a file

A numeric key between `0` and `255` is required for both operations.

> **Learning project only:** This program uses a simple XOR operation. It is not secure encryption and must not be used to protect sensitive or important data.

## Contents

- [Features](#features)
- [How It Works](#how-it-works)
- [Project Structure](#project-structure)
- [Requirements](#requirements)
- [Build](#build)
- [Usage](#usage)
- [Program Messages](#program-messages)
- [Testing](#testing)
- [Limitations](#limitations)

## Features

- Encrypts and decrypts files using XOR.
- Supports files opened in binary mode.
- Uses the same key for encryption and decryption.
- Adds markers to identify files encrypted by this program.
- Checks for an already-encrypted file before encrypting it.
- Checks the key and encrypted-file marker before decryption.
- Uses `enum` values to represent operations and function results.
- Separates the program into `main.c`, `crypt.c`, and `crypt.h`.

## How It Works

### XOR operation

Each byte in the file is XORed with the numeric key:

```text
Encrypted byte = Original byte ^ Key
Original byte  = Encrypted byte ^ Key
```

Applying XOR with the same key a second time restores the original byte.

### Encryption

1. Open the selected file in read and write binary mode.
2. Validate that the key is a number from `0` to `255`.
3. Check whether the file already ends with the `CRYPTV1` marker.
4. Append the `LUFFY` marker.
5. XOR the file contents, including the `LUFFY` marker, with the key.
6. Append the `CRYPTV1` marker to identify the encrypted file.

### Decryption

1. Open the selected file in read and write binary mode.
2. Validate the key and check that the file is large enough.
3. Check whether the file ends with the `CRYPTV1` marker.
4. Read the encrypted `LUFFY` marker and XOR it with the entered key.
5. If the marker matches, XOR the original file contents to restore them.
6. Remove the two markers added during encryption.

### Encryption flow

```mermaid
flowchart TD
    A([Start]) --> B[Open file]
    B --> C{File opened?}
    C -- No --> X[Return file error]
    C -- Yes --> D[Validate key]
    D --> E{Key valid?}
    E -- No --> Y[Return invalid key]
    E -- Yes --> F[Check CRYPTV1 marker]
    F --> G{Already encrypted?}
    G -- Yes --> Z[Return already encrypted]
    G -- No --> H[Append LUFFY marker]
    H --> I[XOR file contents with key]
    I --> J[Append CRYPTV1 marker]
    J --> K[Close file]
    K --> L([Success])
```

### Decryption flow

```mermaid
flowchart TD
    A([Start]) --> B[Open file]
    B --> C{File opened?}
    C -- No --> X[Return file error]
    C -- Yes --> D[Validate key and file size]
    D --> E{Valid?}
    E -- No --> Y[Return error]
    E -- Yes --> F[Check CRYPTV1 marker]
    F --> G{Marker found?}
    G -- No --> Z[Return not encrypted]
    G -- Yes --> H[Read encrypted LUFFY marker]
    H --> I[XOR marker with key]
    I --> J{Marker matches?}
    J -- No --> W[Return wrong key]
    J -- Yes --> K[XOR file contents with key]
    K --> L[Remove both markers]
    L --> M[Close file]
    M --> N([Success])
```

## Project Structure

```text
CRYPT/
├── main.c                  # Handles command-line input and output messages
├── crypt.c                 # Contains encryption and decryption logic
├── crypt.h                 # Function declarations and CryptStatus enum
├── Makefile                # Builds and cleans the program
├── .gitignore              # Files excluded from version control
├── examples/
│   ├── sample.txt           # Sample text file
│   └── sample.c             # Sample C source file
└── tests/
    └── test_roundtrip.sh   # Checks whether encryption and decryption restore a file
```

## Requirements

- GCC compiler
- GNU Make
- A Unix-like environment such as Linux, WSL, or macOS

The program uses the POSIX `truncate()` function, so the current implementation is intended for Unix-like environments.

## Build

Clone the repository and move into the project directory:

```bash
git clone <repository-url>
cd CRYPT
```

Compile the program using Make:

```bash
make
```

This creates an executable named `crypt` in the project directory.

To remove the executable:

```bash
make clean
```

You can also compile without Make:

```bash
gcc -Wall -Wextra -std=c99 main.c crypt.c -o crypt
```

## Usage

The command format is:

```bash
./crypt <operation> <filename> <key>
```

| Argument | Description |
|---|---|
| `operation` | `-e` to encrypt or `-d` to decrypt |
| `filename` | Path of the file to process |
| `key` | Whole number from `0` to `255` |

### Encrypt a file

```bash
./crypt -e examples/sample.txt 42
```

### Decrypt the file

Use the **same key** that was used during encryption:

```bash
./crypt -d examples/sample.txt 42
```

Encryption and decryption modify the selected file directly. Keep a backup if you need to preserve the original.

## Program Messages

| Message | Meaning |
|---|---|
| `Encrypted successfully` | File encryption completed. |
| `Decrypted successfully` | File decryption completed. |
| `File error` | The file could not be opened or an operation on it failed. |
| `Invalid Key. Use a number from 0 to 255.` | The key is missing, invalid, or outside the allowed range. |
| `File is already encrypted.` | The file already has the encryption marker. |
| `Invalid File` | The file is too small or does not contain the expected data. |
| `File is not encrypted.` | The `CRYPTV1` marker was not found. |
| `Wrong Key.` | The key did not produce the expected marker. |
| `Invalid Command` | The operation is not `-e` or `-d`. |

## Testing

Build the program first:

```bash
make
```

Run the round-trip test:

```bash
sh tests/test_roundtrip.sh
```

The test copies `examples/sample.txt` to a temporary file, encrypts and decrypts that copy using the same key, and compares it with the original. A successful run prints:

```text
Encrypted successfully
Decrypted successfully
Test passed.
```

## Limitations

- XOR with a small numeric key is not cryptographically secure.
- The program modifies the input file directly; it does not create a separate output file.
- The same key must be used for encryption and decryption.
- The current implementation uses the POSIX `truncate()` function and is intended for Unix-like environments.
- Keep backups of files before testing the program.

---

**CRYPT** — A C programming project focused on file handling, XOR operations, command-line arguments, and modular programming.
