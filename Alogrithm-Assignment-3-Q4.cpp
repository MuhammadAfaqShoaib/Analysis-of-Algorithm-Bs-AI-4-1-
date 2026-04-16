#include <iostream>
using namespace std;

// Partition function to place pivot at correct position
int partition(int arr[], int low, int high) {
    // Step-1: Choose pivot as last element
    int pivot = arr[high];
    
    // Step-2: Initialize index of smaller element
    int i = low - 1;
    
    // Step-3: Traverse array from low to high-1
    for (int j = low; j < high; j++) {
        // Step-4: If current element is smaller than pivot
        if (arr[j] <= pivot) {
            i++;
            // Swap arr[i] and arr[j]
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    
    // Step-5: Place pivot in correct position
    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    
    // Step-6: Return pivot index
    return i + 1;
}

// Quick Sort function
void quickSort(int arr[], int low, int high) {
    // Step-1: Base condition
    if (low < high) {
        // Step-2: Partition array and get pivot index
        int pi = partition(arr, low, high);
        
        // Step-3: Recursively sort left subarray
        quickSort(arr, low, pi - 1);
        
        // Step-4: Recursively sort right subarray
        quickSort(arr, pi + 1, high);
    }
}

// Utility function to print array
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}

int main() {
    int arr[] = {10, 7, 8, 9, 1, 5};
    int n = sizeof(arr) / sizeof(arr[0]);
    
    cout << "Original array: ";
    printArray(arr, n);
    
    quickSort(arr, 0, n - 1);
    
    cout << "Sorted array: ";
    printArray(arr, n);
    
    return 0;
}