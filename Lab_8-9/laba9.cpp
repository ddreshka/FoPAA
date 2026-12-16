#include <iostream>
#include <windows.h>
#include <cmath>
#include <iomanip>

using namespace std;

double f(double x) 
{
    return 2.8 * x + 2.5 * cos(x) - 1.3;
}

double F(double x)
{
    return 1.4 * x * x + 2.5 * sin(x) - 1.3 * x;
}

// левые прямоугольники (3 параметра)
double func_integral(double a, double b, int n) 
{
    double h = (b - a) / n;
    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += f(a + i * h);
    }
    return h * sum;
}

// правые прямоугольники (4 параметр типа char)
double func_integral(double a, double b, int n, char type) 
{
    double h = (b - a) / n;
    double sum = 0;
    for (int i = 1; i <= n; i++) {
        sum += f(a + i * h);
    }
    return h * sum;
}

// метод трапеций (4 параметр типа bool)
double func_integral(double a, double b, int n, bool isTrap) 
{
    double h = (b - a) / n;
    double sum = (f(a) + f(b)) / 2.0;
    for (int i = 1; i < n; i++) 
    {
        sum += f(a + i * h);
    }
    return h * sum;
}

// метод Симпсона (4 параметр типа double)
double func_integral(double a, double b, int n, double eps) 
{
    if (n % 2 != 0) n++;
    double h = (b - a) / n;
    double sum = f(a) + f(b);

    for (int i = 1; i < n; i++) 
    {
        double x = a + i * h;
        if (i % 2 == 0)
            sum += 2 * f(x);
        else
            sum += 4 * f(x);
    }
    return (h / 3.0) * sum;
}

int main() 
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    double a, b;
    int k;

    cout << "Введите начало отрезка a: ";
    cin >> a;
    cout << "Введите конец отрезка b: ";
    cin >> b;
    cout << "Введите количество разбиений k: ";
    cin >> k;

    double exact = F(b) - F(a);

    cout << fixed << setprecision(4);
    cout << "\nТочное значение интеграла: " << exact << "\n\n";

    cout << "+-----------------------+--------------+--------------+--------------+\n";
    cout << "| Метод вычисления      |   n = k      |   n = 10k    | Погр. (10k)  |\n";
    cout << "+-----------------------+--------------+--------------+--------------+\n";

    double l1 = func_integral(a, b, k),       l2 = func_integral(a, b, 10 * k);
    double r1 = func_integral(a, b, k, 'r'),  r2 = func_integral(a, b, 10 * k, 'r');
    double t1 = func_integral(a, b, k, true), t2 = func_integral(a, b, 10 * k, true);
    double s1 = func_integral(a, b, k, 1.0),  s2 = func_integral(a, b, 10 * k, 1.0);

    cout << "| Левые прямоугольники  | " << setw(12) << l1 << " | " << setw(12) << l2 << " | " << setw(12) << fabs(exact - l2) << " |\n";
    cout << "| Правые прямоугольники | " << setw(12) << r1 << " | " << setw(12) << r2 << " | " << setw(12) << fabs(exact - r2) << " |\n";
    cout << "| Метод трапеций        | " << setw(12) << t1 << " | " << setw(12) << t2 << " | " << setw(12) << fabs(exact - t2) << " |\n";
    cout << "| Метод Симпсона        | " << setw(12) << s1 << " | " << setw(12) << s2 << " | " << setw(12) << fabs(exact - s2) << " |\n";
    cout << "+-----------------------+--------------+--------------+--------------+\n";

    return 0;
}

//  a: 0.2618 (pi / 12)
//  b: 1.0472 (pi / 3)