// Name: Muhammad Rayan Zulfiqar
// CMS ID: 543021
// Section: BSCS - D
// Lab 12 - Task 4: Quick Sort with Lomuto Partitioning

#include <iostream>
using namespace std;

long long comparisons = 0;
int arraySize = 0;
int* fullArray = nullptr;
bool traceFirst = false;

void printArray(int arr[], int n, int mark = -1)
{
    cout << "{";
    for (int i = 0; i < n; i++)
    {
        if (i == mark) cout << "[" << arr[i] << "]";
        else cout << arr[i];
        cout << (i < n - 1 ? ", " : "");
    }
    cout << "}";
}

// Lomuto partition
int partition(int arr[], int low, int high)
{
    int pivot = arr[high];
    int i = low - 1;

    if (traceFirst)
        cout << "  Trace of first partition: low = " << low << ", high = " << high
             << ", pivot = " << pivot << ", i = " << i << endl;

    for (int j = low; j <= high - 1; j++)
    {
        comparisons++;
        if (arr[j] <= pivot)
        {
            i++;
            int t = arr[i]; arr[i] = arr[j]; arr[j] = t;
        }
        if (traceFirst)
        {
            cout << "    j = " << j << ", i = " << i << " : ";
            printArray(arr, arraySize);
            cout << endl;
        }
    }

    int t = arr[i + 1]; arr[i + 1] = arr[high]; arr[high] = t;
    traceFirst = false;
    return i + 1;
}

// Recursive quick sort
void quickSort(int arr[], int low, int high)
{
    if (low < high)
    {
        int p = partition(arr, low, high);

        cout << "  After partition: ";
        printArray(fullArray, arraySize, p);
        cout << "  pivot = " << arr[p] << ", index = " << p
             << ", left = [" << low << ", " << p - 1 << "]"
             << ", right = [" << p + 1 << ", " << high << "]" << endl;

        quickSort(arr, low, p - 1);
        quickSort(arr, p + 1, high);
    }
}

// Test helper
void runTest(const char* name, const int input[], int n, bool trace = false)
{
    int arr[10];
    for (int i = 0; i < n; i++) arr[i] = input[i];
    comparisons = 0;
    arraySize = n;
    fullArray = arr;
    traceFirst = trace;

    cout << "Quick Sort - " << name << endl;
    cout << "  Input : ";
    printArray(arr, n);
    cout << endl;

    quickSort(arr, 0, n - 1);

    cout << "  Output: ";
    printArray(arr, n);
    cout << "\n  Comparisons = " << comparisons << "\n\n";
}

int main()
{
    int example[]  = {6, 2, 4, 5, 3};
    int mixed[]    = {6, 2, 4, 5, 1};
    int sorted[]   = {1, 2, 4, 5, 6};
    int reversed[] = {6, 5, 4, 2, 1};
    int asc[]      = {1, 2, 3, 4, 5};
    int desc[]     = {5, 4, 3, 2, 1};
    int same[]     = {3, 3, 3, 3, 3};
    int repeated[] = {4, -1, 4, 2, -1};
    int single[]   = {7};
    int empty[1]   = {0};

    runTest("Example {6, 2, 4, 5, 3}", example, 5, true);
    runTest("Mixed order", mixed, 5);
    runTest("Already sorted", sorted, 5);
    runTest("Reverse sorted", reversed, 5);
    runTest("Sorted {1..5}", asc, 5);
    runTest("Reverse {5..1}", desc, 5);
    runTest("All equal", same, 5);
    runTest("Repeated and negative", repeated, 5);
    runTest("Single element", single, 1);
    runTest("Empty (n = 0)", empty, 0);
    return 0;
}

/*
 Question: Why can this pivot rule give an empty partition on one side
 and n - 1 elements on the other?
 Answer:
 The pivot is always the last element. If it is the largest value (sorted
 input) or the smallest value (reverse sorted input), or all values are
 equal, every other element falls on one side of the pivot. One range then
 holds n - 1 elements and the other is empty.

 Question: Do the recursive ranges still become smaller?
 Answer:
 Yes. The pivot is excluded each time, so every recursive call has at
 least one element fewer than its parent call, until low >= high.

 Viva 1: Does one partition call sort the entire array?
 Answer:
 No. It only places the pivot in its final position, with values <= pivot
 on its left and values > pivot on its right. Both sides are still unsorted.

 Viva 2: Why must the pivot be excluded from both recursive calls?
 Answer:
 It is already in its final sorted position. Including it is unnecessary,
 and in the unbalanced case a range could stay the same size and the
 recursion would never end.

 Viva 3: Why can quick sort take O(n^2) time with this pivot rule?
 Answer:
 For sorted, reverse sorted or all-equal input, each partition removes
 only the pivot. The comparisons are (n-1) + (n-2) + ... + 1 = n(n-1)/2,
 which is O(n^2), and the recursion depth becomes n.
*/

/*
 Testing and Comparison

 Element comparisons:
 Input      Bubble  Opt. Bubble  Selection  Insertion  Quick
 Mixed        10        10          10          9        10
 Sorted       10         4          10          4        10
 Reverse      10        10          10         10        10

 Question: Which algorithms benefit from sorted input?
 Answer:
 Optimized bubble sort and insertion sort both drop to n - 1 comparisons
 (O(n)). Normal bubble and selection sort do the same work every time.
 Quick sort with a last-element pivot gets its worst case on sorted input.

 Question: Compare best and worst case time, stability and auxiliary space.
 Answer:
 Algorithm        Best        Worst    Stable  Extra space
 Bubble (normal)  O(n^2)      O(n^2)   Yes     O(1)
 Bubble (opt.)    O(n)        O(n^2)   Yes     O(1)
 Selection        O(n^2)      O(n^2)   No      O(1)
 Insertion        O(n)        O(n^2)   Yes     O(1)
 Quick (Lomuto)   O(n log n)  O(n^2)   No      O(log n) recursion stack
                                               at best, O(n) at worst

 Swaps and shifts (kept as separate measures):
 Bubble swaps: mixed 7, sorted 0, reverse 10
 Selection swaps: mixed 1, sorted 0, reverse 2
 Insertion shifts: mixed 7, sorted 0, reverse 10
*/
