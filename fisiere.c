#define _GNU_SOURCE 
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "fisiere.h"
#include "trie.h"

FileNode* initFile(char *ID, int score){
    FileNode *newNode = (FileNode*)malloc(sizeof(FileNode));
    if(newNode == NULL)
        return NULL;
    newNode->ID = strdup(ID);//aloca spatiu pt ID
    newNode->score = score;
    newNode->keywords = NULL;
    newNode->next = NULL;
    newNode->prev = NULL;
    return newNode;
}

void ADD(char *ID, int score, TrieNode *root, FileList *list, int nr_keywords, char **keywords){
    FileNode *currNodeList = list->head;
    
    //verifica daca fisierul exista deja
    while(currNodeList != NULL)
    {
        if(strcmp(currNodeList->ID, ID) == 0){
            printf("EXISTS\n");
            return;
        }
        currNodeList = currNodeList->next;
    }
    
    FileNode *file = initFile(ID, score);// se aloca spatiu pt noul fisier

    file->next = list->head;//il leaga de inceputul listei
    file->prev = NULL;
    //veridficare daca lista e goala
    if(list->head != NULL)
        list->head->prev = file;//daca nu leaga si lista de noul nod
    else
        list->tail = file;//daca da tail-ul trebuie actualizat
    
    list->head = file;//noul head

    file->keywords = NULL;
    
    //verific daca exista duplicate
    for(int i = 0; i < nr_keywords; i++){
        int is_duplicate = 0;
        for(int j = 0; j < i; j++){
            if(strcmp(keywords[i], keywords[j]) == 0){
                is_duplicate = 1;
                break;
            }
        }
        //daca e duplicat il sar
        if(is_duplicate == 1)
            continue;

        //adauga keyword ul in nodul de referinta
        insertKeyword(root, keywords[i], file);
        //aloc spatiu pentru noul keyword si il inserez la inceputul listei
        KeywordNode *newNode = (KeywordNode*)malloc(sizeof(KeywordNode));
        newNode->name = strdup(keywords[i]);
        newNode->next = file->keywords;
        file->keywords = newNode;
    }
    printf("OK\n");//operatie realizata cu succes
}

void FIND(char *word, TrieNode *root){
    //cauta keyword-ul in arbore
    TrieNode *node = findKeyword(root, word);
    if(node == NULL || node->endOfWord == 0){
        printf("EMPTY\n");
        return;
    }

    FileReference *curr_fileRef = node->fileRefs;//referinta catre lista de fisiere a nodului
    
    int nr_file = 0;
    
    //numar cate fisiere sunt in nodul de referinta
    while(curr_fileRef != NULL)
    {
        curr_fileRef = curr_fileRef->next;
        nr_file++;
    }
    
    char **id_vector = (char**)malloc(nr_file*sizeof(char*));//vector folosit pentru a sorta identificatorii
    curr_fileRef = node->fileRefs;

    //stocam in vector id ul fisierelor
    for(int i = 0; i < nr_file; i++)
    {
        id_vector[i] = curr_fileRef->filePtr->ID;
        curr_fileRef = curr_fileRef->next;
    }

    //se realizeaza sortarea
    for(int i = 0; i < nr_file-1; i++)
        for(int j = i+1; j < nr_file; j++) 
            if(strcmp(id_vector[i], id_vector[j]) > 0)
            {
                char *temp = id_vector[i];
                id_vector[i] = id_vector[j];
                id_vector[j] = temp;
            }   
    
    printf("%d", nr_file);
    for(int i = 0; i < nr_file; i++)
        printf(" %s", id_vector[i]);
    printf(" \n");
    free(id_vector);
}

//functie ce verifica daca un nod are copii sau nu
int hasChildren(TrieNode *node){
    for(int i = 0; i < 26; i++)
        if(node->children[i] != NULL)
            return 1;
    return 0;
}

