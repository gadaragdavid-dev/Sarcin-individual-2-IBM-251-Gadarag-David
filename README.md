Salutare Doamna Augustina

Aici o sa fie un mic rezumat despre sarcina de laboartor nr.2 care am facuta cit ca sa inteleg si eu cum lucreaza codul si voua sa sa arat pertile interesante a codului sper sa va placa:

1)Cind generez de exemplu 134 de numere cu punctul 1 si apoi apas 2 le afiseze apare  "..." pina la cate cifre se vor scrie fara "..." si pentru ce ar trebuii asta?
 
  Am pus "..." pentru a nu aglomera ecranul când tabloul are foarte multe elemente, imaginativa că aveti un tablou cu 100.000 de numere dacă lear afisa pe toate, ar dura mult timp și ar fi imposibil de citit.
  
  sursa din cod:
  
  void displayArray(int arr[], int n) {
    if (arr == NULL) {
        printf("Tabloul nu a fost initializat!\n");
        return;
    }
    printf("Elementele tabloului: ");
    int limit = (n < 100) ? n : 100;  // Afișează maxim 100 de elemente
    for (int i = 0; i < limit; i++) {
        printf("%d ", arr[i]);
    }
    if (n > 100) {                     // Dacă sunt mai mult de 100, adaugă "..."
        printf("...");
    }
    printf("\n");
}

2) Meniul principal lam facut calr de intles 

1. Initializare tablou cu numere aleatorii
2. Afisare tablou
3. Eliberare memorie
4. Sortare (Selection Sort) + masurare timp
5. Sortare (Merge Sort) + masurare timp
6. Cautare (Linear Search) + masurare timp
7. Cautare (Binary Search) + masurare timp
8. Calcul Fibonacci
9. Analiza empirica completa
0. Iesire

3) Masurarea timpului de executie

Ce masuram si in ce?

Millisecunde (ms) pentru sortări

Microsecunde (μs) pentru căutări

De ce în unități diferite?

Căutările sunt foarte rapide (microsecunde)

Sortările pot fi mai lente (milisecunde)

4)Fibonacci cu numere mari iesirea din situatie.

Limitările tipului int standard:

int 32 biti  maxim 2 miliarde

long long 64 bii maxim 9.2×10¹⁸

Fibonacci(100) are 21 de cifre care nu încape în tipuri numerice standard

Soluția implementată:

Reprezentăm numerele ca siruri de caractere

Implementăm adunarea manuala cifra cu cifra

Putem calcula Fibonacci(1.000.000) care are 209.000 de cifre

// Folosim string-uri pentru a reprezenta numere imense
char* addStrings(const char* a, const char* b) {
    // Adunare cifră cu cifră, ca în școala primară
    int carry = 0;
    // ... algoritm de adunare manuală ...
}

Sper ca va fost util si interesant sa citit, va urez o zi buna :)


