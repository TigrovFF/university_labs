#include <iostream>
using namespace std;
int main() {
    char YesNo;
    do {
        long a;
        cout << "Введите натуральное число: ";
        cin >> a;
        while (a<=0) {
            cout << "Ошибка! Введите целое положительное число: ";
            cin >> a;
        }
        cout << a << endl;
        do {
            if (a % 2 == 0) {
                a = a / 2;
            } else {
                a = a * 3 + 1;
            }
            cout << a << endl;
        } while (a != 1);
        cout << "Continue (Y/N)? ";
        cin >> YesNo;
    }
    while (YesNo == 'Y' || YesNo == 'y');

    return 0;
}