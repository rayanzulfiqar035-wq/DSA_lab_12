// Name: Muhammad Rayan Zulfiqar
// CMS ID: 543021
// Section: BSCS - D
// Lab 12 - Task 1: Bubble Sort Revision

#include <iostream>
using namespace std;

long long comparisons = 0, swaps = 0;

void printArray(int arr[], int n)
{
    cout << "{";
    for (int i = 0; i < n; i++)
        cout << arr[i] << (i < n - 1 ? ", " : "");
    cout << "}";
}

// Normal bubble sort
void bubbleSort(int arr[], int n)
{
    for (int pass = 0; pass < n - 1; pass++)
    {
        for (int j = 0; j < n - 1 - pass; j++)
        {
            comparisons++;
            if (arr[j] > arr[j + 1])
            {
                int t = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = t;
                swaps++;
            }
        }
        cout << "  Pass " << pass + 1 << ": ";
        printArray(arr, n);
        cout << endl;
    }
}

// Optimized bubble sort
void bubbleSortOptimized(int arr[], int n)
{
    for (int pass = 0; pass < n - 1; pass++)
    {
        bool swapped = false;
        for (int j = 0; j < n - 1 - pass; j++)
        {
            comparisons++;
            if (arr[j] > arr[j + 1])
            {
                int t = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = t;
                swaps++;
                swapped = true;
            }
        }
        cout << "  Pass " << pass + 1 << ": ";
        printArray(arr, n);
        cout << endl;
        if (!swapped)
        {
            cout << "  No swaps in this pass -> stopping early" << endl;
            break;
        }
    }
}

// Test helper
void runTest(const char* name, const int input[], int n, bool optimized)
{
    int arr[10];
    for (int i = 0; i < n; i++) arr[i] = input[i];
    comparisons = swaps = 0;

    cout << (optimized ? "Optimized Bubble Sort" : "Normal Bubble Sort") << " - " << name << endl;
    cout << "  Input : ";
    printArray(arr, n);
    cout << endl;

    if (optimized) bubbleSortOptimized(arr, n);
    else bubbleSort(arr, n);

    cout << "  Output: ";
    printArray(arr, n);
    cout << "\n  Comparisons = " << comparisons << ", Swaps = " << swaps << "\n\n";
}

int main()
{
    int mixed[]    = {6, 2, 4, 5, 1};
    int sorted[]   = {1, 2, 4, 5, 6};
    int reversed[] = {6, 5, 4, 2, 1};
    int repeated[] = {4, -1, 4, 2, -1};
    int single[]   = {7};
    int empty[1]   = {0};

    for (int v = 0; v < 2; v++)
    {
        bool opt = (v == 1);
        runTest("Mixed order", mixed, 5, opt);
        runTest("Already sorted", sorted, 5, opt);
        runTest("Reverse sorted", reversed, 5, opt);
        runTest("Repeated and negative", repeated, 5, opt);
        runTest("Single element", single, 1, opt);
        runTest("Empty (n = 0)", empty, 0, opt);
    }
    return 0;
}

/*
 Question: Why does the optimized version stop early on {1, 2, 4, 5, 6}?
 Answer:
 In the first pass every adjacent pair is already in order, so no swap
 happens and the swapped flag stays false. A pass with no swaps means
 the array is already sorted, so the loop breaks after 1 pass
 (4 comparisons) instead of doing all 4 passes (10 comparisons).
*/
