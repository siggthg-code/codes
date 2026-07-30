#include <iostream>
#include <cstdlib>
#include <ctime>
#include <utility>
#include <chrono>
#include <vector>

using namespace std;

// Finds the smallest number and swaps it to the front, one by one.
void selection(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        swap(arr[i], arr[min_idx]);
    }
}

// Puts everything smaller than the pivot on the left and bigger on the right.
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

// Splits the array around a pivot and sorts both halves recursively.
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// Takes two sorted halves and stitches them back together in order.
void merge(int arr[], int low, int mid, int high) {
    int num1 = mid - low + 1;
    int num2 = high - mid;

    vector<int> left(num1);
    vector<int> right(num2);
    
    for (int i = 0; i < num1; i++) {
        left[i] = arr[low + i];
    }

    for (int j = 0; j < num2; j++) {
        right[j] = arr[mid + 1 + j];
    }

    int i = 0;
    int j = 0;
    int k = low;
    while (i < num1 && j < num2) {
        if (left[i] <= right[j]) {
            arr[k] = left[i];
            i++;
        } else {
            arr[k] = right[j];
            j++;
        }
        k++;
    }

    while (i < num1) {
        arr[k++] = left[i++];
    }
    while (j < num2) {
        arr[k++] = right[j++];
    }
}

// Keeps cutting the array in half until it is tiny, then merges them back sorted.
void mergeSort(int arr[], int low, int high) {
    if (low < high) {
        int mid = (low + high) / 2;
        mergeSort(arr, low, mid);
        mergeSort(arr, mid + 1, high);
        merge(arr, low, mid, high);
    }
}

// Jumps straight to the middle of a sorted list and cuts the search space in half.
int binarySearch(int arr[], int low, int high, int target) {
    if (low > high) {
        return -1;
    }

    int mid = (low + high) / 2;

    if (arr[mid] == target) {
        return mid;
    } else if (target < arr[mid]) {
        return binarySearch(arr, low, mid - 1, target);
    } else {
        return binarySearch(arr, mid + 1, high, target);
    }
}

// Checks if every number is smaller than or equal to the next one.
bool isSorted(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        if (arr[i] > arr[i + 1]) {
            return false;
        }
    }
    return true;
}

// Runs binary search only if the list is sorted, otherwise complains.
void binary(int arr[], int size, int target) {
    if (isSorted(arr, size)) {
        int result = binarySearch(arr, 0, size - 1, target);
        if (result == -1) {
            cout << "Not found!\n";
        } else {
            cout << "Found at index: " << result << "\n";
        }
    } else {
        cout << "Array is not sorted! Please sort first.\n";
    }
}

// Guesses where the number is based on its value like looking up a dictionary.
int interpolationSearch(int arr[], int low, int high, int target) {
    if (low > high) {
        return -1;
    }

    if (target < arr[low] || target > arr[high]) {
        return -1;
    }

    int pos = low + ((target - arr[low]) * (high - low)) / (arr[high] - arr[low]);

    if (arr[pos] == target) {
        return pos;
    } else if (target < arr[pos]) {
        return interpolationSearch(arr, low, pos - 1, target);
    } else {
        return interpolationSearch(arr, pos + 1, high, target);
    }
}

// Runs interpolation search if the list is sorted.
void interpolation(int arr[], int size, int target) {
    if (isSorted(arr, size)) {
        int result = interpolationSearch(arr, 0, size - 1, target);
        if (result == -1) {
            cout << "Not found!\n";
        } else {
            cout << "Found at index: " << result << "\n";
        }
    } else {
        cout << "Array is not sorted! Please sort first.\n";
    }
}

// Shows the main menu options on the screen.
void menu() {
    cout << "\n\n--------------------- Menu ---------------------\n\n";
    cout << "1. Generate random numbers\n";
    cout << "2. Display all numbers\n";
    cout << "3. Sort numbers\n";
    cout << "4. Search for number\n";
    cout << "5. Exit\n";
    cout << "Enter your choice: ";
}

