# MP3 Tag Reader and Editor

A command-line application developed in C to read and edit MP3 file metadata using the **ID3v2.3** tag format.

The application allows users to view existing MP3 tags and modify specific metadata fields through command-line arguments.

## Project Information

| Detail | Description |
|---|---|
| Project | MP3 Tag Reader and Editor |
| Language | C |
| Metadata Format | ID3v2.3 |
| Interface | Command Line |
| Operations | View and Edit |

## Features

- Display MP3 metadata.
- Edit existing metadata fields.
- Add metadata frames if they are not present.
- Validate MP3 files and command-line arguments.
- Handle ID3 tag and frame sizes.
- Preserve existing audio data during metadata editing.
- Support temporary file handling for safe updates.

## Supported Metadata

| Option | Metadata | Frame ID |
|---|---|---|
| `-t` | Title | TIT2 |
| `-a` | Artist | TPE1 |
| `-A` | Album | TALB |
| `-y` | Year | TYER |
| `-g` | Genre | TCON |
| `-c` | Comment | COMM |

## Project Structure

| File | Description |
|---|---|
| `main.c` | Main function and command-line argument handling |
| `view.c` | Reads and displays MP3 metadata |
| `view.h` | View function declarations |
| `edit.c` | Edits MP3 metadata |
| `edit.h` | Edit function declarations |
| `common.h` | Helper functions for ID3 size conversion |
| `types.h` | Structure definitions |
| `Makefile` | Compilation and cleanup commands |

## Compilation

Compile the project using:

```bash
make
```

To remove generated files:

```bash
make clean
```

## Usage

### 1. Display Help

```bash
./a.out -h
```

### 2. View MP3 Details

```bash
./a.out -v sample.mp3
```

### 3. Edit MP3 Details

```bash
./a.out -e sample.mp3 -t "New Song Title"
```

Other supported options:

- `-a` – Edit Artist
- `-A` – Edit Album
- `-y` – Edit Year
- `-g` – Edit Genre
- `-c` – Edit Comment

## Concepts Used

- C Programming
- Structures and Pointers
- File Handling
- Command-Line Arguments
- Binary File Processing
- Bitwise Operations
- Endianness
- Dynamic Memory Allocation
- ID3v2.3 Frame Handling

## Learning Outcomes

Through this project, I gained practical experience in binary file processing, metadata handling, file operations and modifying structured data using C programming.

---

**Developed by:** Harshitha Bharadwaj V  
**Branch:** Electronics and Communication Engineering
