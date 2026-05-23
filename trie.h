#ifndef TRIE_H
#define TRIE_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "fisiere.h"

typedef struct FileReference{
    FileNode *filePtr;
    struct FileReference *next;
}FileReference;

typedef struct TrieNode{
    struct TrieNode *children[26];
    int endOfWord;
    FileReference *fileRefs;
}TrieNode;

TrieNode* createTrieNode();
void insertKeyword(TrieNode *root, char *word, FileNode *file);
TrieNode* findKeyword(TrieNode *root, char *word);
void PrintDFS(TrieNode *node, char *buffer, int nivel);
void countReferences(TrieNode *node, int *ct);
void collectReferences(TrieNode *node, FileNode **files, int *i);

#endif