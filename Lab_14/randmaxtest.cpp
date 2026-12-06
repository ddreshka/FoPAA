#include <iostream>
#include <cstdlib>
#include <windows.h>

using namespace std;

int main ()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    cout << long(RAND_MAX);

    return 0;
}
