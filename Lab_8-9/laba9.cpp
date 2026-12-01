#include <iostream>
#include <cmath>     // Для sin, cos, M_PI
#include <iomanip>   // Для setprecision
#include <windows.h>

// Если M_PI не определен
#ifndef M_PI 
#define M_PI 3.14159265358979323846
#endif

// Подынтегральная функция:
// f(x) = 2.8*x + 2.5*cos(x) - 1.3
double f(double x) {
    return 2.8 * x + 2.5 * cos(x) - 1.3;
}

// Точное значение интеграла (через первообразную формулу Ньютона-Лейбница)
double exactIntegral(double a, double b) {
    auto F = [](double x) {
        return 1.4 * x * x + 2.5 * sin(x) - 1.3 * x;
    };
    return F(b) - F(a);
}

/* =========================================================================
   МЕХАНИЗМ ПЕРЕГРУЗКИ ФУНКЦИЙ ДЛЯ ВЫЧИСЛЕНИЯ ИНТЕГРАЛОВ
   Все функции имеют имя calculateIntegral, но разные параметры различения.
   ========================================================================= */

// 1. Метод левых прямоугольников (базовая версия)
double calculateIntegral(double a, double b, int n, double (*func)(double)) {
    double h = (b - a) / n;
    double sum = 0.0;
    for (int k = 0; k < n; ++k) {
        double xk = a + k * h;
        sum += func(xk);
    }
    return h * sum;
}

// 2. Метод правых прямоугольников (перегрузка с параметром типа char)
double calculateIntegral(double a, double b, int n, double (*func)(double), char methodType) {
    double h = (b - a) / n;
    double sum = 0.0;
    for (int k = 1; k <= n; ++k) {
        double xk = a + k * h;
        sum += func(xk);
    }
    return h * sum;
}

// 3. Метод трапеций (перегрузка с параметром типа bool)
double calculateIntegral(double a, double b, int n, double (*func)(double), bool isTrapezoid) {
    double h = (b - a) / n;
    double sum = (func(a) + func(b)) / 2.0;
    for (int k = 1; k < n; ++k) {
        double xk = a + k * h;
        sum += func(xk);
    }
    return h * sum;
}

// 4. Метод Симпсона (перегрузка с параметром типа int)
double calculateIntegral(double a, double b, int n, double (*func)(double), int methodCode) {
    if (n % 2 != 0) n++; // Метод требует четного n
    double h = (b - a) / n;
    double sum = func(a) + func(b);

    double sum_odd = 0.0;  
    double sum_even = 0.0; 

    for (int k = 1; k < n; ++k) {
        double xk = a + k * h;
        if (k % 2 == 0) {
            sum_even += func(xk);
        } else {
            sum_odd += func(xk);
        }
    }

    return (h / 3.0) * (sum + 4.0 * sum_odd + 2.0 * sum_even);
}

int main() {
    // Установка русификатора
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    double a, b;
    int k_val;

    std::cout << "Введите начало отрезка a: ";
    std::cin >> a;
    std::cout << "Введите конец отрезка b: ";
    std::cin >> b;
    std::cout << "Введите значение k (разбиения): ";
    std::cin >> k_val;

    // Вывод вещественных чисел с 4 знаками после запятой
    std::cout << std::fixed << std::setprecision(4);

    std::cout << "\n========================================\n";
    std::cout << " ТОЧНОЕ ЗНАЧЕНИЕ ИНТЕГРАЛА:\n";
    std::cout << " I_exact = " << exactIntegral(a, b) << "\n";
    std::cout << "========================================\n\n";

    int n_variants[2] = {k_val, 10 * k_val};

    for (int i = 0; i < 2; ++i) {
        int n = n_variants[i];
        std::cout << "----------------------------------------\n";
        std::cout << " РЕЗУЛЬТАТЫ ПРИ n = " << n << ":\n";
        std::cout << "----------------------------------------\n";
        
        // Вызов функций с одинаковым именем, но разными типами/количеством аргументов:
        
        // Левые прямоугольники (без доп. параметров)
        std::cout << "1. Левые прямоугольники:  " << calculateIntegral(a, b, n, f) << "\n";
        
        // Правые прямоугольники (добавлен аргумент типа char: 'r')
        std::cout << "2. Правые прямоугольники: " << calculateIntegral(a, b, n, f, 'r') << "\n";
        
        // Метод трапеций (добавлен аргумент типа bool: true)
        std::cout << "3. Метод трапеций:        " << calculateIntegral(a, b, n, f, true) << "\n";
        
        // Метод Симпсона (добавлен аргумент типа int: 4)
        std::cout << "4. Метод Симпсона:        " << calculateIntegral(a, b, n, f, 4) << "\n\n";
    }

    return 0;
}