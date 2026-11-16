//v10
#include <iostream>
#include <limits>
#include <string>
#include <ctime>

using namespace std;

char ContinueChoice();
char InputModeChoice();
void getValidInt(const string& prompt, int& value, int min_val, int max_val);
void fillRandom(int* arr, int n);
void fillConsole(int* arr, int n);
void printArray(const int* arr, int n);
int main() {
    setlocale(LC_ALL, "RU");
    srand(time(NULL));

    char choice;
    do {
        int n;
        getValidInt("Введите размер массива N (1 < N < 20): ", n, 1, 20);

        int* arr = new int[n];

        char mode = InputModeChoice();
        if (mode == 'r' || mode == 'R') {
            fillRandom(arr, n);
            printArray(arr, n);
        } else {
            fillConsole(arr, n);
        }

        bool extremum = false;

        if (arr[0] > arr[1]) {
            cout << "Позиция: " << 0 << ", Значение: " << arr[0] << " (Максимум)" << endl;
            extremum = true;
        }
        else if (arr[0] < arr[1]) {
            cout << "Позиция: " << 0 << ", Значение: " << arr[0] << " (Минимум)" << endl;
            extremum = true;
        }

        for (int i = 1; i < n - 1; ++i) {
            if (arr[i] > arr[i - 1] && arr[i] > arr[i + 1]) {
                cout << "Позиция: " << i << ", Значение: " << arr[i] << " (Максимум)" << endl;
                extremum = true;
            }
            else if (arr[i] < arr[i - 1] && arr[i] < arr[i + 1]) {
                cout << "Позиция: " << i << ", Значение: " << arr[i] << " (Минимум)" << endl;
                extremum = true;
            }
        }

        if (arr[n - 1] > arr[n - 2]) {
            cout << "Позиция: " << n - 1 << ", Значение: " << arr[n - 1] << " (Максимум)" << endl;
            extremum = true;
        }
        else if (arr[n - 1] < arr[n - 2]) {
            cout << "Позиция: " << n - 1 << ", Значение: " << arr[n - 1] << " (Минимум)" << endl;
            extremum = true;
        }

        if (!extremum) {
            cout << "Локальные экстремумы не найдены." << endl;
        }

        delete[] arr;

        choice = ContinueChoice();
    } while (choice == 'Y' || choice == 'y');

    return 0;
}

char InputModeChoice() {
    char mode;
    cout << "Выберите режим (r - рандомная генерация, c - ввод с консоли): ";
    while (!(cin >> mode) || cin.peek() != '\n' || (mode != 'r' && mode != 'R' && mode != 'c' && mode != 'C')) {
        cout << "Ошибка. Введите 'r' (рандом) или 'c' (консоль): ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return mode;
}

char ContinueChoice() {
    char choice;
    cout << "Continue(Y/N): ";
    while (!(cin >> choice) || cin.peek() != '\n' || (choice != 'Y' && choice != 'y' && choice != 'N' && choice != 'n')) {
        cout << "Continue(Y/N): ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return choice;
}

void getValidInt(const string& prompt, int& value, int min_val, int max_val) {
    cout << prompt;
    while (!(cin >> value) || cin.peek() != '\n' || value <= min_val || value >= max_val) {
        cout << prompt;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}
void fillRandom(int* arr, int n) {
    for (int i = 0; i < n; ++i) {
        arr[i] = 1 + rand() % 100;
    }
}

void fillConsole(int* arr, int n) {
    for (int i = 0; i < n; ++i) {
        cout << "Введите натуральное число[" << i << "]: ";
        while (!(cin >> arr[i]) || cin.peek() != '\n' || arr[i] <= 0 || arr[i] >= 1000000000) {
            cout << "Ошибка! Введите натуральное число[" << i << "]: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}
void printArray(const int* arr, int n) {
    cout << "Сгенерированный массив: ";
    for (int i = 0; i < n; ++i) {
        cout << arr[i] << " ";
    }
    cout << endl;
}