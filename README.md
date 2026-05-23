Tema - Sistem de Indexare a Fișierelor

Structuri de date utilizate și detalii de implementare

Arbore Trie: Implementat printr-o structură TrieNode în care maparea caracterelor se face calculând indexul din vectorul de copii prin formula caracter - 'a'. Fiecare nod conține un flag endOfWord și un pointer de tip FileReference. Lista de referințe este construită ca o listă simplu înlănțuită la nivelul nodului terminal al cuvântului, permițând adăugarea fișierelor noi în O(1) la începutul acestei liste.

Listă dublu înlănțuită: Implementată pentru a gestiona colecția de fișiere (FileList și FileNode). Inserarea se face la capul listei prin ajustarea pointerilor prev și next. Fiecare FileNode gestionează intern o listă simplu înlănțuită KeywordNode, populată cu șiruri duplicate (strdup), utilă pentru a cunoaște exact ce trasee trebuie parcurse în Trie la momentul ștergerii fișierului, evitând astfel parcurgerea întregului arbore.

Max Heap: Implementat pe un vector alocat dinamic, folosit pentru selecția primelor k elemente. Poziționarea se bazează pe relația părinte-copil la indecșii 2*i + 1 (stânga) și 2*i + 2 (dreapta). Logica de comparare din funcția heapify evaluează întâi variabila score, iar în caz de egalitate folosește strcmp pe ID-urile fișierelor pentru a menține ordinea lexicografică.

Implementarea algoritmilor pe operații

ADD: Se inițializează un FileNode nou și se leagă pointerii pentru a-l plasa la începutul FileList. Pentru a evita adăugarea aceluiași cuvânt cheie de mai multe ori la un fișier, se parcurge vectorul de cuvinte primit ca input cu două instrucțiuni for imbricate. Pentru fiecare cuvânt unic, se apelează funcția insertKeyword, care coboară în Trie creând noduri noi acolo unde pointerul children[idx] este NULL, setând la final endOfWord = 1 și atașând adresa fișierului.

DEL: Pentru ștergere, am implementat o logică de extragere din două părți. Întâi se izolează nodul fișierului din lista dublu înlănțuită (refăcând legăturile prev și next). Apoi se parcurge lista internă de cuvinte a fișierului. Pentru fiecare cuvânt, se identifică nodul corespunzător în Trie cu findKeyword. În lista fileRefs a acelui nod, se caută și se elimină pointerul către fișierul curent. Pentru a nu păstra noduri inutile, dacă lista fileRefs devine goală, setez endOfWord = 0 și apelez o funcție recursivă deleteKeyWord. Aceasta eliberează memoria (free) la întoarcerea din recursivitate dacă un nod nu mai are copii și nu marchează sfârșitul altui cuvânt.

ADDKW / DELKW: Funcționează pe același principiu de bază ca ADD și DEL, diferența fiind că operează strict pe lista de cuvinte internă a unui singur fișier (parcurgând-o pentru a preveni duplicatele la inserare, respectiv pentru a izola și da free nodului KeywordNode la ștergere), urmată de actualizarea corespunzătoare a listei fileRefs din Trie.

FIND: Parcurge nivelurile arborelui Trie în funcție de literele cuvântului. Dacă nodul returnat are endOfWord == 1, se numără elementele din fileRefs pentru a aloca un vector de șiruri de caractere (char). Vectorul este populat cu ID-urile fișierelor, apoi este sortat lexicografic printr-o metodă de sortare standard cu două bucle for și strcmp.

TOPK: Folosește findKeyword pentru a ajunge la lista de fișiere. Se alocă un vector de FileNode* în care sunt copiate toate referințele. Se apelează buildMaxHeap, care parcurge vectorul de la jumătate (n/2 - 1) înapoi spre 0, apelând heapify pe fiecare element. Pentru a extrage cele k elemente, se preia maximul din rădăcină (heap[0]), se interschimbă cu ultimul element din vectorul curent, se reduce dimensiunea considerată a heap-ului și se apelează din nou heapify(0) pentru a restabili proprietatea structurii.

PRINT: Implementată printr-o funcție recursivă de parcurgere Depth-First Search (PrintDFS). Primește ca parametri nodul curent, un buffer alocat static și nivelul curent de adâncime. La fiecare apel, litera corespunzătoare indexului (i + 'a') este salvată în buffer[nivel]. Când un nod are endOfWord == 1, se pune terminatorul de șir \0 la buffer[nivel] și se prelucrează lista de fișiere (sortare și afișare), după care recursivitatea continuă pe ramurile nenule pentru a explora tot arborele lexicografic.

PREFIX: Se parcurge Trie-ul până la nodul care marchează ultima literă a prefixului. De la acest nod se lansează o funcție countReferences (un DFS) pentru a număra totalitatea aparițiilor fișierelor în subarbore. După alocarea unui vector pe baza acestei numărători, se apelează o a doua funcție DFS (collectReferences) care înregistrează adresele fișierelor. Pentru a afișa doar fișiere unice, se sortează vectorul lexicografic și se contorizează numărul elementelor comparând fiecare element cu cel anterior (strcmp(files[i]->ID, files[i-1]->ID) != 0).