#include <iostream>
#include <windows.h>
#include <cstdlib>
#include <ctime>

using namespace std;

// для заполнения массива ранд числами
void fillArray(int arr[], int m, int k) 
{
    for (int i = 0; i < m; i++) 
    {
        arr[i] = -k + rand() % (2 * k + 1);
    }
}


// для вывода
void printArray(const int arr[], int m, const string& name) 
{
    cout << name << ": ";

    for (int i = 0; i < m; i++) 
    {
        cout << arr[i] << " ";
    }

    cout << endl;
}

void printSumMultiplesOf4(const int arr[], int m, const string& name) 
{
    int sum = 0;
    bool found = false;

    for (int i = 0; i < m; i++) 
    {
        if (arr[i] % 4 == 0) 
        {
            sum += arr[i];
            found = true;
        }
    }

    if (found) 
    {
        cout << "Сумма элементов, кратных 4, в " << name << ": " << sum << endl;
    } 
    else 
    {
        cout << "В " << name << " нет элементов, кратных 4." << endl;
    }
}


int main() 
{

    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    srand(time(0)); 

    int m, k;

    do 
    {
        cout << "Введите размер массивов m (от 1 до 7): ";
        cin >> m;
        
        if (m < 1 || m > 7)
        {
            cout << "Ошибка!!! Введенный размер не совпадает с условиями." << endl;
            cin.clear ();
            cin.ignore(10000, '\n');
        }
    } 
    while (m < 1 || m > 7);

    do 
    {
        cout << "Введите значение k (от 4 до 8): ";
        cin >> k;

        if (k <= 3 || k >= 9)
        {
            cout << "Ошибка!!! Введенное значение не совпадает с условиями." << endl;
            cin.clear ();
            cin.ignore(10000, '\n');
        }
    } 
    while (k <= 3 || k >= 9);

    int array1[7], array2[7], array3[7], array4[7];

    fillArray(array1, m, k);
    fillArray(array2, m, k);
    fillArray(array3, m, k);
    fillArray(array4, m, k);

    cout << "\nСформированные массивы:\n";
    printArray(array1, m, "array1");
    printArray(array2, m, "array2");
    printArray(array3, m, "array3");
    printArray(array4, m, "array4");

    cout << "\nРезультат:\n";
    printSumMultiplesOf4(array1, m, "array1");
    printSumMultiplesOf4(array2, m, "array2");
    printSumMultiplesOf4(array3, m, "array3");
    printSumMultiplesOf4(array4, m, "array4");

    return 0;
}



// -8 b 8 нет