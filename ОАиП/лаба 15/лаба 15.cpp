#include <iostream>
#include <cstdlib>
#include <ctime>
#include <chrono>

using namespace std;

const int SIZE = 20;    

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}

void fillArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

int createB(int A[], int B[], int size) {
    int bSize = 0;
    for (int i = 0; i < size; i += 2) {
        B[bSize++] = A[i];
    }

    while (bSize < SIZE) {
        B[bSize++] = rand() % 100;
    }

    return bSize;
}

// Сортировка слиянием
void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1, n2 = right - mid;
    int* L = new int[n1], * R = new int[n2];

    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int i = 0; i < n2; i++) R[i] = arr[mid + 1 + i];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] >= R[j]) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    delete[] L;
    delete[] R;
}

void mergeSort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

// Быстрая сортировка (Хоара)
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] > pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}


// Шаблонная функция для измерения времени сортировки
template<typename Func>
void measureSortingTime(int arr[], int size, Func sortFunc, const string& sortName) {
    int tempArr[SIZE];
    for (int i = 0; i < size; i++) tempArr[i] = arr[i];

    cout << "\nДо сортировки (" << sortName << "): ";
    printArray(tempArr, size);

    auto start = chrono::high_resolution_clock::now();
    sortFunc(tempArr, 0, size - 1);
    auto end = chrono::high_resolution_clock::now();

    cout << "После сортировки: ";
    printArray(tempArr, size);

    chrono::duration<double> duration = end - start;
    cout << sortName << " для " << size << " элементов: " << duration.count() << " сек\n";
}


int main() {
    system("chcp 1251");
    setlocale(LC_ALL, "RU");
    srand(time(0));

    int A[SIZE], B[SIZE];
    fillArray(A, SIZE);

    cout << "Исходный массив A: ";
    printArray(A, SIZE);

    int bSize = createB(A, B, SIZE);

    cout << "\nМассив B : ";
    printArray(B, bSize);

    int sizes[] = { SIZE }; 

    for (int s : sizes) {

        measureSortingTime(B, s, mergeSort, "Сортировка слиянием");
        measureSortingTime(B, s, quickSort, "Быстрая сортировка (Хоара)");
        
    }

    return 0;
}