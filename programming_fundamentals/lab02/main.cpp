//var03
#define _USE_MATH_DEFINES
#include <iostream>
#include <iomanip>
#include <limits>
#include <cmath>

using namespace std;

char continueChoice() {
    char choice;
    cout << "Continue? (Y/N)>";

    while (!(cin >> choice) || cin.peek() != '\n' ||
           (choice != 'Y' && choice != 'y' &&
            choice != 'N' && choice != 'n')) {

        cout << "Ошибка! Введите Y или N: ";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    return choice;
}

int main() {
    char choice;

    do {
        double x;

        cout << "Введите x (-1 < x < 1): ";

        while (!(cin >> x) || cin.peek() != '\n' || x <= -1 || x >= 1) {
            cout << "Ошибка! x должен удовлетворять -1 < x < 1: ";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        double gamma;

        cout << "Введите количество членов N или требуемую точность alpha: ";

        while (!(cin >> gamma) || cin.peek() != '\n' || gamma <= 0) {
            cout << "Ошибка! Значение должно быть больше нуля: ";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        int n = 0;
        double term = x;
        double sum = 0.0;
        double alpha = 0.0;

        cout << setprecision(10);

        cout << "\n";
        cout << setw(5) << "n"
             << setw(18) << "an"
             << setw(18) << "Sn"
             << setw(18) << "alpha_n"
             << '\n';


        if (gamma == int(gamma)) {

            int N = int(gamma);

            for (int i = 0; i <= N; i++) {

                sum += term;

                term = term * x * x * x * x * (4.0 * n + 1.0) / (4.0 * n + 5.0);

                alpha = abs(term/sum);

                cout << setw(5) << n
                     << setw(18) << term
                     << setw(18) << sum
                     << setw(18) << alpha
                     << '\n';

                n++;
            }
        }
        else {

            do {
                sum += term;

                term = term * x * x * x * x * (4.0 * n + 1.0) / (4.0 * n + 5.0);

                alpha = abs(term/sum);

                cout << setw(5) << n
                     << setw(18) << term
                     << setw(18) << sum
                     << setw(18) << alpha
                     << '\n';

                n++;

            } while (alpha > gamma);
        }


        choice = continueChoice();

    } while (choice == 'Y' || choice == 'y');

    return 0;
}