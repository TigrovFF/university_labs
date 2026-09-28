#include <iostream>
#include <limits>
using namespace std;
char ContinueChoise() {
    char Choice;
    cout << "Continue(Y/N): ";
    while (!(cin >> Choice) || cin.peek() != '\n' || (Choice != 'Y' && Choice != 'y' && Choice != 'N' && Choice != 'n')) {
        cout << "Ошибка! Введите только Y или N: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return Choice;
}
int main() {
    setlocale(LC_ALL, "RU");
    char YesNo;
    do {

        YesNo = ContinueChoise();
    }
    while (YesNo == 'Y' || YesNo == 'y');
    return 0;
}