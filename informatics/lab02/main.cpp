#include <iostream>
#include <limits>
#include <string>
#include <iomanip>
#include <cmath>
using namespace std;
char ContinueChoice() {
    char choice;
    cout << "Continue(Y/N): ";
    while (!(cin >> choice) || cin.peek() != '\n' || (choice != 'Y' && choice != 'y' && choice != 'N' && choice != 'n')) {
        cout << "Ошибка! Введите только Y или N: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return choice;
}
void input_deposit_rate(const string& prompt, const string& error, double& data) {
    cout << prompt;
    while (!(cin >> data) || cin.peek() != '\n' || data <= 0) {
        cout << error;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}
void input_months(const string& prompt, const string& error, int& data) {
    cout << prompt;
    while (!(cin >> data) || cin.peek() != '\n' || data <= 0) {
        cout << error;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}
int main() {
    setlocale(LC_ALL, "Russian");
    char YesNo;
    do {
        double deposit, rate, sum;
        int months;
        input_deposit_rate("Депозит: ", "Ошибка! Депозит должен быть положительным вещественным числом: ",deposit);
        input_deposit_rate("Ставка в долях: ", "Ошибка! Ставка должна быть положительным вещественным числом: ", rate);
        input_months("Количество месяцев: ", "Ошибка! Количество месяцев должно быть натуральным: ", months);
        sum = deposit * pow((1.0+rate), months);
        if (isinf(sum)) {
            cout << "Ошибка! Произошло переполнение, число слишком большое!\n";
        } else {
            cout << fixed << setprecision(2);
            cout << "Результат: " << sum << "\n";
        }
        YesNo = ContinueChoice();
    }
    while (YesNo == 'Y' || YesNo == 'y');
    return 0;
}