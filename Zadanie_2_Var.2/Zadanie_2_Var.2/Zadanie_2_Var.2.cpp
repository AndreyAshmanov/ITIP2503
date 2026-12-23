#include <iostream>
#include <clocale>
#include <cstdlib> // для rand() и srand()
#include <ctime>   // для time()

using namespace std;

// сортировка перемешиванием
void shakerSort(int* arr, int size) {
    if (size == 0) {
        return;
    }
        

    int left = 0;
    int right = size - 1;
    bool swapped = true;

    while (left < right && swapped) {
        swapped = false;

        // Проход слева направо (макс вправо)
        for (int i = left; i < right; ++i) {
            if (arr[i] > arr[i + 1]) {
                // Ручной обмен
                int temp = arr[i];
                arr[i] = arr[i + 1];
                arr[i + 1] = temp;
                swapped = true;
            }
        }
        right--; // сдвигаем правую границу

        // Проход справа налево (мин влево)
        for (int i = right; i > left; --i) {
            if (arr[i] < arr[i - 1]) {
                // Ручной обмен
                int temp = arr[i];
                arr[i] = arr[i - 1];
                arr[i - 1] = temp;
                swapped = true;
            }
        }
        left++; // сдвигаем левую границу
    }
}

// Разделение Хоара
int hoarePartition(int* arr, int low, int high) {
    int pivot = arr[(low + (high - low) / 2)]; // Выбор опорного элемента (середина)
    int i = low - 1;
    int j = high + 1;

    while (true) {
        // Ищем левый индекс, пока элемент меньше опорного
        i++;
        while (arr[i] < pivot) {
            i++;
        }

        // Ищем правый индекс, пока элемент больше опорного
        j--;
        while (arr[j] > pivot) {
            j--;
        }

        // Если индексы пересеклись, возвращаем точку раздела
        if (i >= j) {
            return j;
        }

        // Меняем элементы местами (ручной обмен)
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

// Быстрая сортировка
void quickSort(int* arr, int low, int high) {
    if (low < high) {
        int p = hoarePartition(arr, low, high);
        quickSort(arr, low, p);
        quickSort(arr, p + 1, high);
    }
}

// Вывод массива
void printArray(int* arr, int size) {
    for (int i = 0; i < size; ++i) {
        cout << arr[i] << " ";
    }
    cout << "\n";
}

int main() {
    setlocale(LC_ALL, "Russian");

    // Инициализация генератора случайных чисел
    srand(time(NULL));

    // Фиксированное количество элементов
    int n = 50;

    // Создаем динамический массив
    int* data1 = new int[n];

    // Границы диапазона
    int min_val = 10020;
    int max_val = 30702;

    // Заполняем массив случайными числами в заданном промежутке
    for (int i = 0; i < n; ++i) {
        data1[i] = rand() % (max_val - min_val + 1) + min_val;
    }

    // Создаем копию введенного массива для второго алгоритма
    int* data2 = new int[n];
    for (int i = 0; i < n; ++i) {
        data2[i] = data1[i];
    }

    cout << "Исходный массив (50 элементов):\n";
    printArray(data1, n);

    // Тест коктейль сортировки
    shakerSort(data1, n);
    cout << "\nПосле коктейль сортировки:\n";
    printArray(data1, n);

    // Тест быстрой сортировки
    quickSort(data2, 0, n - 1);
    cout << "\nПосле быстрой сортировки Хоара:\n";
    printArray(data2, n);

    // Освобождаем память
    delete[] data1;
    delete[] data2;

    return 0;
}