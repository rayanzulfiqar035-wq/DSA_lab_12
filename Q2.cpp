// Name: Muhammad Rayan Zulfiqar
// CMS ID: 543021
// Section: BSCS - D
// Lab 12 - Task 2: Selection Sort Revision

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

// Selection sort
void selectionSort(int arr[], int n)
{
    for (int pass = 0; pass < n - 1; pass++)
    {
        int minIndex = pass;
        for (int j = pass + 1; j < n; j++)
        {
            comparisons++;
            if (arr[j] < arr[minIndex])
                minIndex = j;
        }
        if (minIndex != pass)
        {
            int t = arr[pass]; arr[pass] = arr[minIndex]; arr[minIndex] = t;
            swaps++;
        }
        cout << "  Pass " << pass + 1 << ": ";
        printArray(arr, n);
        cout << endl;
    }
}

// Test helper
void runTest(const char* name, const int input[], int n)
{
    int arr[10];
    for (int i = 0; i < n; i++) arr[i] = input[i];
    comparisons = swaps = 0;

    cout << "Selection Sort - " << name << endl;
    cout << "  Input : ";
    printArray(arr, n);
    cout << endl;

    selectionSort(arr, n);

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

    runTest("Mixed order", mixed, 5);
    runTest("Already sorted", sorted, 5);
    runTest("Reverse sorted", reversed, 5);
    runTest("Repeated and negative", repeated, 5);
    runTest("Single element", single, 1);
    runTest("Empty (n = 0)", empty, 0);
    return 0;
}
