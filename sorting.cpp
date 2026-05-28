#include "sorting.hpp"
#include <algorithm>
using namespace std;

// Fuction to swap two numbers 
void swap(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}

void insertionSort(int arr[], int size) {
   int i, key, j;
    for (i = 1; i < size; i++) {
        key = arr[i]; // Take the second element as key
        j = i - 1;

        // Move elements of arr[0..i-1], that are greater than key,
        // to one position ahead of their current position
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key; // Place the key in its correct position
    }
}

void selectionSort(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        // Find the minimum element in the unsorted part of the array
        int minIndex = i;
            for (int j = i + 1; j < size; j++) {
                if (arr[j] < arr[minIndex]) {
                     minIndex = j;
                }
            }
        // Swap the found minimum element with the first element
        int temp = arr[i];
        arr[i] = arr[minIndex];
        arr[minIndex] = temp;
    }
}

void bubbleSort(int arr[], int size) {
     // `n-1` passes on the array
    for (int i = 0; i < size - 1; i++) {
        // Last `i` elements are already in place
        for (int j = 0; j < size - i - 1; j++) {
            // Traverse the array from 0 to `n-i-1`
            // Swap if the element found is greater than the next element
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// Merge function for mergeSort
void merge(int* arr, int left, int middle, int right) {
    int n1 = middle - left + 1;
    int n2 = right - middle;
    // Create temporary arrays
    int* leftSubarray = new int[n1]; 
    int* rightSubarray = new int[n2];
    // Copy data to temporary arrays leftSubarray and rightSubarray
    for (int i = 0; i < n1; i++) {
        leftSubarray[i] = arr[left + i];
    }
    for (int i = 0; i < n2; i++) {
        rightSubarray[i] = arr[middle + 1 + i];
    }
    // Merge the temporary arrays back into arr[left..right]
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (leftSubarray[i] <= rightSubarray[j]) {
        arr[k] = leftSubarray[i];
        i++;
    } 
    else {
        arr[k] = rightSubarray[j];
        j++;
    }
    k++;
        }
    // Copy the remaining elements of leftSubarray, if any
    while (i < n1) {
        arr[k] = leftSubarray[i];
            i++;
            k++;
    }
    // Copy the remaining elements of rightSubarray, if any
    while (j < n2) {
        arr[k] = rightSubarray[j];
        j++;
        k++;
    }
}

void mergeSort(int* arr, int left, int right) {
    if (left < right) {
        // Find the middle point
        int middle = left + (right - left) / 2;
        // Recursively sort first and second halves
        mergeSort(arr, left, middle);
        mergeSort(arr, middle + 1, right);
        // Merge the sorted halves
        merge(arr, left, middle, right);
    }
}

// Partition function that uses first element as pivot
int partition(int* arr, int low, int high) {
    int pivot = arr[high];  // Chooses the pivot as the number at the high index
    int i = (low - 1);      // Initializw the inddx of the smaller number

   // This loop will iterate though the numbers from low to high - 1
    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {    // If the current numbe is smaller than or equal to the pivot 
            i++;                 // It will increase the index of the smaller number by 1
            swap(&arr[i], &arr[j]); // And it will swap 
        }
    }
    swap(&arr[i + 1], &arr[high]);   // Swap the pivot elemnt with the number at (i + 1) to place the pivot in the correct position 
    return (i + 1); // Returns the index of the pivot element in the rearranged array 
}

// Quicksort V1 uses first element as pivot
void quickSort(int* arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);  // Partition the array and get the index of the pivot element 

       // This will recursively sort the elements before and after the pivot 
        quickSort(arr, low, pi - 1);   
        quickSort(arr, pi + 1, high);
    }
}

// Partition for second variation of quicksort which uses middle element as pivot
int partition2(int* arr, int low, int high) {
    int pivot = arr[(low + high) / 2];  // Choose middle index as pivot

    // Initialize Pointers
    int i = low - 1;
    int j = high + 1;

    // This loop will iterate until left(i) and right(j) pointers meet
    // Moves all elements less than pivot to left and all elements greater than pivot to the right
    while (true)
    {
        // Move left pointer right until we find value greater than pivot
        do {
            i++;
        } while (arr[i] < pivot);

        // Move right pointer left until we find value less than pivot
        do {
            j--;
        } while (arr[j] > pivot);

        // Return j when they cross
        if (i >= j) {
            return j;
        }
        // Swap the values 
        swap(&arr[i], &arr[j]);
    }
}

