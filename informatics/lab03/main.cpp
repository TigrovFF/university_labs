#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>

using namespace std;

void printt(const vector<int>& arr) {
    cout << "Current array: [";
    for (int i = 0; i < arr.size(); ++i) {
        cout << arr[i];
        if (i + 1 < arr.size()) {
            cout << ", ";
        }
    }
    cout << "]\n";
}

char continueChoice() {
    char choice;
    cout << "Continue? (Y/N)>";
    while (!(cin >> choice) || cin.peek() != '\n' ||
           (choice != 'Y' && choice != 'y' && choice != 'N' && choice != 'n')) {
        cout << "Ошибка! Введите Y или N";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return choice;
}

int main() {

    int n;
    cout << "Введите количество элементов последовательности: ";
    while (!(cin >> n) || n <= 0) {
        cout << "Количество должно быть натуральным: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    vector<int> arr(n);
    for (int i = 0; i < n; ++i) {
        cout << "Введите число #" << (i + 1) << ">";
        while (!(cin >> arr[i])) {
            cout << "Ошибка! некорректное число: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    printt(arr);

    char yesNo;
    do {
        int left, right;
        cout << "Введите границы сегмента: ";
        while (!(cin >> left >> right) || cin.peek() != '\n' || left < 1 || right > n || left > right) {
            cout << "Некорректные границы (должно быть: 1 <= left <= right <= " << n << "). Повторите ввод: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        string AscDesc;
        cout << "Введите порядок сортировки (asc/desc)>";
        while (!(cin >> AscDesc) || (AscDesc != "asc" && AscDesc != "desc") || cin.peek() != '\n') {
            cout << "Введите 'asc' или 'desc': ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        vector<int>::iterator start_it = arr.begin() + (left - 1);
        vector<int>::iterator end_it = arr.begin() + right;

        if (AscDesc == "asc") {
            sort(start_it, end_it);
        } else {
            sort(start_it, end_it, greater<int>());
        }

        printt(arr);

        yesNo = continueChoice();
    } while (yesNo == 'Y' || yesNo == 'y');

    return 0;
}