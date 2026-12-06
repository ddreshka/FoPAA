#include <iostream>
#include <windows.h>
#include <cstdlib>
#include <ctime>
#include <iomanip>

using namespace std;

// для заполнения массива ранд числами с точкой
void fillArray(double arr[], int n, double p) 
{
    double leftBound = 0.5 * p;
    double rightBound = 3.5 * p;

    for (int i = 0; i < n; i++) 
    {
        double randomFraction = (double)rand() / RAND_MAX;
        arr[i] = leftBound + randomFraction * (rightBound - leftBound);
    }
}

// для вывода 
void printArray(const double arr[], int n) 
{
    cout << fixed << setprecision(2);
    cout << "\nСформированный массив:\n";
    
    for (int i = 0; i < n; i++) 
    {
        cout << arr[i] << " ";
    }

    cout << endl;

    for (int i = 0; i < n; i++) 
    {
        cout << "[" << i << "] = " << arr[i] << "   ";
    }
    
    cout << endl;
}

// индексы и сумма элементов из диапазона [min+(max-min)/2, max]
void printRangeIndicesAndSum(const double arr[], int n) 
{
    double minVal = arr[0];
    double maxVal = arr[0];

    for (int i = 1; i < n; i++) 
    {
        if (arr[i] < minVal) 
        {
            minVal = arr[i];
        }

        if (arr[i] > maxVal) 
        {
            maxVal = arr[i];
        }
    }

    double rangeStart = minVal + (maxVal - minVal) / 2.0;
    double sum = 0.0;

    cout << "\nМин. элемент (min): " << minVal << endl;
    cout << "Макc. элемент (max): " << maxVal << endl;
    cout << "Искомый диапазон: [" << rangeStart << ", " << maxVal << "]" << endl;

    cout << "\nИндексы подходящих элементов: ";
    for (int i = 0; i < n; i++) 
    {
        if (arr[i] >= rangeStart && arr[i] <= maxVal) 
        {
            cout << i << " ";
            sum += arr[i];
        }
    }

    cout << "\nСумма этих элементов: " << sum << endl;
}

int main() 
{

    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    srand(time(0));

    int n;
    double p;

    do 
    {
        cout << "Введите размер массива n (от 1 до 10): ";
        cin >> n;
        
        if (n < 1 || n > 10)
        {
            cout << "Ошибка!!! Введенный размер не совпадает с условиями." << endl;
            cin.clear ();
            cin.ignore(10000, '\n');
        }
    } 
    while (n < 1 || n > 10);

    do 
    {
        cout << "Введите значение p (p >= 2): ";
        cin >> p;

        if (p < 2)
        {
            cout << "Ошибка!!! Введенное значение не совпадает с условиями." << endl;
            cin.clear ();
            cin.ignore(10000, '\n');
        }
    } 
    while (p < 2);

    double arr[10];

    fillArray(arr, n, p);
    printArray(arr, n);
    printRangeIndicesAndSum(arr, n);

    return 0;
}