/*
 * Name    : Rimsha Mahmood
 * Reg No  : 455080
 * Section : BSCS-15E
 * Lab 12  - Task 4: Quick Sort with Lomuto Partitioning
 * Course  : CS - Data Structures and Algorithms
 */
#include <iostream>
using namespace std;

long long comparisons = 0;   // comparisons of arr[j] with the pivot
bool trace = true;           // print after every partition
bool stepTrace = false;      // step-by-step trace of one partition call

void printArray(const int a[], int n) {
    cout << "[";
    for (int i = 0; i < n; i++) cout << a[i] << (i < n - 1 ? ", " : "");
    cout << "]";
}
// prints the array with the pivot at index p marked as <value>
void printMarked(const int a[], int n, int p) {
    cout << "[";
    for (int i = 0; i < n; i++) {
        if (i == p) cout << "<" << a[i] << ">"; else cout << a[i];
        if (i < n - 1) cout << ", ";
    }
    cout << "]";
}
void printRange(int lo, int hi) {
    if (lo > hi) cout << "empty (" << lo << ".." << hi << ")";
    else cout << "[" << lo << ".." << hi << "]";
}

int gN = 0;                  // array size, only used for printing

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    if (stepTrace)
        cout << "    low=" << low << " high=" << high << " pivot=" << pivot << " i=" << i << endl;
    for (int j = low; j <= high - 1; j++) {
        comparisons++;
        int vj = arr[j];                 // value being compared (before any swap)
        bool le = (vj <= pivot);
        if (le) {
            i++;
            int t = arr[i]; arr[i] = arr[j]; arr[j] = t;
        }
        if (stepTrace) {
            cout << "    j=" << j << " arr[j]=" << vj
                 << (le ? " <= " : " >  ") << pivot << (le ? " -> i++, swap" : " -> skip")
                 << "  i=" << i << "  array=";
            printArray(arr, gN); cout << endl;
        }
    }
    int t = arr[i + 1]; arr[i + 1] = arr[high]; arr[high] = t;   // put pivot in place
    if (stepTrace) {
        cout << "    final swap arr[i+1=" << i + 1 << "] <-> arr[high=" << high << "]  array=";
        printArray(arr, gN); cout << endl;
    }
    return i + 1;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int p = partition(arr, low, high);
        if (trace) {
            cout << "  partition(" << low << "," << high << "): pivot value=" << arr[p]
                 << ", pivot index=" << p << "  array=";
            printMarked(arr, gN, p);
            cout << "\n      left range : "; printRange(low, p - 1);
            cout << "   right range: "; printRange(p + 1, high); cout << endl;
        }
        quickSort(arr, low, p - 1);      // pivot excluded
        quickSort(arr, p + 1, high);     // pivot excluded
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

void runTest(const char* label, const int src[], int n, bool firstStepTrace = false) {
    int* work = new int[n > 0 ? n : 1];
    for (int i = 0; i < n; i++) work[i] = src[i];
    comparisons = 0; gN = n;
    cout << label << "\n  Input : "; printArray(src, n); cout << endl;
    if (firstStepTrace) {                      // trace only the first (top-level) partition
        cout << "  --- Step trace of FIRST partition ---\n";
        int* tmp = new int[n];
        for (int i = 0; i < n; i++) tmp[i] = src[i];
        long long saved = comparisons;
        stepTrace = true; int p = partition(tmp, 0, n - 1); stepTrace = false;
        cout << "    returned p=" << p << "\n  --- Full recursive sort ---\n";
        comparisons = saved; delete[] tmp;
    }
    quickSort(work, 0, n - 1);                 // n = 0 gives low=0, high=-1: returns at once
    cout << "  Output: "; printArray(work, n);
    cout << "\n  Comparisons = " << comparisons
         << ", Sorted = " << (isSorted(work, n) ? "YES" : "NO")
         << ", Frequencies kept = " << (sameFrequencies(src, work, n) ? "YES" : "NO") << "\n\n";
    delete[] work;
}

int main() {
    cout << "===== TASK 4: QUICK SORT (LOMUTO) =====\n\n";
    int a[] = {6, 2, 4, 5, 3};
    runTest("Main trace {6,2,4,5,3}", a, 5, true);

    int s[] = {1, 2, 3, 4, 5}, r[] = {5, 4, 3, 2, 1}, e[] = {3, 3, 3, 3, 3};
    runTest("Sorted {1,2,3,4,5}", s, 5);
    runTest("Reverse {5,4,3,2,1}", r, 5);
    runTest("All equal {3,3,3,3,3}", e, 5);

    cout << "Explanations:\n"
         << " - With pivot = arr[high], sorted input (every element < pivot) sends all n-1 elements\n"
         << "   to the left and none to the right; reverse input (pivot is the minimum) gives an empty\n"
         << "   left side and n-1 on the right; all-equal input does the same as sorted since <= pivot.\n"
         << " - Ranges still shrink: the pivot is removed each time, so the sizes are at most n-1.\n"
         << " - Viva: (1) No, one partition only places the pivot at its final index and splits the\n"
         << "   rest. (2) The pivot is already in its final position, so including it would waste work\n"
         << "   and (with p-1 / p+1 omitted) could recurse on the same range forever. (3) Unbalanced\n"
         << "   splits give n-1 + n-2 + ... + 1 = n(n-1)/2 comparisons = O(n^2).\n\n";

    trace = false;
    cout << "---------- Full test suite (no trace) ----------\n";
    int t1[] = {6, 2, 4, 5, 1}, t2[] = {1, 2, 4, 5, 6}, t3[] = {6, 5, 4, 2, 1};
    int t4[] = {4, -1, 4, 2, -1}, t5[] = {7};
    int zeroArr[1] = {0};
    runTest("Mixed", t1, 5);
    runTest("Already sorted", t2, 5);
    runTest("Reverse sorted", t3, 5);
    runTest("Repeated/negative", t4, 5);
    runTest("Single element", t5, 1);
    runTest("Empty (n = 0)", zeroArr, 0);
    return 0;
}
