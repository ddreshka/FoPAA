#include <iostream>
#include <iomanip>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <windows.h>

using namespace std;

// Функция для генерации случайного вещественного числа в диапазоне [minVal, maxVal]
double randomDouble(double minVal, double maxVal) 
{
    double f = (double)rand() / RAND_MAX;
    return minVal + f * (maxVal - minVal);
}

// Функция для заполнения и вывода матрицы на экран
void fillAndPrintMatrix(vector<vector<double>>& mat, int m, int n, double k, char name) 
{
    cout << "\nМатрица " << name << ":\n";
    for (int i = 0; i < m; i++) 
    {
        for (int j = 0; j < n; j++) 
        {
            mat[i][j] = randomDouble(-k, 2 * k);
            cout << setw(8) << fixed << setprecision(2) << mat[i][j];
        }
        cout << endl;
    }
}

// Функция подсчета суммы отрицательных элементов в четных строках (2-я, 4-я и т.д.)
double sumNegInEvenRows(const vector<vector<double>>& mat, int m, int n) 
{
    double sum = 0.0;
    for (int i = 0; i < m; i++) 
    {
        // В пользовательской нумерации (с 1) четные строки имеют нечетные индексы (1, 3...)
        if ((i + 1) % 2 == 0) 
        { 
            for (int j = 0; j < n; j++) 
            {
                if (mat[i][j] < 0) 
                {
                    sum += mat[i][j];
                }
            }
        }
    }
    return sum;
}

int main() 
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    srand(time(0));

    int m, n;
    double k;

    // Ввод и проверка размеров матрицы
    do 
    {
        cout << "Введите количество строк m (2 <= m <= 5): ";
        cin >> m;
    } 
    while (m < 2 || m > 5);

    do 
    {
        cout << "Введите количество столбцов n (2 <= n <= 6): ";
        cin >> n;
    } 
    while (n < 2 || n > 6);

    // Ввод и проверка параметра k
    do 
    {
        cout << "Введите значение k (1.5 <= k <= 4.5): ";
        cin >> k;
    } 
    while (k < 1.5 || k > 4.5);

    // Создание трех матриц A, B, C
    vector<vector<double>> A(m, vector<double>(n));
    vector<vector<double>> B(m, vector<double>(n));
    vector<vector<double>> C(m, vector<double>(n));

    // Заполнение и вывод матриц
    fillAndPrintMatrix(A, m, n, k, 'A');
    fillAndPrintMatrix(B, m, n, k, 'B');
    fillAndPrintMatrix(C, m, n, k, 'C');

    // Вычисление сумм для каждой матрицы
    double sumA = sumNegInEvenRows(A, m, n);
    double sumB = sumNegInEvenRows(B, m, n);
    double sumC = sumNegInEvenRows(C, m, n);

    cout << "\nСуммы отрицательных элементов в четных строках:\n";
    cout << "Сумма A = " << sumA << endl;
    cout << "Сумма B = " << sumB << endl;
    cout << "Сумма C = " << sumC << endl;

    // Поиск максимальной суммы
    double maxSum = sumA;
    if (sumB > maxSum) maxSum = sumB;
    if (sumC > maxSum) maxSum = sumC;

    // Вывод имени (имен) матриц с учетом погрешности вещественных чисел
    const double EPS = 1e-6;
    cout << "\nМатрица(ы) с максимальной суммой: ";
    if (fabs(sumA - maxSum) < EPS) cout << "A ";
    if (fabs(sumB - maxSum) < EPS) cout << "B ";
    if (fabs(sumC - maxSum) < EPS) cout << "C ";
    cout << endl;

    return 0;
}