//functie ce parcurge arborele in post-ordine
int deleteKeyWord(TrieNode *node, char *word){
    if(node == NULL)
        return 0;
    
    //verific daca am gasit un final de cuvant si nodul de referinta e gol
    if(*word == '\0'){
        if(!hasChildren(node) && node->fileRefs == NULL && node->endOfWord == 0)
            return 1;
        return 0;
    }

    int idx = *word - 'a';

    //functia coboara recursiv la copilul nodului curent si daca verificarea de mai sus == 1 se elibereaza
    if(deleteKeyWord(node->children[idx], word+1) == 1){
        free((node->children[idx]));
        node->children[idx] = NULL;
        
        //verific daca nodul curent este inutil ca sa stiu daca sa il sterg
        if(!hasChildren(node) && node->fileRefs == NULL && node->endOfWord == 0)
            return 1;
    }
    return 0;
}

void DEL(FileList *fileList, TrieNode *root, char *id){
    FileNode *currFileNode = fileList->head;
    FileNode *delNode = NULL;
    FileReference *currFileRef;
    FileReference *prevRef = NULL;// pt cazul cand e primul

    //identificare fisier
    while(currFileNode != NULL){
        if(strcmp(currFileNode->ID, id) == 0){
            delNode = currFileNode;
            break;
        }
        currFileNode = currFileNode->next;
    }
    if(delNode == NULL){
        printf("NOT FOUND\n");
        return;
    }

    //eliminare din nodurile coresp cuvintelor sale
    KeywordNode *currKeyword = delNode->keywords;
    while(currKeyword != NULL){
        TrieNode *node = findKeyword(root, currKeyword->name);
        currFileRef = node->fileRefs;
        prevRef = NULL;

        //caut nodul ce trebuie eliminat dar pastrez si pozitia anterioara pt verificari
        while(currFileRef != NULL && currFileRef->filePtr != delNode){
            prevRef = currFileRef;
            currFileRef = currFileRef->next;
        }

        if(currFileRef != NULL){
            if(prevRef == NULL) // verific daca e primul nod
                node->fileRefs = currFileRef->next;
            else
                prevRef->next = currFileRef->next;
            free(currFileRef);
        }
    
        //elimin cuvintele daca nu mai au nicio referinta
        if(node->fileRefs == NULL){
            node->endOfWord = 0;
            deleteKeyWord(root, currKeyword->name);
        }
        currKeyword = currKeyword->next;
    }

    //eliminare din lista
    if(delNode->prev != NULL)//verific daca e primul
        delNode->prev->next = delNode->next;
    else
        fileList->head = delNode->next;
    
    if(delNode->next != NULL){//verific daca e ultimul
        delNode->next->prev = delNode->prev;
    }else{
        fileList->tail = delNode->prev;
    }

    //eliberez keywordurile fisierului
    while(delNode->keywords != NULL)
    {
        KeywordNode *temp = delNode->keywords;
        delNode->keywords = delNode->keywords->next;
        free(temp->name);
        free(temp);
    }
    free(delNode->ID);
    free(delNode);
    printf("OK\n");
}

