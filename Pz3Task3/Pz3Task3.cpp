#define _CRT_SECURE_NO_WARNINGS 
#include <iostream>
#include <cstring>
#include <windows.h>

struct employee {
    char* name;
    float salary;
    int stage;
};

employee make_employee();
void print_employee(employee emp);
void fill_employee_array(employee* arr, int size);
void print_employee_array(employee* arr, int size);
employee* filter_employees_by_stage(employee* arr, int size, int& newSize);
void free_employee_array(employee* arr, int size);

char** create_string_array(int size);
void fill_string_array(char** arr, int size);
void print_string_array(char** arr, int size);
char** add_strings_range(char** arr, int& size, int k1, int k2);
void free_string_array(char** arr, int size);


int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    std::cout << "===== ЧАСТИНА 1: ДИНАМІЧНИЙ МАСИВ СТРУКТУР =====\n";
    int empSize;
    std::cout << "Введіть кількість співробітників: ";
    std::cin >> empSize;

    employee* staff = new employee[empSize];
    fill_employee_array(staff, empSize);

    std::cout << "\n--- Сформований список співробітників ---\n";
    print_employee_array(staff, empSize);

    int filteredSize = 0;
    employee* youngStaff = filter_employees_by_stage(staff, empSize, filteredSize);

    if (filteredSize > 0) {
        std::cout << "\n--- Результат пошуку (Стаж < 3 років) ---\n";
        print_employee_array(youngStaff, filteredSize);
        free_employee_array(youngStaff, filteredSize);
    }

    free_employee_array(staff, empSize);


    std::cout << "\n===== ЧАСТИНА 2: ДИНАМІЧНИЙ МАСИВ РЯДКІВ =====\n";
    int strSize;
    std::cout << "Введіть початкову кількість рядків: ";
    std::cin >> strSize;

    char** strArray = create_string_array(strSize);
    fill_string_array(strArray, strSize);

    std::cout << "\nПочатковий масив рядків:\n";
    print_string_array(strArray, strSize);

    int k1, k2;
    std::cout << "Введіть індекс K1, з якого почати додавання: ";
    std::cin >> k1;
    std::cout << "Введіть індекс K2, до якого включно додавати: ";
    std::cin >> k2;

    strArray = add_strings_range(strArray, strSize, k1, k2);

    std::cout << "\nМасив після додавання нових рядків:\n";
    print_string_array(strArray, strSize);

    free_string_array(strArray, strSize);

    return 0;
}


employee make_employee() {
    char inputName[100];
    float inputSalary;
    int inputStage;

    std::cout << "Введіть ПІБ: ";
    std::cin.ignore(std::cin.rdbuf()->in_avail(), '\n');
    std::cin.getline(inputName, 100);

    std::cout << "Введіть зарплату: ";
    std::cin >> inputSalary;
    std::cout << "Введіть стаж (років): ";
    std::cin >> inputStage;

    employee emp;
    emp.name = new char[strlen(inputName) + 1];
    strcpy(emp.name, inputName);
    emp.salary = inputSalary;
    emp.stage = inputStage;

    return emp;
}

void print_employee(employee emp) {
    std::cout << "ПІБ: " << emp.name
        << "\t| Зарплата: " << emp.salary
        << "\t| Стаж: " << emp.stage << " р.\n";
}

void fill_employee_array(employee* arr, int size) {
    for (int i = 0; i < size; i++) {
        std::cout << "\nЗаповнення даних для співробітника №" << i + 1 << ":\n";
        arr[i] = make_employee();
    }
}

void print_employee_array(employee* arr, int size) {
    for (int i = 0; i < size; i++) {
        print_employee(arr[i]);
    }
}

employee* filter_employees_by_stage(employee* arr, int size, int& newSize) {
    newSize = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i].stage < 3) {
            newSize++;
        }
    }

    if (newSize == 0) {
        std::cout << "\n[Повідомлення]: Необхідні елементи не знайдені (немає працівників зі стажем < 3 років).\n";
        return nullptr;
    }

    employee* result = new employee[newSize];
    int index = 0;

    for (int i = 0; i < size; i++) {
        if (arr[i].stage < 3) {
            result[index].name = new char[strlen(arr[i].name) + 1];
            strcpy(result[index].name, arr[i].name);
            result[index].salary = arr[i].salary;
            result[index].stage = arr[i].stage;
            index++;
        }
    }

    return result;
}

void free_employee_array(employee* arr, int size) {
    if (arr == nullptr) return;
    for (int i = 0; i < size; i++) {
        delete[] arr[i].name;
    }
    delete[] arr;
}


char** create_string_array(int size) {
    return new char* [size];
}

void fill_string_array(char** arr, int size) {
    char buffer[256];
    for (int i = 0; i < size; i++) {
        std::cout << "Введіть рядок №" << i << ": ";
        if (i == 0) std::cin.ignore(std::cin.rdbuf()->in_avail(), '\n');
        std::cin.getline(buffer, 256);

        arr[i] = new char[strlen(buffer) + 1];
        strcpy(arr[i], buffer);
    }
}

void print_string_array(char** arr, int size) {
    for (int i = 0; i < size; i++) {
        std::cout << "[" << i << "]: " << arr[i] << "\n";
    }
    std::cout << std::endl;
}

char** add_strings_range(char** arr, int& size, int k1, int k2) {
    if (k1 < 0 || k2 < k1 || k1 > size) {
        std::cout << "[Помилка]: Некоректні індекси діапазону K1 та K2!\n";
        return arr;
    }

    int countToAdd = k2 - k1 + 1;
    int newSize = size + countToAdd;

    char** newArr = new char* [newSize];

    for (int i = 0; i < k1; i++) {
        newArr[i] = arr[i];
    }

    char buffer[256];
    std::cout << "\n--- Введення нових рядків для додавання ---\n";
    for (int i = k1; i <= k2; i++) {
        std::cout << "Введіть новий рядок для позиції " << i << ": ";
        if (i == k1) std::cin.ignore(std::cin.rdbuf()->in_avail(), '\n');
        std::cin.getline(buffer, 256);

        newArr[i] = new char[strlen(buffer) + 1];
        strcpy(newArr[i], buffer);
    }

    for (int i = k1; i < size; i++) {
        newArr[i + countToAdd] = arr[i];
    }

    delete[] arr;
    size = newSize;

    return newArr;
}

void free_string_array(char** arr, int size) {
    if (arr == nullptr) return;
    for (int i = 0; i < size; i++) {
        delete[] arr[i];
    }
    delete[] arr;
}
