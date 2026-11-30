# 🎵 MP3 Tag Reader & Editor

## 📌 Project Overview

MP3 Tag Reader & Editor is a command-line application developed using C programming to read, display, and modify metadata information stored in MP3 audio files.

The project works with **ID3v2.3 tags** and allows users to view and edit song information such as title, artist, album, year, composer, genre, and comments.

It uses file handling and command-line arguments to perform metadata operations directly on MP3 files.

## ✨ Features

- 📖 **View MP3 Tags** – Reads and displays metadata information from MP3 files.
- ✏️ **Edit Song Title** – Modifies the title of an MP3 file.
- 🎤 **Edit Artist** – Updates the artist name.
- 💿 **Edit Album** – Modifies the album name.
- 📅 **Edit Year** – Updates the song release year.
- 🎼 **Edit Composer** – Changes the composer name.
- 🎧 **Edit Genre** – Updates the music genre.
- 💬 **Edit Comments** – Modifies the comment metadata.
- ✅ **File Validation** – Checks file existence, MP3 extension, and ID3 tag version.
- 🛠️ **Command-Line Interface** – Supports viewing and editing through command-line arguments.

## 🛠️ Technologies & Concepts Used

- C Programming
- File Handling
- Structures and Pointers
- Dynamic Memory Concepts
- Command-Line Arguments
- String Manipulation
- Binary File Operations
- ID3v2.3 Metadata Format

## 📂 Project Structure

```text
MP3-TAG-READER/
│
├── main.c              # Main function and command-line handling
├── view.c              # Reads and displays MP3 metadata
├── edit.c              # Modifies MP3 tag information
├── check_mode.c        # Maps editing options to ID3 frame IDs
├── common.h            # Function declarations
│
├── song.mp3            # Sample MP3 audio file
├── Descrition.txt      # Project description
└── a.out               # Compiled executable (not required in GitHub)
```

## 🏷️ Supported MP3 Tags

| Option | Tag | Description |
|---|---|---|
| `-t` | TIT2 | Song Title |
| `-a` | TPE1 | Artist Name |
| `-A` | TALB | Album Name |
| `-y` | TYER | Song Year |
| `-m` | TCOM | Composer Name |
| `-g` | TCON | Genre |
| `-c` | COMM | Comments |

## ⚙️ Compilation

Compile the source files using GCC:

```bash
gcc main.c view.c edit.c check_mode.c -o mp3_tag_reader
```

## ▶️ Execution

### 1. View MP3 Tag Information

```bash
./mp3_tag_reader -v song.mp3
```

Displays the metadata information stored in the MP3 file.

### 2. Edit MP3 Tag Information

**Edit Song Title:**

```bash
./mp3_tag_reader -e -t NewTitle song.mp3
```

**Edit Artist Name:**

```bash
./mp3_tag_reader -e -a NewArtist song.mp3
```

**Edit Album Name:**

```bash
./mp3_tag_reader -e -A NewAlbum song.mp3
```

**Edit Song Year:**

```bash
./mp3_tag_reader -e -y 2026 song.mp3
```

**Edit Composer:**

```bash
./mp3_tag_reader -e -m NewComposer song.mp3
```

**Edit Genre:**

```bash
./mp3_tag_reader -e -g Rock song.mp3
```

**Edit Comments:**

```bash
./mp3_tag_reader -e -c NewComment song.mp3
```

### 3. Display Help

```bash
./mp3_tag_reader --help
```

## 🎯 Learning Outcomes

- Understanding MP3 metadata and ID3v2.3 tag structure.
- Working with binary file operations in C.
- Reading and modifying metadata using file pointers.
- Understanding command-line argument handling.
- Performing string manipulation and validation.
- Developing modular applications using C.

## 👨‍💻 Author

**Manoj Sai**

C Programming | Data Structures | Embedded Systems

---

⭐ If you find this project interesting, consider giving the repository a star!
