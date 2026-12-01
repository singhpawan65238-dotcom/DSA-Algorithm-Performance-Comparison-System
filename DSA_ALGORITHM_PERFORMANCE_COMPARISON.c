#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char name[25];
    long long comparisons;
    long long swaps;
    double time_ms;
} Metrics;

void copyArray(int src[], int dest[], int n) {
    memcpy(dest, src, n * sizeof(int));
}

void generateRandomArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100000;
    }
}

// 1. Bubble Sort
void bubbleSort(int arr[], int n, Metrics *m) {
    strcpy(m->name, "Bubble Sort");
    m->comparisons = 0;
    m->swaps = 0;

    clock_t start = clock();
    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < n - i - 1; j++) {
            m->comparisons++;
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                m->swaps++;
                swapped = 1;
            }
        }
        if (!swapped) break;
    }
    clock_t end = clock();
    m->time_ms = ((double)(end - start) / CLOCKS_PER_SEC) * 1000.0;
}

// 2. Selection Sort
void selectionSort(int arr[], int n, Metrics *m) {
    strcpy(m->name, "Selection Sort");
    m->comparisons = 0;
    m->swaps = 0;

    clock_t start = clock();
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            m->comparisons++;
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            int temp = arr[i];
            arr[i] = arr[min_idx];
            arr[min_idx] = temp;
            m->swaps++;
        }
    }
    clock_t end = clock();
    m->time_ms = ((double)(end - start) / CLOCKS_PER_SEC) * 1000.0;
}

// 3. Insertion Sort
void insertionSort(int arr[], int n, Metrics *m) {
    strcpy(m->name, "Insertion Sort");
    m->comparisons = 0;
    m->swaps = 0;

    clock_t start = clock();
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0) {
            m->comparisons++;
            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                m->swaps++; // Counting shifts as swaps/moves
                j--;
            } else {
                break;
            }
        }
        arr[j + 1] = key;
    }
    clock_t end = clock();
    m->time_ms = ((double)(end - start) / CLOCKS_PER_SEC) * 1000.0;
}

// 4. Quick Sort Helper & Main Function
int partition(int arr[], int low, int high, Metrics *m) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        m->comparisons++;
        if (arr[j] < pivot) {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            m->swaps++;
        }
    }
    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    m->swaps++;
    return i + 1;
}

void quickSortRecursive(int arr[], int low, int high, Metrics *m) {
    if (low < high) {
        int pi = partition(arr, low, high, m);
        quickSortRecursive(arr, low, pi - 1, m);
        quickSortRecursive(arr, pi + 1, high, m);
    }
}

void quickSort(int arr[], int n, Metrics *m) {
    strcpy(m->name, "Quick Sort");
    m->comparisons = 0;
    m->swaps = 0;

    clock_t start = clock();
    quickSortRecursive(arr, 0, n - 1, m);
    clock_t end = clock();
    m->time_ms = ((double)(end - start) / CLOCKS_PER_SEC) * 1000.0;
}

// Display Comparison Table
void printReport(Metrics results[], int count, int n) {
    printf("\n=====================================================================\n");
    printf("   PERFORMANCE COMPARISON REPORT (Input Size N = %d)\n", n);
    printf("=====================================================================\n");
    printf("%-18s | %-15s | %-15s | %-12s\n", "Algorithm", "Comparisons", "Swaps/Shifts", "Time (ms)");
    printf("---------------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-18s | %-15lld | %-15lld | %-12.4f\n",
               results[i].name,
               results[i].comparisons,
               results[i].swaps,
               results[i].time_ms);
    }
    printf("=====================================================================\n");
}

int main() {
    int n;
    srand(time(NULL));

    printf("Enter number of elements to test (e.g., 5000, 10000, 25000): ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid input size.\n");
        return 1;
    }

    int *master = (int *)malloc(n * sizeof(int));
    int *temp = (int *)malloc(n * sizeof(int));
    if (!master || !temp) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    generateRandomArray(master, n);
    Metrics results[4];

    // Run each algorithm on a fresh copy of master
    copyArray(master, temp, n);
    bubbleSort(temp, n, &results[0]);

    copyArray(master, temp, n);
    selectionSort(temp, n, &results[1]);

    copyArray(master, temp, n);
    insertionSort(temp, n, &results[2]);

    copyArray(master, temp, n);
    quickSort(temp, n, &results[3]);

    printReport(results, 4, n);

    free(master);
    free(temp);
    return 0;
}