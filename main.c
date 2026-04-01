#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// ==================== FUNCȚII PENTRU NUMERE MARI (FIBONACCI) ====================

// Functie pentru adunarea a doua numere mari reprezentate ca string-uri
char* addStrings(const char* a, const char* b) {
    int lenA = strlen(a);
    int lenB = strlen(b);
    int maxLen = (lenA > lenB) ? lenA : lenB;
    int carry = 0;
    
    // Alocam memorie temporara pentru rezultat
    char* temp = (char*)malloc(maxLen + 2);
    if (temp == NULL) return NULL;
    
    temp[maxLen + 1] = '\0';
    
    int i = lenA - 1, j = lenB - 1, k = maxLen;
    
    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0) sum += a[i] - '0';
        if (j >= 0) sum += b[j] - '0';
        carry = sum / 10;
        temp[k] = (sum % 10) + '0';
        i--;
        j--;
        k--;
    }
    
    // Daca avem carry, rezultatul are o cifra in plus la inceput
    if (carry) {
        char* result = (char*)malloc(maxLen + 2);
        if (result == NULL) {
            free(temp);
            return NULL;
        }
        result[0] = '1';
        for (int m = 0; m <= maxLen; m++) {
            result[m + 1] = temp[m];
        }
        result[maxLen + 1] = '\0';
        free(temp);
        return result;
    }
    
    // Altfel, mutam rezultatul la inceput (eliminam zerourile din fata)
    char* result = (char*)malloc(maxLen + 1);
    if (result == NULL) {
        free(temp);
        return NULL;
    }
    
    int startIdx = k + 1;
    int pos = 0;
    for (int idx = startIdx; idx <= maxLen; idx++) {
        result[pos++] = temp[idx];
    }
    result[pos] = '\0';
    free(temp);
    
    return result;
}

// Functie pentru calculul Fibonacci
char* fibonacci(int n) {
    if (n < 0) return NULL;
    
    if (n == 0) {
        char* result = (char*)malloc(2);
        if (result) strcpy(result, "0");
        return result;
    }
    
    if (n == 1) {
        char* result = (char*)malloc(2);
        if (result) strcpy(result, "1");
        return result;
    }
    
    char* prev = (char*)malloc(2);
    char* curr = (char*)malloc(2);
    
    if (!prev || !curr) {
        if (prev) free(prev);
        if (curr) free(curr);
        return NULL;
    }
    
    strcpy(prev, "0");
    strcpy(curr, "1");
    
    for (int i = 2; i <= n; i++) {
        char* next = addStrings(prev, curr);
        
        if (!next) {
            free(prev);
            free(curr);
            return NULL;
        }
        
        free(prev);
        prev = curr;
        curr = next;
    }
    
    // Copiem rezultatul final
    char* result = (char*)malloc(strlen(curr) + 1);
    if (result) {
        strcpy(result, curr);
    }
    
    free(prev);
    free(curr);
    
    return result;
}

// ==================== FUNCȚII PENTRU SORTARE ====================

// Selection Sort
void selectionSort(int arr[], int n, double* timeTaken) {
    clock_t start = clock();
    
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIdx]) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            int temp = arr[i];
            arr[i] = arr[minIdx];
            arr[minIdx] = temp;
        }
    }
    
    clock_t end = clock();
    *timeTaken = (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;
}

// Bubble Sort
void bubbleSort(int arr[], int n, double* timeTaken) {
    clock_t start = clock();
    
    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = 1;
            }
        }
        if (!swapped) break;
    }
    
    clock_t end = clock();
    *timeTaken = (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;
}

// Insertion Sort
void insertionSort(int arr[], int n, double* timeTaken) {
    clock_t start = clock();
    
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
    
    clock_t end = clock();
    *timeTaken = (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;
}

// Merge Sort
void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    
    int* L = (int*)malloc(n1 * sizeof(int));
    int* R = (int*)malloc(n2 * sizeof(int));
    
    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];
    
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }
    
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }
    
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
    
    free(L);
    free(R);
}

void mergeSortRec(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSortRec(arr, left, mid);
        mergeSortRec(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

void mergeSort(int arr[], int n, double* timeTaken) {
    clock_t start = clock();
    mergeSortRec(arr, 0, n - 1);
    clock_t end = clock();
    *timeTaken = (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;
}

// Quick Sort
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    
    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    return i + 1;
}

void quickSortRec(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSortRec(arr, low, pi - 1);
        quickSortRec(arr, pi + 1, high);
    }
}

void quickSort(int arr[], int n, double* timeTaken) {
    clock_t start = clock();
    quickSortRec(arr, 0, n - 1);
    clock_t end = clock();
    *timeTaken = (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;
}

// ==================== FUNCȚII PENTRU CĂUTARE ====================

int linearSearch(int arr[], int n, int target, double* timeTaken) {
    clock_t start = clock();
    
    for (int i = 0; i < n; i++) {
        if (arr[i] == target) {
            clock_t end = clock();
            *timeTaken = (double)(end - start) * 1000000.0 / CLOCKS_PER_SEC;
            return i;
        }
    }
    
    clock_t end = clock();
    *timeTaken = (double)(end - start) * 1000000.0 / CLOCKS_PER_SEC;
    return -1;
}

int binarySearch(int arr[], int n, int target, double* timeTaken) {
    clock_t start = clock();
    
    int left = 0, right = n - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) {
            clock_t end = clock();
            *timeTaken = (double)(end - start) * 1000000.0 / CLOCKS_PER_SEC;
            return mid;
        }
        else if (arr[mid] < target) {
            left = mid + 1;
        }
        else {
            right = mid - 1;
        }
    }
    
    clock_t end = clock();
    *timeTaken = (double)(end - start) * 1000000.0 / CLOCKS_PER_SEC;
    return -1;
}

