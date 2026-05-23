#define _GNU_SOURCE 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fisiere.h"
#include "trie.h"

int main(){
    int nr_operatii;
    char comanda[21];
    if(freopen("indexare.in", "r", stdin) == NULL)
        return 1;
    if(freopen("indexare.out", "w", stdout) == NULL)
        return 1;

    TrieNode *root = createTrieNode();

    FileList *list = (FileList*)malloc(sizeof(FileList));
    list->head = NULL;
    list->tail = NULL;

    scanf("%d", &nr_operatii);
    for(int i = 0; i < nr_operatii; i++){
        scanf("%s", comanda); 
        
        if(strcmp(comanda, "ADD") == 0){
            char id[101];
            int score, nrk;
            scanf("%s %d %d", id, &score, &nrk);
            char **keywords = malloc(nrk * sizeof(char*));
            for(int i = 0; i < nrk; i++){
                keywords[i] = (char*)malloc(101 * sizeof(char));
                scanf("%s", keywords[i]);
            }

            ADD(id, score, root, list, nrk, keywords);

            for(int i = 0; i < nrk; i++)
                free(keywords[i]);
            free(keywords);

        }else if(strcmp(comanda, "DEL") == 0){
            char id[101];
            scanf("%s", id);
            DEL(list, root, id);

        }else if(strcmp(comanda, "ADDKW") == 0){
            char id[101], word[101];
            scanf("%s %s", id, word);
            ADDKW(root, list, word, id);
            
        }else if(strcmp(comanda, "DELKW") == 0){
            char id[101], word[101];
            scanf("%s %s", id, word);
            DELKW(word, list, root, id);
        
        }else if(strcmp(comanda, "FIND") == 0){
            char word[101];
            scanf("%s", word);
            FIND(word, root);

        }else if(strcmp(comanda, "TOPK") == 0){
            char word[101];
            int k;
            scanf("%s %d", word, &k);
            TOPK(word, k, root);

        }else if(strcmp(comanda, "PRINT") == 0){
            PRINT(root);

        }else if(strcmp(comanda, "PREFIX") == 0){
            char prefix[101];
            scanf("%s", prefix);
            PREFIX(root, prefix);

        }
    }

    free(list);
    free(root);
}