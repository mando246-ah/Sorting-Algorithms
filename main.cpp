#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include "sorting.hpp"

using namespace std;
using namespace std::chrono;

// Declare functions for testing sorts
void test(void sort(int[], int));
void test(void sort(int*, int, int));
void testQS(void QS1(int*, int, int), void QS2(int*, int, int));
void populateArray(int[], string);

int main()
{

    cout << "===== Insertion Sort =====\n";
    test(insertionSort);

    cout << "\n===== Selection Sort ===== \n";
    test(selectionSort);
    
    cout << "\n===== Bubble Sort ===== \n";
    test(bubbleSort);

    cout << "\n===== Merge Sort ===== \n";
    test(mergeSort);

    cout << "\n===== Quick Sort ===== \n";
    testQS(quickSort, quickSort2);

    cout << "\n===== Heap Sort ===== \n";
    test(heapSort);

    cout << "\n===== Counting Sort ===== \n";
    test(countingSort);
    
    cout << "\n===== Radix Sort ===== \n";
    test(radixSort);

    return 0;
}

// Main testing function:
//  Takes a sorting function as an argument and creates array for each data set 
//  and times how long it takes to sort each one in microseconds.
void test(void sort(int[], int))
{
    const int inputSizes[] = {10, 50, 100, 500, 1000, 5000, 10000, 50000, 100000};
    
    // Declare variables for timer
    auto start = high_resolution_clock :: now();
    auto stop = high_resolution_clock :: now();
    auto duration = duration_cast<microseconds>(stop-start);

    // Test for all input sizes
    for (auto inputSize : inputSizes)
    {
        int* arr = new int[inputSize];
        // Get predicate of file name using format <SIZE>.txt 
        string pred = to_string(inputSize) + ".txt";

        // Test on sorted array
        populateArray(arr, "sorted" + pred);
        start = high_resolution_clock :: now();
        sort(arr, inputSize);
        stop = high_resolution_clock :: now();
        duration = duration_cast<microseconds>(stop-start);
        cout << "Time for " << inputSize << " sorted elements: " << int(duration.count()) << " micro-seconds\n";

        // Test on reverse-sorted array
        populateArray(arr, "reversesorted" + pred);
        start = high_resolution_clock :: now();
        sort(arr, inputSize);
        stop = high_resolution_clock :: now();
        duration = duration_cast<microseconds>(stop-start);
        cout << "Time for " << inputSize << " reverse-sorted elements: " << int(duration.count()) << " micro-seconds\n";
        
        // Test on randomly generated array
        populateArray(arr, "random" + pred);
        start = high_resolution_clock :: now();
        sort(arr, inputSize);
        stop = high_resolution_clock :: now();
        duration = duration_cast<microseconds>(stop-start);
        cout << "Time for " << inputSize << " random elements: " << int(duration.count()) << " micro-seconds" << endl;
        delete[] arr;
    }
}

// Alternate testing function for merge sort since it takes different parameters
void test(void sort(int*, int, int))
{
    const int inputSizes[] = {10, 50, 100, 500, 1000, 5000, 10000, 50000, 100000};
    
    // Declare variables for timer
    auto start = high_resolution_clock :: now();
    auto stop = high_resolution_clock :: now();
    auto duration = duration_cast<microseconds>(stop-start);

    for (auto inputSize : inputSizes)
    {
        int *arr = new int[inputSize];
        // Get predicate of file name using format <SIZE>.txt 
        string pred = to_string(inputSize) + ".txt";

        populateArray(arr, "sorted" + pred);
        start = high_resolution_clock :: now();
        sort(arr, 0, inputSize - 1);
        stop = high_resolution_clock :: now();
        duration = duration_cast<microseconds>(stop-start);
        cout << "Time for " << inputSize << " sorted elements: " << int(duration.count()) << " micro-seconds\n";

        populateArray(arr, "reversesorted" + pred);
        start = high_resolution_clock :: now();
        sort(arr, 0, inputSize - 1);
        stop = high_resolution_clock :: now();
        duration = duration_cast<microseconds>(stop-start);
        cout << "Time for " << inputSize << " reverse-sorted elements: " << int(duration.count()) << " micro-seconds\n";
        
        populateArray(arr, "random" + pred);
        start = high_resolution_clock :: now();
        sort(arr, 0, inputSize - 1);
        stop = high_resolution_clock :: now();
        duration = duration_cast<microseconds>(stop-start);
        cout << "Time for " << inputSize << " random elements: " << int(duration.count()) << " micro-seconds" << endl;
        delete[] arr;
    }
}

// Alternate testing for quicksort using two versions:
// QS1 that uses first element as partition to test the worst case
// QS2 that uses middle element as partition to test best and average case
void testQS(void QS1(int*, int, int), void QS2(int*, int, int))
{
    const int inputSizes[] = {10, 50, 100, 500, 1000, 5000, 10000, 50000, 100000};
    
    // Declare variables for timer
    auto start = high_resolution_clock :: now();
    auto stop = high_resolution_clock :: now();
    auto duration = duration_cast<microseconds>(stop-start);

    for (auto inputSize : inputSizes)
    {
        int *arr = new int[inputSize];
        // Get predicate of file name using format <SIZE>.txt 
        string pred = to_string(inputSize) + ".txt";

        populateArray(arr, "sorted" + pred);
        start = high_resolution_clock :: now();
        QS2(arr, 0, inputSize - 1);
        stop = high_resolution_clock :: now();
        duration = duration_cast<microseconds>(stop-start);
        cout << "Time for " << inputSize << " sorted elements: " << int(duration.count()) << " micro-seconds\n";

        populateArray(arr, "reversesorted" + pred);
        start = high_resolution_clock :: now();
        QS1(arr, 0, inputSize - 1);
        stop = high_resolution_clock :: now();
        duration = duration_cast<microseconds>(stop-start);
        cout << "Time for " << inputSize << " reverse-sorted elements: " << int(duration.count()) << " micro-seconds\n";
        
        populateArray(arr, "random" + pred);
        start = high_resolution_clock :: now();
        QS2(arr, 0, inputSize - 1);
        stop = high_resolution_clock :: now();
        duration = duration_cast<microseconds>(stop-start);
        cout << "Time for " << inputSize << " random elements: " << int(duration.count()) << " micro-seconds" << endl;
        delete[] arr;
    }
}

// Helper function that populates array with data from given .txt file/data set
void populateArray(int arr[], string fileName)
{
    ifstream inFile;
    inFile.open(fileName);
    if (!inFile)
    {
        cout << "Could not open " << fileName << endl;
        return; 
    }
    int i = 0;
    int input_num;
    while (inFile >> input_num)
    {
        arr[i++] = input_num;
    }
    inFile.close();
}
