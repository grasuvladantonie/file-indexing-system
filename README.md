# File Indexing System 🗂️

## Overview
This project is a simplified data organization system built in C, designed to index and manage files based on associated keywords. It provides a highly efficient mechanism for inserting, deleting, updating, and searching files using advanced data structures. 

Each file in the system is uniquely characterized by an identifier, a relevance score (indicating search match quality), and a set of keywords.

## 🏗️ Core Data Structures
To ensure optimal performance and strict adherence to architectural requirements, the system separates file storage from keyword indexing using three main data structures:

* **Doubly Linked List**: Used to store the actual file metadata in the order they appear in the system. Each node retains the file's ID and relevance score.
* **Trie (Prefix Tree)**: A multi-way retrieval tree strictly used for storing all keywords. Paths from the root to terminal nodes represent complete keywords. The terminal nodes contain references to the files associated with that word.
* **Max-Heap**: Utilized exclusively to resolve `TOPK` queries. It organizes file references dynamically based on their relevance score to efficiently extract the top results.

## ⚙️ Features & Supported Commands
The system reads operations from an input file (`indexare.in`) and outputs the results to `indexare.out`. 

* **`ADD <id> <score> <count> <keywords...>`**: Inserts a new file into the linked list and maps its keywords into the Trie.
* **`DEL <id>`**: Removes a file from the list and deletes its references from all corresponding Trie terminal nodes. It automatically cleans up unused Trie nodes.
* **`ADDKW <id> <keyword>`** / **`DELKW <id> <keyword>`**: Dynamically adds or removes specific keywords from an existing file, updating the Trie structure accordingly.
* **`FIND <keyword>`**: Traverses the Trie and returns all files containing the specified keyword, sorted lexicographically by their IDs.
* **`TOPK <keyword> <k>`**: Finds the most relevant `k` files for a keyword by extracting them from a Max-Heap based on their score.
* **`PRINT`**: Outputs the entire state of the Trie, listing all existing keywords in lexicographical order alongside their referenced files.
* **`PREFIX <prefix>`** *(Bonus Feature)*: Searches the Trie for a specific prefix and returns all files containing at least one keyword starting with that sequence.

## 🚀 How to Build and Run

The project includes a `Makefile` for easy compilation.
