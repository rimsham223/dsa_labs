/*
 * Name    : Rimsha Mahmood
 * Reg No  : 455080
 * Section : BSCS-15E
 * Lab 12  - Task 3: Insertion Sort
 * Course  : CS - Data Structures and Algorithms
 * Notes   : Written by me. No library sorting functions are used.
 *
 * HAND TRACE of {6, 2, 4, 5, 1}  (sorted prefix | rest)
 *  i=1 key=2 : 6>2 shift 6                       -> [2, 6, 4, 5, 1]  (1 cmp, 1 shift)
 *  i=2 key=4 : 6>4 shift 6, 2>4 false stop       -> [2, 4, 6, 5, 1]  (2 cmp, 1 shift)
 *  i=3 key=5 : 6>5 shift 6, 4>5 false stop       -> [2, 4, 5, 6, 1]  (2 cmp, 1 shift)
 *  i=4 key=1 : shift 6,5,4,2 then j = -1 stops   -> [1, 2, 4, 5, 6]  (4 cmp, 4 shifts)
 *  Total: 9 comparisons, 7 shifts.
 */
#include <iostream>
using namespace std;

long long comparisons = 0;   // arr[j] > key evaluations (incl. the failing one)
long long shifts      = 0;   // copies arr[j] -> arr[j+1] (placing the key is NOT a shift)
bool trace = true;

void printArray(const int a[], int n) {
    cout << "[";
    for (int i = 0; i < n; i++) cout << a[i] << (i < n - 1 ? ", " : "");
    cout << "]";
}

void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        long long shiftedNow = 0;
        while (j >= 0) {                 // check j >= 0 BEFORE touching arr[j]
            comparisons++;
            if (arr[j] > key) {          // strict '>' keeps equal keys in original order
                arr[j + 1] = arr[j];     // shift right
                shifts++; shiftedNow++;
                j--;
            } else break;                // failed comparison stops the loop
        }
        arr[j + 1] = key;                // place key in the gap
        if (trace) {
            cout << "  i=" << i << " key=" << key << " shifts=" << shiftedNow << " -> ";
            printArray(arr, n); cout << endl;
        }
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
    int* work = new int[n > 0 ? n : 1];
    for (int i = 0; i < n; i++) work[i] = src[i];
    comparisons = shifts = 0;
    cout << label << "\n  Input : "; printArray(src, n); cout << endl;
    insertionSort(work, n);
    cout << "  Output: "; printArray(work, n);
    cout << "\n  Comparisons = " << comparisons << ", Shifts = " << shifts
         << ", Sorted = " << (isSorted(work, n) ? "YES" : "NO")
         << ", Frequencies kept = " << (sameFrequencies(src, work, n) ? "YES" : "NO") << "\n\n";
    delete[] work;
}

// ---- Stability demo: sort (key, id) pairs by key only, using '>' vs '>=' ----
struct Item { int key; char id; };
void insertionItems(Item a[], int n, bool strict) {
    for (int i = 1; i < n; i++) {
        Item k = a[i]; int j = i - 1;
        while (j >= 0 && (strict ? a[j].key > k.key : a[j].key >= k.key)) { a[j + 1] = a[j]; j--; }
        a[j + 1] = k;
    }
}
void stabilityDemo() {
    cout << "Stability demo, keys {3a, 1b, 3c, 2d} sorted by key:\n";
    for (int mode = 1; mode >= 0; mode--) {
        Item a[] = {{3,'a'}, {1,'b'}, {3,'c'}, {2,'d'}};
        insertionItems(a, 4, mode == 1);
        cout << "  using " << (mode ? "arr[j] >  key" : "arr[j] >= key") << " : ";
        for (int i = 0; i < 4; i++) cout << a[i].key << a[i].id << " ";
        cout << (mode ? "(3a before 3c: stable)" : "(3c before 3a: NOT stable)") << "\n";
    }
    cout << endl;
}

int main() {
    cout << "===== TASK 3: INSERTION SORT =====\n\n";
    int mixed[] = {6, 2, 4, 5, 1}, sorted[] = {1, 2, 4, 5, 6};
    int rev[] = {6, 5, 4, 2, 1}, nearly[] = {1, 2, 4, 3, 5};
    runTest("Mixed {6,2,4,5,1}  (compare with hand trace above)", mixed, 5);
    runTest("Sorted {1,2,4,5,6}", sorted, 5);
    runTest("Reverse sorted {6,5,4,2,1}", rev, 5);
    runTest("Nearly sorted {1,2,4,3,5}", nearly, 5);

    cout << "Explanations:\n"
         << " - Sorted input needs 0 shifts: every key is >= the last element of the sorted prefix,\n"
         << "   so the first comparison fails and the key stays where it is (n-1 comparisons only).\n"
         << " - Nearly sorted input is fast because each key only moves past the few elements that\n"
         << "   are out of place; total work is about n + (number of inversions).\n"
         << " - Using arr[j] > key (not >=) means an equal element is never jumped over, so equal\n"
         << "   keys keep their original relative order -> insertion sort is stable.\n\n";
    stabilityDemo();

    trace = false;
    cout << "---------- Full test suite (no trace) ----------\n";
    int t4[] = {4, -1, 4, 2, -1}, t5[] = {7};
    int zeroArr[1] = {0};
    runTest("Mixed", mixed, 5);
    runTest("Already sorted", sorted, 5);
    runTest("Reverse sorted", rev, 5);
    runTest("Repeated/negative", t4, 5);
    runTest("Single element", t5, 1);
    runTest("Empty (n = 0)", zeroArr, 0);
    return 0;
}