// ==================== FUNCȚII AJUTĂTOARE ====================

void initArray(int** arr, int n) {
    if (*arr != NULL) {
        free(*arr);
    }
    *arr = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        (*arr)[i] = rand() % 100000;
    }
}

void displayArray(int arr[], int n) {
    if (arr == NULL) {
        printf("Tabloul nu a fost initializat!\n");
        return;
    }
    printf("Elementele tabloului: ");
    int limit = (n < 100) ? n : 100;
    for (int i = 0; i < limit; i++) {
        printf("%d ", arr[i]);
    }
    if (n > 100) {
        printf("...");
    }
    printf("\n");
}

void freeArray(int** arr) {
    if (*arr != NULL) {
        free(*arr);
        *arr = NULL;
        printf("Memoria a fost eliberata cu succes!\n");
    } else {
        printf("Tabloul nu este alocat!\n");
    }
}

int* copyArray(int arr[], int n) {
    int* newArr = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        newArr[i] = arr[i];
    }
    return newArr;
}

// ==================== ANALIZĂ EMPIRICĂ ====================

void runEmpiricalAnalysis() {
    printf("\n========== ANALIZA EMPIRICA - SORTARE ==========\n\n");
    printf("%-15s %-25s %-25s\n", "N", "Selection Sort (ms)", "Merge Sort (ms)");
    printf("-----------------------------------------------------------------\n");
    
    int sizes[] = {100, 1000, 10000, 100000};
    
    for (int idx = 0; idx < 4; idx++) {
        int n = sizes[idx];
        int* arr = (int*)malloc(n * sizeof(int));
        for (int i = 0; i < n; i++) {
            arr[i] = rand() % 100000;
        }
        
        // Selection Sort
        int* arrCopy = copyArray(arr, n);
        double timeSel = 0;
        selectionSort(arrCopy, n, &timeSel);
        free(arrCopy);
        
        // Merge Sort
        arrCopy = copyArray(arr, n);
        double timeMerge = 0;
        mergeSort(arrCopy, n, &timeMerge);
        free(arrCopy);
        
        printf("%-15d %-25.3f %-25.3f\n", n, timeSel, timeMerge);
        
        free(arr);
    }
    
    printf("\n========== ANALIZA EMPIRICA - CAUTARE ==========\n\n");
    printf("%-15s %-25s %-25s\n", "N", "Linear Search (us)", "Binary Search (us)");
    printf("-----------------------------------------------------------------\n");
    
    for (int idx = 0; idx < 4; idx++) {
        int n = sizes[idx];
        int* arr = (int*)malloc(n * sizeof(int));
        for (int i = 0; i < n; i++) {
            arr[i] = rand() % 100000;
        }
        
        // Sortam pentru binary search
        double temp;
        mergeSort(arr, n, &temp);
        
        double totalLinear = 0, totalBinary = 0;
        
        for (int k = 0; k < 10000; k++) {
            int target = rand() % 100000;
            double timeL = 0, timeB = 0;
            linearSearch(arr, n, target, &timeL);
            binarySearch(arr, n, target, &timeB);
            totalLinear += timeL;
            totalBinary += timeB;
        }
        
        printf("%-15d %-25.3f %-25.3f\n", n, totalLinear / 10000, totalBinary / 10000);
        
        free(arr);
    }
    
    printf("\n========== ANALIZA EMPIRICA - FIBONACCI ==========\n\n");
    printf("%-20s %-50s %s\n", "N", "Fibonacci", "Timp (ms)");
    printf("--------------------------------------------------------------------------------\n");
    
    int fibSizes[] = {50, 100, 1000, 10000, 100000, 1000000};
    
    for (int idx = 0; idx < 6; idx++) {
        int n = fibSizes[idx];
        
        clock_t start = clock();
        char* fibValue = fibonacci(n);
        clock_t end = clock();
        double timeTaken = (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;
        
        printf("%-20d ", n);
        if (fibValue != NULL) {
            int len = strlen(fibValue);
            if (len > 45) {
                printf("%-50s ", "(numar foarte mare)");
            } else {
                printf("%-50s ", fibValue);
            }
            free(fibValue);
        } else {
            printf("%-50s ", "Eroare la calcul");
        }
        printf("%.3f\n", timeTaken);
    }
}

// ==================== MENIU PRINCIPAL ====================

int main() {
    srand(time(NULL));
    
    int* arr = NULL;
    int n = 0;
    int choice;
    
    do {
        printf("\n========== MENIU PRINCIPAL ==========\n");
        printf("1. Initializare tablou cu numere aleatorii\n");
        printf("2. Afisare tablou\n");
        printf("3. Eliberare memorie\n");
        printf("4. Sortare (Selection Sort) + masurare timp\n");
        printf("5. Sortare (Merge Sort) + masurare timp\n");
        printf("6. Cautare (Linear Search) + masurare timp\n");
        printf("7. Cautare (Binary Search) + masurare timp\n");
        printf("8. Calcul Fibonacci\n");
        printf("9. Analiza empirica completa\n");
        printf("0. Iesire\n");
        printf("Alege optiunea: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1: {
                printf("Introduceti dimensiunea tabloului: ");
                scanf("%d", &n);
                initArray(&arr, n);
                printf("Tabloul a fost initializat cu %d elemente aleatorii!\n", n);
                break;
            }
            case 2: {
                if (arr == NULL) {
                    printf("Tabloul nu a fost initializat! Selectati optiunea 1 mai intai.\n");
                } else {
                    displayArray(arr, n);
                }
                break;
            }
            case 3: {
                freeArray(&arr);
                n = 0;
                break;
            }
            case 4: {
                if (arr == NULL) {
                    printf("Tabloul nu a fost initializat! Selectati optiunea 1 mai intai.\n");
                } else {
                    int* arrCopy = copyArray(arr, n);
                    double timeTaken = 0;
                    selectionSort(arrCopy, n, &timeTaken);
                    printf("Sortare realizata cu Selection Sort in %.3f ms\n", timeTaken);
                    free(arrCopy);
                }
                break;
            }
            case 5: {
                if (arr == NULL) {
                    printf("Tabloul nu a fost initializat! Selectati optiunea 1 mai intai.\n");
                } else {
                    int* arrCopy = copyArray(arr, n);
                    double timeTaken = 0;
                    mergeSort(arrCopy, n, &timeTaken);
                    printf("Sortare realizata cu Merge Sort in %.3f ms\n", timeTaken);
                    free(arrCopy);
                }
                break;
            }
            case 6: {
                if (arr == NULL) {
                    printf("Tabloul nu a fost initializat! Selectati optiunea 1 mai intai.\n");
                } else {
                    int target;
                    printf("Introduceti numarul de cautat: ");
                    scanf("%d", &target);
                    double timeTaken = 0;
                    int pos = linearSearch(arr, n, target, &timeTaken);
                    if (pos != -1) {
                        printf("Element gasit la pozitia %d in %.3f microsecunde\n", pos, timeTaken);
                    } else {
                        printf("Element negasit! Timp cautare: %.3f microsecunde\n", timeTaken);
                    }
                }
                break;
            }
            case 7: {
                if (arr == NULL) {
                    printf("Tabloul nu a fost initializat! Selectati optiunea 1 mai intai.\n");
                } else {
                    int target;
                    printf("Introduceti numarul de cautat: ");
                    scanf("%d", &target);
                    
                    int* arrCopy = copyArray(arr, n);
                    double temp;
                    mergeSort(arrCopy, n, &temp);
                    
                    double timeTaken = 0;
                    int pos = binarySearch(arrCopy, n, target, &timeTaken);
                    if (pos != -1) {
                        printf("Element gasit la pozitia %d in %.3f microsecunde\n", pos, timeTaken);
                    } else {
                        printf("Element negasit! Timp cautare: %.3f microsecunde\n", timeTaken);
                    }
                    free(arrCopy);
                }
                break;
            }
            case 8: {
                int pos;
                printf("Introduceti pozitia N (0 - 1000000): ");
                scanf("%d", &pos);
                if (pos < 0) {
                    printf("Pozitia trebuie sa fie >= 0!\n");
                } else {
                    clock_t start = clock();
                    char* result = fibonacci(pos);
                    clock_t end = clock();
                    double timeTaken = (double)(end - start) * 1000.0 / CLOCKS_PER_SEC;
                    
                    if (result != NULL) {
                        printf("Fibonacci(%d) = ", pos);
                        int len = strlen(result);
                        if (len > 100) {
                            for (int i = 0; i < 100; i++) {
                                printf("%c", result[i]);
                            }
                            printf("... (total %d cifre)\n", len);
                        } else {
                            printf("%s\n", result);
                        }
                        printf("Timp calcul: %.3f ms\n", timeTaken);
                        free(result);
                    } else {
                        printf("Eroare la calculul Fibonacci!\n");
                    }
                }
                break;
            }
            case 9: {
                runEmpiricalAnalysis();
                break;
            }
            case 0: {
                freeArray(&arr);
                printf("La revedere!\n");
                break;
            }
            default: {
                printf("Optiune invalida!\n");
                break;
            }
        }
    } while (choice != 0);
    
    return 0;
}