// var 8
#include <iostream>
#include <limits>
using namespace std;

int main() {
    char YesNo;
    setlocale(LC_ALL, "RU");

    do {
        float x1, y1, x2, y2;

        cout << "Введите x1, y1 [-10, 10]: ";
        while (!(cin >> x1 >> y1) || cin.peek() != '\n'|| x1 < -10 || x1 > 10 || y1 < -10 || y1 > 10) {
            cout << "Ошибка! Введите два числа от -10 до 10: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        cout << "Введите x2, y2 [-10, 10]: ";
        while (!(cin >> x2 >> y2) || cin.peek() != '\n' || x2 < -10 || x2 > 10 || y2 < -10 || y2 > 10) {
            cout << "Ошибка! Введите два числа от -10 до 10: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        if (x1 == x2 && y1 == y2) {
            cout << "Точки совпадают, прямую провести нельзя.\n";
        } else if (x1 == x2) {
            cout << "Предупреждение: прямая вертикальная (x = " << x1 << ")\n";
        } else if (y1 == y2) {
            cout << "Предупреждение: прямая горизонтальная (y = " << y1 << ")\n";
        } else {
            float k = (y2 - y1) / (x2 - x1);
            float b = y1 - k * x1;
            cout << "k = " << k << ", b = " << b << "\n";
        }

        cout << "Continue (Y/N)? ";
        while (!(cin >> YesNo) || cin.peek() != '\n' || (YesNo != 'Y' && YesNo != 'y' && YesNo != 'N' && YesNo != 'n')) {
            cout << "Ошибка! Введите только Y или N: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    } while (YesNo == 'Y' || YesNo == 'y');

    return 0;
}
