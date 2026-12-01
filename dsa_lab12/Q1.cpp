/*
 * Name    : Rimsha Mahmood
 * Reg No  : 455080
 * Section : BSCS-15E
 * Lab 12  - Task 1: Bubble Sort Revision (normal + optimized)
 * Course  : CS - Data Structures and Algorithms
 * Notes   : Written by me. No library sorting functions are used.
 */
#include <iostream>
using namespace std;

long long comparisons = 0;   // comparisons between data values
long long swapCount   = 0;   // actual swaps
bool trace = true;           // print array after each pass

void printArray(const int a[], int n) {
    cout << "[";
    for (int i = 0; i < n; i++) cout << a[i] << (i < n - 1 ? ", " : "");
    cout << "]";
}

// ---------- Normal bubble sort: always n-1 passes ----------
void bubbleSort(int arr[], int n) {
    for (int pass = 0; pass < n - 1; pass++) {
        for (int j = 0; j < n - 1 - pass; j++) {      // shrinking unsorted part
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                int t = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = t;
                swapCount++;
            }
        }
        if (trace) { cout << "  Pass " << pass + 1 << ": "; printArray(arr, n); cout << endl; }
    }
}

// ---------- Optimized: stop after a pass with no swaps ----------
void bubbleSortOptimized(int arr[], int n) {
    for (int pass = 0; pass < n - 1; pass++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - pass; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                int t = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = t;
                swapCount++;
                swapped = true;
            }
        }
        if (trace) { cout << "  Pass " << pass + 1 << ": "; printArray(arr, n); cout << endl; }
        if (!swapped) {
            if (trace) cout << "  No swaps in this pass -> array already sorted, stopping early.\n";
            break;
        }
    }
}

// ---------- helpers for testing ----------
bool isSorted(const int a[], int n) {
    for (int i = 0; i + 1 < n; i++) if (a[i] > a[i + 1]) return false;
    return true;
}
int countVal(const int a[], int n, int v) {
    int c = 0; for (int i = 0; i < n; i++) if (a[i] == v) c++; return c;
}
bool sameFrequencies(const int a[], const int b[], int n) {
    for (int i = 0; i < n; i++) if (countVal(a, n, a[i]) != countVal(b, n, a[i])) return false;
    return true;
}

void runTest(const char* label, const int src[], int n, bool optimized) {
    int* work = new int[n > 0 ? n : 1];       // valid allocation even when n = 0
    for (int i = 0; i < n; i++) work[i] = src[i];
    comparisons = swapCount = 0;
    cout << label << (optimized ? "  [OPTIMIZED]" : "  [NORMAL]") << "\n  Input : ";
    printArray(src, n); cout << endl;
    if (optimized) bubbleSortOptimized(work, n); else bubbleSort(work, n);
    cout << "  Output: "; printArray(work, n);
    cout << "\n  Comparisons = " << comparisons << ", Swaps = " << swapCount
         << ", Sorted = " << (isSorted(work, n) ? "YES" : "NO")
         << ", Frequencies kept = " << (sameFrequencies(src, work, n) ? "YES" : "NO") << "\n\n";
    delete[] work;
}

int main() {
    cout << "===== TASK 1: BUBBLE SORT =====\n\n";
    int a[] = {6, 2, 4, 5, 1};
    int b[] = {1, 2, 4, 5, 6};
    runTest("Mixed {6,2,4,5,1}", a, 5, false);
    runTest("Mixed {6,2,4,5,1}", a, 5, true);
    runTest("Sorted {1,2,4,5,6}", b, 5, false);
    runTest("Sorted {1,2,4,5,6}", b, 5, true);

    cout << "Why the optimized version stops early:\n"
         << "  On sorted input the first pass makes 0 swaps (swapped stays false). A pass with no\n"
         << "  swaps means every adjacent pair is in order, so the array is sorted and the remaining\n"
         << "  passes would only repeat useless comparisons. Optimized = 4 comparisons (1 pass),\n"
         << "  normal = 10 comparisons (4 passes).\n\n";

    // ---- full test suite (trace off) ----
    trace = false;
    cout << "---------- Full test suite (no trace) ----------\n";
    int t1[] = {6, 2, 4, 5, 1}, t2[] = {1, 2, 4, 5, 6}, t3[] = {6, 5, 4, 2, 1};
    int t4[] = {4, -1, 4, 2, -1}, t5[] = {7};
    int zeroArr[1] = {0};   // valid array, only n = 0 elements are used
    for (int opt = 0; opt < 2; opt++) {
        runTest("Mixed",            t1, 5, opt);
        runTest("Already sorted",   t2, 5, opt);
        runTest("Reverse sorted",   t3, 5, opt);
        runTest("Repeated/negative",t4, 5, opt);
        runTest("Single element",   t5, 1, opt);
        runTest("Empty (n = 0)",    zeroArr, 0, opt);
    }
    return 0;
}
