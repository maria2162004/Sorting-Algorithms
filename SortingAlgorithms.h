#include "dynamicArray_MGMV++.h"
#include <cstdlib> // For rand() and srand()
#include <ctime>   // For time()
using namespace std;

template <typename T>
class SortingAlgorithms
{
private:
    // * Useful Methods
    static void swap(T *a, T *b)
    {
        T temp = *a;
        *a = *b;
        *b = temp;
    }
    // ------------------------------------------
    static void printIteration(const DynamicArray<T> &arr, int iterationNumber)
    {
        cout << "Iteration #" << iterationNumber << ": ";
        arr.print();
    }
    // ------------------------------------------

    // * InsertionSort
    static void insertion_sort(DynamicArray<T> &arr)
    {
        for (int i = 1; i < arr.getSize(); i++)
        {
            T temp = arr[i];
            int j = i - 1;
            while (j >= 0 && arr[j] > temp)
            {
                arr[j + 1] = arr[j];
                j = j - 1;
            }
            arr[j + 1] = temp;
            printIteration(arr, i);
        }
    }
    // ------------------------------------------

    // * SelectionSort
    static void selection_sort(DynamicArray<T> &arr)
    {
        for (int i = 0; i <= arr.getSize() - 2; i++)
        {
            int minIndex = i;
            for (int j = i; j <= arr.getSize() - 1; j++)
            {
                if (arr[j] < arr[minIndex])
                {
                    minIndex = j;
                }
            }
            swap(&arr[minIndex], &arr[i]);
            printIteration(arr, i + 1);
        }
    }
    // ------------------------------------------

    // * BubbleSort
    static void bubble_sort(DynamicArray<T> &arr)
    {
        for (int i = arr.getSize() - 1; i >= 1; i--)
        {
            for (int j = 0; j <= i - 1; j++)
            {
                if (arr[j] > arr[j + 1])
                {
                    swap(&arr[j], &arr[j + 1]);
                }
            }
            printIteration(arr, i + 1);
        }
    }
    // ------------------------------------------

    // * ShellSort
    static void shell_sort(DynamicArray<T> &arr)
    {
        for (int gap = arr.getSize() / 2, iteration = 1; gap > 0; gap /= 2, iteration++)
        {
            for (int i = gap; i < arr.getSize(); i++)
            {
                T temp = arr[i];
                int j;
                for (j = i; j >= gap && arr[j - gap] > temp; j -= gap)
                    arr[j] = arr[j - gap];
                arr[j] = temp;
            }
            printIteration(arr, iteration);
        }
    }
    // ------------------------------------------

    // * MergeSort
    static void merge(DynamicArray<T> &arr, int low, int mid, int high)
    {
        DynamicArray<T> temp;

        int left = low, right = mid + 1;

        while (left <= mid && right <= high)
        {
            if (arr[left] <= arr[right])
            {
                temp.push_back(arr[left]);
                left++;
            }
            else
            {
                temp.push_back(arr[right]);
                right++;
            }
        }

        while (left <= mid)
        {
            temp.push_back(arr[left]);
            left++;
        }

        while (right <= high)
        {
            temp.push_back(arr[right]);
            right++;
        }

        for (int i = low; i <= high; i++)
        {
            arr[i] = temp[i - low];
        }
    }
    // ------------------------------------------
    static void merge_recursively(DynamicArray<T> &arr, int low, int high, int &iteration)
    {
        cout << char(0);
        if (low >= high)
            return;

        int mid = (low + high) / 2;

        merge_recursively(arr, low, mid, iteration);
        merge_recursively(arr, mid + 1, high, iteration);
        merge(arr, low, mid, high);
        iteration++;
        if (iteration)
            printIteration(arr, iteration);
    }
    // ------------------------------------------

    // * QuickSort
    static int partition(DynamicArray<T> &arr, int left, int right)
    {
        srand(time(0));
        int randomIndex = (rand() % (right - left + 1)) + left;
        swap(&arr[randomIndex], &arr[right]);
        int i = left;
        for (int j = left; j < right; j++)
        {
            if (arr[j] <= arr[right])
            {
                swap(&arr[i], &arr[j]);
                i++;
            }
        }
        swap(&arr[i], &arr[right]);
        return i;
    }
    // ------------------------------------------
    static void quick_sort(DynamicArray<T> &arr, int left, int right, int &iteration)
    {
        if (left < right)
        {
            iteration++;
            if (iteration)
                printIteration(arr, iteration);

            int pivot = partition(arr, left, right);
            quick_sort(arr, left, pivot - 1, iteration);
            quick_sort(arr, pivot + 1, right, iteration);
        }
    }
    // ------------------------------------------