// Shows the sorting menu choices.
void sorts() {
    cout << "\n\n----------Select Sorting Algorithm-----------------\n\n";
    cout << "1. Selection Sort\n";
    cout << "2. Quick Sort\n";
    cout << "3. Merge Sort\n";
    cout << "4. Back to Main Menu\n";
    cout << "Enter your choice: ";
}

// Shows the searching menu choices.
void searchMenu() {
    cout << "\n\n-----------Select Searching Algorithm-----------\n\n";
    cout << "1. Binary search\n";
    cout << "2. Interpolation search\n";
    cout << "3. Back to Main Menu\n";
    cout << "Enter your choice: ";
}

// Prints out all numbers in the array separated by tabs.
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        cout << arr[i] << "\t";
    }
    cout << endl;
}

// Fills the array with random numbers up to 100,000.
void generateRandom(int arr[], int size) {
    srand(static_cast<unsigned int>(time(nullptr)));
    for (int i = 0; i < size; i++) {
        arr[i] = (rand() % 100000) + 1;
    }
}

// Runs the endless loop for our menu system until we choose to exit.
int main() {
    const int SIZE = 50000;
    int arr[SIZE];
    int n = 0;
    int m = 0;
    int o = 0;
    int target;

    do {
        menu();
        cin >> n;
        switch (n) {
        case 1:
            generateRandom(arr, SIZE);
            cout << "Random numbers generated successfully!\n";
            break;
        case 2:
            cout << "Records are:\n";
            printArray(arr, SIZE);
            break;
        case 3:
            do {
                sorts();
                cin >> m;
                switch (m) {
                case 1: {
                    auto start = chrono::high_resolution_clock::now();
                    selection(arr, SIZE);
                    auto end = chrono::high_resolution_clock::now();
                    auto duration = chrono::duration<double, milli>(end - start);
                    cout << "Records sorted using Selection sort!\n";
                    cout << "Time taken: " << duration.count() << " milliseconds\n";
                    break;
                }
                case 2: {
                    auto start = chrono::high_resolution_clock::now();
                    quickSort(arr, 0, SIZE - 1);
                    auto end = chrono::high_resolution_clock::now();
                    auto duration = chrono::duration<double, milli>(end - start);
                    cout << "Records sorted using Quick sort!\n";
                    cout << "Time taken: " << duration.count() << " milliseconds\n";
                    break;
                }
                case 3: {
                    auto start = chrono::high_resolution_clock::now();
                    mergeSort(arr, 0, SIZE - 1);
                    auto end = chrono::high_resolution_clock::now();
                    auto duration = chrono::duration<double, milli>(end - start);
                    cout << "Records sorted using Merge sort!\n";
                    cout << "Time taken: " << duration.count() << " milliseconds\n";
                    break;
                }
                case 4:
                    break;
                default:
                    cout << "INVALID INPUT!\n";
                    break;
                }
            } while (m != 4);
            break;
        case 4:
            do {
                searchMenu();
                cin >> o;
                switch (o) {
                case 1: {
                    cout << "Enter the number you want to search: ";
                    cin >> target;
                    auto start = chrono::high_resolution_clock::now();
                    binary(arr, SIZE, target);
                    auto end = chrono::high_resolution_clock::now();
                    auto duration = chrono::duration<double, milli>(end - start);
                    cout << "Time taken: " << duration.count() << " milliseconds\n";
                    break;
                }
                case 2: {
                    cout << "Enter the number you want to search: ";
                    cin >> target;
                    auto start = chrono::high_resolution_clock::now();
                    interpolation(arr, SIZE, target);
                    auto end = chrono::high_resolution_clock::now();
                    auto duration = chrono::duration<double, milli>(end - start);
                    cout << "Time taken: " << duration.count() << " milliseconds\n";
                    break;
                }
                case 3:
                    break;
                default:
                    cout << "INVALID INPUT!\n";
                    break;
                }
            } while (o != 3);
            break;
        case 5:
            cout << "Exiting program. Goodbye!\n";
            break;
        default:
            cout << "Invalid choice! Please try again.\n";
            break;
        }
    } while (n != 5);

    return 0;
}