// Name: Muhammad Rayan Zulfiqar
// CMS ID: 543021
// Section: BSCS - D
// Lab 12 - Task 3: Insertion Sort

#include <iostream>
using namespace std;

long long comparisons = 0, shifts = 0;

void printArray(int arr[], int n)
{
    cout << "{";
    for (int i = 0; i < n; i++)
        cout << arr[i] << (i < n - 1 ? ", " : "");
    cout << "}";
}

// Insertion sort
void insertionSort(int arr[], int n)
{
    for (int i = 1; i < n; i++)
    {
        int key = arr[i];
        int j = i - 1;
        cout << "  Key = " << key << ", shifted: ";
        bool any = false;

        while (j >= 0)
        {
            comparisons++;
            if (arr[j] > key)
            {
                cout << arr[j] << " ";
                arr[j + 1] = arr[j];
                shifts++;
                any = true;
                j--;
            }
            else
                break;
        }
        arr[j + 1] = key;

        if (!any) cout << "none ";
        cout << "-> ";
        printArray(arr, n);
        cout << endl;
    }
}

// Test helper
void runTest(const char* name, const int input[], int n)
{
    int arr[10];
    for (int i = 0; i < n; i++) arr[i] = input[i];
    comparisons = shifts = 0;

    cout << "Insertion Sort - " << name << endl;
    cout << "  Input : ";
    printArray(arr, n);
    cout << endl;

    insertionSort(arr, n);

    cout << "  Output: ";
    printArray(arr, n);
    cout << "\n  Comparisons = " << comparisons << ", Shifts = " << shifts << "\n\n";
}

int main()
{
    int mixed[]    = {6, 2, 4, 5, 1};
    int sorted[]   = {1, 2, 4, 5, 6};
    int reversed[] = {6, 5, 4, 2, 1};
    int nearly[]   = {1, 2, 4, 3, 5};
    int repeated[] = {4, -1, 4, 2, -1};
    int single[]   = {7};
    int empty[1]   = {0};

    runTest("Mixed order", mixed, 5);
    runTest("Already sorted", sorted, 5);
    runTest("Reverse sorted", reversed, 5);
    runTest("Nearly sorted", nearly, 5);
    runTest("Repeated and negative", repeated, 5);
    runTest("Single element", single, 1);
    runTest("Empty (n = 0)", empty, 0);
    return 0;
}

/*
 Question 1: Why does sorted input need no shifts?
 Answer:
 Each key is already greater than or equal to the element just before it,
 so the first comparison arr[j] > key fails and the loop stops at once.
 The key stays in place: 1 comparison per key, 0 shifts, O(n) time.

 Question 2: Why does insertion sort work well for nearly sorted input?
 Answer:
 The number of shifts equals the number of out-of-order pairs. In nearly
 sorted input each element is close to its final position, so only a few
 shifts are needed. For {1, 2, 4, 3, 5}: 5 comparisons and 1 shift.

 Question 3: Why does arr[j] > key (not >=) preserve the order of equal keys?
 Answer:
 With >, shifting stops when an equal element is reached, so the key is
 placed after it and equal keys keep their original order (stable sort).
 With >=, the key would be moved in front of equal elements, so their
 original order would change.
*/
