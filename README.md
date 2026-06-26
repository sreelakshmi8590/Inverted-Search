Overview
Inverted Search is a data structure based project implemented in C that creates an inverted index for a collection of text files. 
It helps in efficiently searching for words and finding the files in which those words are present along with their frequency.

An inverted index is widely used in search engines to optimize the searching process.

Features
- Create an inverted index for multiple text files
- Store unique words along with file details
- Maintain word frequency count
- Search for a word and display matching files
- Supports multiple file handling
- Efficient searching using hashing technique

Technologies Used
- Programming Language: C
- Data Structures:
  - Hash Table
  - Linked List
  - File Handling

Project Structure
  Inverted_Search/
  │
  ├── main.c
  ├── create_database.c
  ├── search.c
  ├── save_database.c
  ├── update_database.c
  ├── header.h
  ├── files/
  └── README.md

Working
1. Input text files are provided to the program.
2. The program reads each file and extracts words.
3. Each word is stored in a hash table.
4. File information and word frequency are updated.
5. When a search query is given, the program displays:
   - Word occurrence
   - File names
   - Frequency count
