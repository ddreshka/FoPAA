#include <iostream>
#include <iomanip>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <windows.h>

using namespace std;

double randomDouble(double minVal, double maxVal) 
{
    double f = (double)rand() / RAND_MAX;
    return minVal + f * (maxVal - minVal);
}

void fillAndPrintMatrix(double mat[5][6], int m, int n, double k, char name) 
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

double sumNegInEvenRows(const double mat[5][6], int m, int n) 
{
    double sum = 0.0;
    for (int i = 0; i < m; i++) 
    {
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

    do 
    {
        cout << "Введите количество строк m (2 <= m <= 5): ";
        cin >> m;

        if (m < 2 || m > 5)
        {
            cout << "Введенное количество строк не совпадает с условиями." << endl;
        }
    } 
    while (m < 2 || m > 5);

    do 
    {
        cout << "Введите количество столбцов n (2 <= n <= 6): ";
        cin >> n;

        if (n < 2 || n > 6)
        {
            cout << "Введенное количество столбцов не совпадает с условиями." << endl;
        }
    } 
    while (n < 2 || n > 6);

    do 
    {
        cout << "Введите значение k (1.5 <= k <= 4.5): ";
        cin >> k;

        if (k < 1.5 || k > 4.5)
        {
            cout << "Введенное значение не совпадает с условиями." << endl;
        }
    } 
    while (k < 1.5 || k > 4.5);

    // 3 матрицы A, B, C
    double A[5][6];
    double B[5][6];
    double C[5][6];

    // заполнение и вывод матриц
    fillAndPrintMatrix(A, m, n, k, 'A');
    fillAndPrintMatrix(B, m, n, k, 'B');
    fillAndPrintMatrix(C, m, n, k, 'C');

    double sumA = sumNegInEvenRows(A, m, n);
    double sumB = sumNegInEvenRows(B, m, n);
    double sumC = sumNegInEvenRows(C, m, n);

    cout << "\nСуммы отрицательных элементов в четных строках:\n";
    cout << "Сумма A = " << sumA << endl;
    cout << "Сумма B = " << sumB << endl;
    cout << "Сумма C = " << sumC << endl;

    double maxSum = sumA;
    if (sumB > maxSum) maxSum = sumB;
    if (sumC > maxSum) maxSum = sumC;

    const double EPS = 1e-6;
    cout << "\nМатрица(ы) с максимальной суммой: ";
    if (fabs(sumA - maxSum) < EPS) cout << "A ";
    if (fabs(sumB - maxSum) < EPS) cout << "B ";
    if (fabs(sumC - maxSum) < EPS) cout << "C ";
    cout << endl;

    return 0;
}
