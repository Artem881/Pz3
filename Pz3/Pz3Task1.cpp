#include <iostream>
#include <windows.h> 

bool isPrime(int number);

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    int n;
    std::cout << "Введіть натуральне число n: ";
    std::cin >> n;

    if (n <= 0) {
        std::cout << "Помилка: число повинно бути натуральним (більшим за 0)!" << std::endl;
        return 1;
    }

    std::cout << "\nПошук чисел-близнюків у діапазоні від " << n << " до " << 2 * n << ":" << std::endl;

    bool found = false;

    for (int i = n; i <= 2 * n - 2; i++) {
        if (isPrime(i) && isPrime(i + 2)) {
            std::cout << "Знайдено пару близнюків: (" << i << ", " << i + 2 << ")" << std::endl;
            found = true;
        }
    }

    if (!found) {
        std::cout << "Серед чисел від " << n << " до " << 2 * n << " чисел-близнюків НЕМАЄ." << std::endl;
    }

    return 0;
}

bool isPrime(int number) {
    if (number <= 1) {
        return false;
    }
    for (int i = 2; i * i <= number; i++) {
        if (number % i == 0) {
            return false;
        }
    }
    return true;
}
