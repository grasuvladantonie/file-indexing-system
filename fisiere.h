#ifndef FISIERE_H
#define FISIERE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Trienode;
typedef struct TrieNode TrieNode;

//structura pentru keyword
typedef struct KeywordNode{
    char *name;
    struct KeywordNode *next;
}KeywordNode;

//structura pentru nod de fisier
typedef struct FileNode{
    char *ID;
    int score;
    KeywordNode *keywords;
    struct FileNode *next;
    struct FileNode *prev;
}FileNode;

//lista de fisisre
typedef struct FileList{
    FileNode *head;
    FileNode *tail;
}FileList;

//declaratii functii fisiere.c
FileNode* initFile(char *ID, int score);
void ADD(char *ID, int score, TrieNode *root, FileList *list, int nr_keywords, char **keywords);
void FIND(char *word, TrieNode *root);
int hasChildren(TrieNode *node);
int deleteKeyWord(TrieNode *node, char *word);
void DEL(FileList *fileList, TrieNode *root, char *id);
void DELKW(char *keyword, FileList *fileList, TrieNode *root, char *id);
void ADDKW(TrieNode *root, FileList *fileList, char *keyword, char *id);
void heapify(FileNode **heap, int size, int i);
void buildMaxHeap(FileNode **heap, int n);
void TOPK(char *keyword, int k, TrieNode *root);
void PRINT(TrieNode *root);
void PREFIX(TrieNode *root, char *prefix);
#endif