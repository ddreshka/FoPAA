#include <iostream>
#include <windows.h>

using namespace std;

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    int n = 0;
    bool found = false;

    do 
    {
        cout << "Введите количество строк n (до 12 (включительно)): ";
        cin >> n;

        if (n > 12 || n <= 0)
        {
            cout << "Ошибка!!! Введенное количество строк не совпадает с условиями." << endl;
            cin.clear ();
            cin.ignore(10000, '\n');
        }
    } 
    while (n > 12 || n <= 0);

    cin.ignore(10000, '\n');

    char stroki[12][51];
    char gotovoe[12][51];
    int gotovoe_count = 0;

    cout << "Введите " << n << " строк(и), каждая не более 50 символов:\n";

    for (int i = 0; i < n; i++) 
    {
        while (true) 
        {
            cout << "Строка " << i + 1 << ": ";
            cin.getline(stroki[i], 51);

            if (cin.fail()) 
            {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Ошибка: длина строки не должна превышать 50 символов.\n";
            }

            else 
            {
                break;
            }
        }
    }

    cout << "\nСтроки, содержащие не менее 3 букв из набора W, G, D, F:\n";

    for (int i = 0; i < n; ++i) 
    {
        int count = 0;
        
        for (int j = 0; stroki[i][j] != '\0'; j++) 
        {
            char c = stroki[i][j];
            if (c == 'w' || c == 'W' || c == 'g' || c == 'G' || c == 'd' || c == 'D' || c == 'f' || c == 'F') 
            {
                count++;
            }
        }

        if (count >= 3) 
        {
            int k = 0;
            while (stroki[i][k] != '\0') 
            {
                gotovoe[gotovoe_count][k] = stroki[i][k];
                k++;
            }
            gotovoe[gotovoe_count][k] = '\0';
            
            gotovoe_count++;
            found = true;
        }
    }

    for (int i = 0; i < gotovoe_count; ++i) 
    {
        cout << gotovoe[i] << "\n";
    }

    if (!found) 
    {
        cout << "!!! Строк не найдено." << endl;
    }

    return 0;
}
