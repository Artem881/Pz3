#include <iostream>
#include <cstdlib>   
#include <ctime>     
#include <windows.h> 

void fillArray(int* arr, int size);
void printArray(const int* arr, int size);
void removeEvenElements(int* arr, int& size);

void fillMatrix(int** matrix, int rows, int cols);
void printMatrix(int** matrix, int rows, int cols);
void reverseOddColumns(int** matrix, int rows, int cols);

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    srand(static_cast<unsigned int>(time(0)));

    std::cout << "--- РОБОТА З ОДНОВИМІРНИМ МАСИВОМ ---\n";
    int arraySize = 10;

    int* myArray = new int[arraySize];

    fillArray(myArray, arraySize);
    std::cout << "Початковий масив:\n";
    printArray(myArray, arraySize);

    removeEvenElements(myArray, arraySize);
    std::cout << "Масив після видалення парних елементів (новий розмір: " << arraySize << "):\n";
    printArray(myArray, arraySize);

    delete[] myArray;

    std::cout << "\n--- РОБОТА З ДВОВИМІРНИМ МАСИВОМ (МАТРИЦЕЮ) ---\n";
    int rows = 5;
    int cols = 5;

    int** myMatrix = new int* [rows];
    for (int i = 0; i < rows; i++) {
        myMatrix[i] = new int[cols];
    }

    fillMatrix(myMatrix, rows, cols);
    std::cout << "Початкова матриця:\n";
    printMatrix(myMatrix, rows, cols);

    reverseOddColumns(myMatrix, rows, cols);
    std::cout << "Матриця після перевороту непарних стовпців (індекси 1, 3...):\n";
    printMatrix(myMatrix, rows, cols);

    for (int i = 0; i < rows; i++) {
        delete[] myMatrix[i];
    }
    delete[] myMatrix;

    return 0;
}

void fillArray(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 101 - 50;
    }
}

void printArray(const int* arr, int size) {
    if (size == 0) {
        std::cout << "Масив порожній (немає елементів для відображення)." << std::endl;
        return;
    }
    for (int i = 0; i < size; i++) {
        std::cout << arr[i] << "\t";
    }
    std::cout << "\n\n";
}

void removeEvenElements(int* arr, int& size) {
    int newSize = 0;

    for (int i = 0; i < size; i++) {

        if (arr[i] % 2 != 0) {
            arr[newSize] = arr[i];
            newSize++;
        }
    }

    if (newSize == 0) {
        std::cout << "[Повідомлення]: У масиві відсутні непарні елементи!\n";
    }

    size = newSize;
}


void fillMatrix(int** matrix, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            matrix[i][j] = rand() % 101 - 50;
        }
    }
}

void printMatrix(int** matrix, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            std::cout << matrix[i][j] << "\t";
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}

void reverseOddColumns(int** matrix, int rows, int cols) {
    for (int j = 1; j < cols; j += 2) {
        int startRow = 0;
        int endRow = rows - 1;

        while (startRow < endRow) {
            int temp = matrix[startRow][j];
            matrix[startRow][j] = matrix[endRow][j];
            matrix[endRow][j] = temp;

            startRow++;
            endRow--;
        }
    }
}
