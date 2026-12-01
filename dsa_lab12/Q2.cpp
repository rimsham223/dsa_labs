/*
 * Name    : Rimsha Mahmood
 * Reg No  : 455080
 * Section : BSCS-15E
 * Lab 12  - Task 2: Selection Sort Revision
 * Course  : CS - Data Structures and Algorithms
 * Notes   : Written by me. No library sorting functions are used.
 */
#include <iostream>
using namespace std;

long long comparisons = 0, swapCount = 0;
bool trace = true;

void printArray(const int a[], int n) {
    cout << "[";
    for (int i = 0; i < n; i++) cout << a[i] << (i < n - 1 ? ", " : "");
    cout << "]";
}

void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {          // search unsorted portion
            comparisons++;
            if (arr[j] < arr[minIdx]) minIdx = j;
        }
        if (minIdx != i) {                          // swap only if needed
            int t = arr[i]; arr[i] = arr[minIdx]; arr[minIdx] = t;
            swapCount++;
            if (trace) { cout << "  Pass " << i + 1 << " (min at index " << minIdx << ", swapped): "; }
        } else {
            if (trace) { cout << "  Pass " << i + 1 << " (min already at index " << i << ", no swap): "; }
        }
        if (trace) { printArray(arr, n); cout << endl; }
    }
}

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

void runTest(const char* label, const int src[], int n) {
    int* work = new int[n > 0 ? n : 1];       // fresh copy every time
    for (int i = 0; i < n; i++) work[i] = src[i];
    comparisons = swapCount = 0;
    cout << label << "\n  Input : "; printArray(src, n); cout << endl;
    selectionSort(work, n);
    cout << "  Output: "; printArray(work, n);
    cout << "\n  Comparisons = " << comparisons << ", Swaps = " << swapCount
         << ", Sorted = " << (isSorted(work, n) ? "YES" : "NO")
         << ", Frequencies kept = " << (sameFrequencies(src, work, n) ? "YES" : "NO") << "\n\n";
    delete[] work;
}

int main() {
    cout << "===== TASK 2: SELECTION SORT =====\n\n";
    int a[] = {6, 2, 4, 5, 1};
    int b[] = {1, 2, 4, 5, 6};
    runTest("Mixed {6,2,4,5,1}", a, 5);
    runTest("Sorted {1,2,4,5,6}", b, 5);
    cout << "Note: selection sort always does n(n-1)/2 = 10 comparisons for n = 5, even on sorted\n"
         << "input, because it must scan the whole unsorted portion to be sure of the minimum.\n\n";

    trace = false;
    cout << "---------- Full test suite (no trace) ----------\n";
    int t3[] = {6, 5, 4, 2, 1}, t4[] = {4, -1, 4, 2, -1}, t5[] = {7};
    int zeroArr[1] = {0};
    runTest("Reverse sorted",    t3, 5);
    runTest("Repeated/negative", t4, 5);
    runTest("Single element",    t5, 1);
    runTest("Empty (n = 0)",     zeroArr, 0);
    return 0;
}