void DELKW(char *keyword, FileList *fileList, TrieNode *root, char *id){
    FileNode *currFileNode = fileList->head;
    FileNode *delNode = NULL;
    FileReference *currFileRef;
    FileReference *prevRef = NULL;// pt cazul cand e primul

    //identificare fisier
    while(currFileNode != NULL){
        if(strcmp(currFileNode->ID, id) == 0){
            delNode = currFileNode;
            break;
        }
        currFileNode = currFileNode->next;
    }

    //daca nu il gasim inchidem functia
    if(delNode == NULL){
        printf("NOT FOUND\n");
        return;
    }

    //eliminare cuvant cheie din lista de cuvinte a fisierului
    int found = 0;
    KeywordNode *currKeyword = delNode->keywords;
    KeywordNode *prevKeyword = NULL;
    while(currKeyword != NULL){
        if(strcmp(currKeyword->name, keyword) == 0){
            found = 1;
            break;
        }
        prevKeyword = currKeyword;
        currKeyword = currKeyword->next;
    }

    if(found == 0){
        printf("OK\n");
        return;
    }

    //verific daca era primul
    if(prevKeyword == NULL)
        delNode->keywords = currKeyword->next;
    else
        prevKeyword->next = currKeyword->next;

    free(currKeyword);
    
    //eliminare fisier din nodurile corespunzatoare cuvintelor sale
    TrieNode *node = findKeyword(root, keyword);
    if(node != NULL){
        currFileRef = node->fileRefs;
        prevRef = NULL;

        //pastrez pozitia anterioara pt verificari
        while(currFileRef != NULL && currFileRef->filePtr != delNode){
            prevRef = currFileRef;
            currFileRef = currFileRef->next;
        }

        if(currFileRef != NULL){
            if(prevRef == NULL) // verific daca e primul nod
                node->fileRefs = currFileRef->next;
            else
                prevRef->next = currFileRef->next;
            free(currFileRef);
        }
        
        //elimin cuvintele daca nu mai au nicio referinta
        if(node->fileRefs == NULL){
            node->endOfWord = 0;
            deleteKeyWord(root, keyword);
        }
    }
    //elimin fisierul daca nu mai are nicio referinta
    if(delNode->keywords == NULL){
        if(delNode->prev != NULL)
            delNode->prev->next = delNode->next;//daca nu era primul
        else
            fileList->head = delNode->next;//daca era primul

        if(delNode->next != NULL)
            delNode->next->prev = delNode->prev;//daca nu era ultimul
        else
            fileList->tail = delNode->prev;//daca era ultimul

        free(delNode->ID);
        free(delNode);
    }
    printf("OK\n");
}

void ADDKW(TrieNode *root, FileList *fileList, char *keyword, char *id){
    FileNode *currFileNode = fileList->head;
    FileNode *addNode = NULL;

    //identificare fisier
    while(currFileNode != NULL){
        if(strcmp(currFileNode->ID, id) == 0){
            addNode = currFileNode;
            break;
        }
        currFileNode = currFileNode->next;
    }

    //verific daca fisierul nu e gasit
    if(addNode == NULL){
        printf("NOT FOUND\n");
        return;
    }

    //verific daca keyword ul wxista deja
    int found = 0;
    KeywordNode *currKeyword = addNode->keywords;

    while(currKeyword != NULL){
        if(strcmp(currKeyword->name, keyword) == 0){
            found = 1;
            break;
        }
        currKeyword = currKeyword->next;
    }

    if(found == 1){
        printf("OK\n");
        return;
    }

    //adaugare cuvant in lista de cuvinte a fisierului
    KeywordNode *newKw = (KeywordNode*)malloc(sizeof(KeywordNode));
    newKw->name = strdup(keyword);
    newKw->next = addNode->keywords;
    addNode->keywords = newKw;

    //functie pt inserare de cuvant in arborele de fisiere
    insertKeyword(root, keyword, addNode);

    printf("OK\n");
}

//functie ce are rolul sa se asigure ca parintii sunt "mai mari" decat copii 
void heapify(FileNode **heap, int size, int i){
    int maxi = i;
    int left = 2*i+1;//indexul copilului stang
    int right = 2*i+2;//indexul copilului drept

    if (left < size){//verific sa fie in limita intervalului
        if(heap[left]->score > heap[maxi]->score)//verific daca copilul stang e mai mare decat pasrintele(maxi)
        {
            maxi = left; //copilul devine noul maxi
        }else if(heap[left]->score == heap[maxi]->score)
        {
            //in caz de egalitate verific si dupa ID
            if(strcmp(heap[left]->ID, heap[maxi]->ID) < 0)
            maxi = left;
        }
    }

    //la fel ca la left
    if(right < size){
        if(heap[right]->score > heap[maxi]->score)
        {
            maxi = right;
        }else if(heap[right]->score == heap[maxi]->score)
        {
            if(strcmp(heap[right]->ID, heap[maxi]->ID) < 0)
            maxi = right;
        }
    }

    //verific daca s-a gasit un copil mai mare decat parintele
    if(maxi != i){
        //daca da se face swap intre copil si parinte
        FileNode *temp = heap[i];
        heap[i] = heap[maxi];
        heap[maxi] = temp;
        //se apeleaza din recursiv functia
        heapify(heap, size, maxi);
    }
}