// Quicksort V2 uses middle element as pivot
void quickSort2(int* arr, int low, int high) {
    if (low < high) {
        int pi = partition2(arr, low, high);  // Partition the array and get the index of the pivot element 

       // This will recursively sort the elements before and after the pivot 
        quickSort2(arr, low, pi - 1);   
        quickSort2(arr, pi + 1, high);
    }
}

void heapify(int arr[], int size, int i) {
    int largest = i;       // Initialize largest as root
    int left = 2 * i + 1;  // left = 2*i + 1
    int right = 2 * i + 2; // right = 2*i + 2

    // If left child is larger than root
    if (left < size && arr[left] > arr[largest])
        largest = left;

    // If right child is larger than largest so far
    if (right < size && arr[right] > arr[largest])
        largest = right;

    // If largest is not root
    if (largest != i) {
        swap(arr[i], arr[largest]);

        // Recursively heapify the affected sub-tree
        heapify(arr, size, largest);
    }
}

void heapSort(int arr[], int size)
{
    // Build heap (rearrange array)
    for (int i = size / 2 - 1; i >= 0; i--)
        heapify(arr, size, i);

    // One by one extract an element from heap
    for (int i = size - 1; i > 0; i--) {
        // Move current root to end
        swap(arr[0], arr[i]);

        // call max heapify on the reduced heap
        heapify(arr, i, 0);
    }
}

void countingSort(int arr[], int size){
   // This checks if the the array is empty 
    if (size <= 0) {
        return;
    }

    int max_val = *max_element(arr, arr + size);  // This will find the maximum number in the array 
    int* aux_array = new int[max_val + 1]();      // This creates an auxiliary array to store the count of occurrences of each element

   // This will count the occurances for each number in the imput array
    for (int i = 0; i < size; i++) {
        aux_array[arr[i]]++;
    }

   // This will modify the count array to store the position of each number in the sorted output
    for (int i = 1; i <= max_val; i++) {
        aux_array[i] += aux_array[i - 1];
    }

    int* output_array = new int[size];   // This creates an output array to store the sorted elements

   // This builds the ouput array using the count array 
    for (int i = size - 1; i >= 0; i--) {
        int num = arr[i];
        int output_index = aux_array[num] - 1;
        aux_array[num]--;
        output_array[output_index] = num;
    }

   // This will copy the sorted output array back to the original array 
    for (int i = 0; i < size; i++) {
        arr[i] = output_array[i];
    }

   // This will realese memory allacted for auxiliary and output arrays
    delete[] aux_array;
    delete[] output_array;
}

// This fuction will look at each number in the array and send back the largest number
int getMaxNum(int Arr[], int size){
    int maxNum;
    for(int i = 0; i < size; i++){
        if(Arr[i] > maxNum){
            maxNum = Arr[i];
        }
    }
    return maxNum;
}

void countingSortForRadix(int arr[], int n, int x){   // Takes in the array, size, current radix
    const int radix = 10;  // Defines the radix's base for the counting sort 
    int* outPut = new int[n];   // This creates an array to store the sorted output 
    int count[radix] = {0};     // This intializes an array to store the count of occurances of each digit

   // This loop counts the occurrences of each digit at the current radix 
    for(int i = 0; i<n; i++){
        count[(arr[i] / x)%radix]++;
    }

   // This loop modifies the count array to store the position of each digit in the sorted output 
    for(int i = 1; i < radix; i++){
        count[i] += count[i - 1];
    }
   
   // This loop builds the ouput array using the count array and the current radi 
    for(int i = n - 1; i >= 0; i--){
        outPut[count[(arr[i]/x)%radix]-1] = arr[i];
        count[(arr[i]/ x)% radix]--;
    }

   // This copies the sorted output array back to the orininal array 
    for(int i = 0; i < n; i++){
        arr[i] = outPut[i];
    }
}

void radixSort(int arr[], int size)
{
    int max = getMaxNum(arr, size);    // Finds the maximum number in the array to determine the number of digits
   
   // Iterates through each digit place, starting with the one's place 
   for(int x = 1; max/x > 0; x *= 10) {   
      countingSortForRadix(arr, size, x);   // Performs counting sort for the current radix x 
   }
}
