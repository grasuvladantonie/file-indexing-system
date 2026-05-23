#include "trie.h"

TrieNode* createTrieNode(){
    TrieNode *newNode = (TrieNode*)malloc(sizeof(TrieNode)); // aloca memorie pt noul nod
    for(int i = 0; i < 26; i++)
        newNode->children[i] = NULL;//seteaza toti copii la NULL
    newNode->endOfWord = 0;
    newNode->fileRefs = NULL;
    return newNode;
}

void insertKeyword(TrieNode *root, char *word, FileNode *file){
    TrieNode *curr = root;

    //parcurg arborele pe litere
    for(size_t i = 0; i < strlen(word); i++){
        int idx = word[i]-'a';
        
        //daca copilul(litera) nu exista deja creez unul noua
        if(curr->children[idx] == NULL)
            curr->children[idx] = createTrieNode();
        curr = curr->children[idx];//cobor la copil
        
        //daca am ajuns la final adaug fisierul in lista de referinte
        if(i == strlen(word)-1){
            curr->endOfWord = 1;
            FileReference *fileRef = (FileReference*)malloc(sizeof(FileReference));
            fileRef->filePtr = file;
            fileRef->next = curr->fileRefs;
            curr->fileRefs = fileRef;
        }
    }
}

TrieNode* findKeyword(TrieNode *root, char *word){
    TrieNode *curr = root;

    //parcurg arborele
    for(size_t i = 0; i < strlen(word); i++){
        int idx = word[i]-'a';
        if(curr->children[idx] == NULL)
            return NULL;
        curr = curr->children[idx];
    }

    //daca am gasit un final de cuvant returnez cuvantul
    if(curr->endOfWord == 1)
            return curr;
    return NULL;
}

void PrintDFS(TrieNode *node, char *buffer, int nivel){
    if(node == NULL){
        return;
    }

    if(node->endOfWord == 1){
        buffer[nivel] = '\0';
        printf("%s ", buffer);

        FileReference *currFile = node->fileRefs;

        //calculez numarul de fisiere asociate
        int ct = 0;
        while(currFile != NULL){
            ct++;
            currFile = currFile->next;
        }

        //pun fisierele intr un vector de fisiere
        printf("%d", ct);
        FileNode **files = malloc(ct * sizeof(FileNode*));
        currFile = node->fileRefs;
        for(int i = 0; i < ct; i++){
            files[i] = currFile->filePtr;
            currFile = currFile->next;
        }

        //sortez vectorul lexicografic
        for(int i = 0; i < ct-1; i++)
            for(int j = i+1; j < ct; j++)
                if(strcmp(files[i]->ID, files[j]->ID) > 0){
                    FileNode *temp = files[i];
                    files[i] = files[j];
                    files[j] = temp;
                }
                
        //afisez identificatorii fisierelor
        for(int i = 0 ; i < ct; i++){
            printf(" %s", files[i]->ID);
        }

        printf(" \n");

        free(files);
    }

    for(int i = 0; i < 26; i++){
        if(node->children[i] != NULL){//verific daca nodul are copil
            buffer[nivel] = i + 'a';//construiesc cuvantul(adaug o noua litera)
            PrintDFS(node->children[i], buffer, nivel+1);//cobor la acest copil 
        }
    }
}

void countReferences(TrieNode *node, int *ct){
    if(node == NULL){
        return;
    }

    //daca am gasit un cuvant intreg numar cate fisiere contine referinta lui
    if(node->endOfWord == 1){
        FileReference *currFile = node->fileRefs;
        while(currFile != NULL){
            (*ct)++;
            currFile = currFile->next;
        }
    }

    //parcurg arborele pana gasesc un cuvant intreg
    for(int i = 0; i < 26; i++){
        if(node->children[i] != NULL){
            countReferences(node->children[i], ct);
        }
    }
}

void collectReferences(TrieNode *node, FileNode **files, int *idx){
    if(node == NULL){
        return;
    }

    //daca am gasit un cuvant intreg populez vectorul de fisiere
    if(node->endOfWord == 1){
        FileReference *currFile = node->fileRefs;
        while(currFile != NULL){
            files[(*idx)++] = currFile->filePtr;
            currFile = currFile->next;
        }
    }   

    //parcurg arborele pana gasesc un cuvant intreg
    for(int i = 0; i < 26; i++){
        if(node->children[i] != NULL){
            collectReferences(node->children[i], files, idx);
        }
    }
}