//functie ce construieste heap-u;
void buildMaxHeap(FileNode **heap, int n){
    for(int i = n/2-1; i >= 0; i--){ // verifica doar pt n/2-1 noduri pt ca restul sunt frunze si deja respecta proprietatea
        heapify(heap, n, i);
    }
}

void TOPK(char *keyword, int k, TrieNode *root){

    //caut keyword-ul
    TrieNode *node = findKeyword(root, keyword);
    
    //verific daca e gol sau daca e prefix sau daca nu are nicio referinta catre fisiere
    if(node == NULL || node->endOfWord == 0 || node->fileRefs == NULL){
        printf("EMPTY\n");
        return;
    }

    //numar cate fisiere sunt 
    FileReference *currFile = node->fileRefs;
    int ct = 0;
    while(currFile != NULL){
        ct++;
        currFile = currFile->next;
    }

    FileNode **heap = (FileNode **)malloc(ct*sizeof(FileNode *));//vectorul heap
    currFile = node->fileRefs;
    
    //populez heap-ul
    for(int i = 0 ; i < ct; i++){
        heap[i] = currFile->filePtr;
        currFile = currFile->next;
    }

    //ordonez heap-ul
    buildMaxHeap(heap, ct);

    int to_print;
    if(ct < k)
        to_print = ct;// daca am mai putine fisiere le afisez pe toate cate sunt
    else
        to_print = k;// daca am mai multe afisez exact k

    printf("%d", to_print);
    int curr_size = ct;

    for(int i = 0; i < to_print; i++){
        printf(" %s", heap[0]->ID);
        heap[0] = heap[curr_size-1]; // heap[0] ia valoarea celui mai "mic" element
        curr_size--;
        heapify(heap, curr_size, 0); // sortez din nou vectorul
    }

    printf(" \n");
    free(heap);
}

void PRINT(TrieNode *root){
    char buffer[101];

    //verific daca arborele e gol
    int has_words = 0;
    for(int i = 0; i < 26; i++)
        if(root->children[i])
            has_words = 1;
    
    if(has_words == 0){
        printf("EMPTY\n");
        return;
    }

    //apelez functia de parcurgere in BFS care si afiseaza ce e nevoie
    PrintDFS(root, buffer, 0);
}

void PREFIX(TrieNode *root, char *prefix){
    //caut nodul corespunzator finalului prefixului
    TrieNode *prefixNode = root;
    for(int i = 0; i < (int)strlen(prefix); i++){
        int idx = prefix[i]-'a';
        if(prefixNode->children[idx] == NULL){
            printf("EMPTY\n");
            return;
        }
        prefixNode = prefixNode->children[idx];
    }

    int ctw = 0;
    countReferences(prefixNode, &ctw);//functie pt numararea fisierelor totale(ne-unice)
    if(ctw == 0){
        printf("EMPTY\n");
        return;
    }

    //creeare vector pt fisiere
    FileNode **files = (FileNode**)malloc(ctw*sizeof(FileNode*));
    int i = 0;
    collectReferences(prefixNode, files, &i);//functie pt colectarea fisierelor
    
    //sortam fisierele in ordinde lexicografica
    for(int i = 0; i < ctw-1; i++)
        for(int j = i+1; j < ctw; j++)
            if(strcmp(files[i]->ID, files[j]->ID) > 0){
                FileNode *temp = files[i];
                files[i] = files[j];
                files[j] = temp;
            }
    
    //numaram fisierele unice
    int ctunic;
    if(ctw > 0)
        ctunic = 1;
    else
        ctunic = 0;
    
    for(int i = 1; i < ctw; i++)
    {
        if(strcmp(files[i]->ID, files[i-1]->ID) != 0)
            ctunic++;
    }
    printf("%d", ctunic);

    //afisam fisierele in ordine lexicorgafica
    if(ctunic > 0){
        printf(" %s", files[0]->ID);
        for(int i = 1; i < ctw; i++){
            if(strcmp(files[i]->ID, files[i-1]->ID) != 0)
                printf(" %s", files[i]->ID);
        }
    }
    printf(" \n");
    free(files);
}