    // * CountSort
    static int calcMax(DynamicArray<int> &arr)
    {
        int maxValue = arr[0];
        for (int i = 1; i < arr.getSize(); i++)
        {
            if (arr[i] > maxValue)
                maxValue = arr[i];
        }
        return maxValue;
    }
    // ------------------------------------------
    static void count_sort(DynamicArray<int> &arr)
    {
        int maxValue = calcMax(arr);

        // dynamic array for Count frequency
        DynamicArray<int> frequencyCount((maxValue + 1), 0);
        // dynamic array for sorted data
        DynamicArray<int> sortedArr(arr.getSize(), 0);

        for (int i = 0; i < arr.getSize(); i++)
            frequencyCount[arr[i]]++;

        for (int i = 1; i < (maxValue + 1); i++)
            frequencyCount[i] += frequencyCount[i - 1];

        for (int i = (arr.getSize() - 1); i >= 0; i--)
        {
            int temp = arr[i];
            int index = frequencyCount[temp] - 1;
            sortedArr[index] = temp;
            frequencyCount[temp] = frequencyCount[temp] - 1;
        }

        // copy back to the original array
        for (int i = 0; i < arr.getSize(); i++)
            arr[i] = sortedArr[i];
    }
    // ------------------------------------------

    // * RadixSort
    static void radixCountSort(DynamicArray<int> &arr, int position)
    {
        DynamicArray<int> count(10, 0);
        DynamicArray<int> sortedArr(arr.getSize(), 0);

        // Count appearances of each digit
        for (int i = 0; i < arr.getSize(); i++)
        {
            int digit = int(arr[i] / position) % 10;
            count[digit]++;
        }

        // count cumulative
        for (int i = 1; i < 10; i++)
            count[i] += count[i - 1];

        // Sort based on the current digit
        for (int i = arr.getSize() - 1; i >= 0; i--)
        {
            int digit = int(arr[i] / position) % 10;

            //-1 beacuse the count array starts from 0
            int sortedPosition = count[digit] - 1;
            sortedArr[sortedPosition] = arr[i];
            count[digit]--;
        }

        for (int i = 0; i < arr.getSize(); i++)
            arr[i] = sortedArr[i];
    }
    // ------------------------------------------
    static void radix_sort(DynamicArray<int> &arr)
    {
        int largest = calcMax(arr);
        for (int position = 1, iteration = 1; (largest / position) > 0; position *= 10)
        {
            cout << char(0);
            radixCountSort(arr, position);
            printIteration(arr, iteration++);
        }
    }
    // ------------------------------------------

    // * BucketSort
    static void bucket_sort(DynamicArray<T> &arr)
    {
        int n = arr.getSize();
        T buckets[n][n];
        int bucketSizes[n] = {0};

        for (int i = 0; i < n; i++)
        {
            int bucketIndex = arr[i] / 10;
            if (bucketIndex == n)
                bucketIndex = n - 1;
            buckets[bucketIndex][bucketSizes[bucketIndex]++] = arr[i];
        }

        for (int i = 0; i < n; i++)
        {
            DynamicArray<T> temp;
            for (int j = 0; j < bucketSizes[i]; j++)
                temp.push_back(buckets[i][j]);

            insertion_sort(temp);

            for (int k = 0; k < bucketSizes[i]; k++)
                buckets[i][k] = temp[k];
        }

        int index = 0;
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < bucketSizes[i]; j++)
                arr[index++] = buckets[i][j];
        }
    }
    // ------------------------------------------
public:
    // ------------------------------------------
    static void insertionSort(DynamicArray<T> &arr) { insertion_sort(arr); }
    // ------------------------------------------
    static void selectionSort(DynamicArray<T> &arr) { selection_sort(arr); }
    // ------------------------------------------
    static void bubbleSort(DynamicArray<T> &arr) { bubble_sort(arr); }
    // ------------------------------------------
    static void shellSort(DynamicArray<T> &arr) { shell_sort(arr); }
    // ------------------------------------------
    static void mergeSort(DynamicArray<T> &arr)
    {
        int iteration = -1;
        merge_recursively(arr, 0, arr.getSize() - 1, iteration);
    }
    // ------------------------------------------
    static void quickSort(DynamicArray<T> &arr)
    {
        int iteration = -1;
        quick_sort(arr, 0, arr.getSize() - 1, iteration);
    }
    // ------------------------------------------
    static void countSort(DynamicArray<T> &arr) { count_sort(arr); }
    // ------------------------------------------
    static void radixSort(DynamicArray<T> &arr) { radix_sort(arr); }
    // ------------------------------------------
    static void bucketSort(DynamicArray<T> &arr) { bucket_sort(arr); }
    // ------------------------------------------
};