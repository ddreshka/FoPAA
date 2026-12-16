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

// метод левых прямоугольников
double leftRect(double a, double b, int n) 
{
    double h = (b - a) / n;
    double sum = 0;
    for (int i = 0; i < n; i++) 
    {
        sum += f(a + i * h);
    }
    return h * sum;
}

// метод правых прямоугольников
double rightRect(double a, double b, int n) 
{
    double h = (b - a) / n;
    double sum = 0;
    for (int i = 1; i <= n; i++) 
    {
        sum += f(a + i * h);
    }
    return h * sum;
}

// метод трапеций
double trapezoid(double a, double b, int n) 
{
    double h = (b - a) / n;
    double sum = (f(a) + f(b)) / 2.0;
    for (int i = 1; i < n; i++) 
    {
        sum += f(a + i * h);
    }
    return h * sum;
}

// метод симпсона
double simpson(double a, double b, int n) 
{
    if (n % 2 != 0) n++; //  n четным
    double h = (b - a) / n;
    double sum = f(a) + f(b);

    for (int i = 1; i < n; i++) 
    {
        double x = a + i * h;
        if (i % 2 == 0)
            sum += 2 * f(x); // четные узлы * 2
        else
            sum += 4 * f(x); // нечетные узлы * 4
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
    cout << "\nТочное значение интеграла: " << exact << "\n";

    cout << "+-----------------------+--------------+--------------+--------------+\n";
    cout << "| Метод вычисления      |   n = k      |   n = 10k    | Погр. (10k)  |\n";
    cout << "+-----------------------+--------------+--------------+--------------+\n";

    double l1 = leftRect(a, b, k),   l2 = leftRect(a, b, 10 * k);
    double r1 = rightRect(a, b, k),  r2 = rightRect(a, b, 10 * k);
    double t1 = trapezoid(a, b, k),  t2 = trapezoid(a, b, 10 * k);
    double s1 = simpson(a, b, k),    s2 = simpson(a, b, 10 * k);

    cout << "| Левые прямоугольники  | " << setw(12) << l1 << " | " << setw(12) << l2 << " | " << setw(12) << fabs(exact - l2) << " |\n";
    cout << "| Правые прямоугольники | " << setw(12) << r1 << " | " << setw(12) << r2 << " | " << setw(12) << fabs(exact - r2) << " |\n";
    cout << "| Метод трапеций        | " << setw(12) << t1 << " | " << setw(12) << t2 << " | " << setw(12) << fabs(exact - t2) << " |\n";
    cout << "| Метод Симпсона        | " << setw(12) << s1 << " | " << setw(12) << s2 << " | " << setw(12) << fabs(exact - s2) << " |\n";
    cout << "+-----------------------+--------------+--------------+--------------+\n";

    return 0;
}


//  a: 0.2618 (pi / 12)
//  b: 1.0472 (pi / 3)