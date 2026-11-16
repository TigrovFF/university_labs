#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <cstring>
#include <limits>
#include <clocale>

using namespace std;

void func(char s[], int n, char result[]) {
    result[0] = '\0';
    char word[100];
    int i = 0;
    while (s[i] != '\0') {
        int j = 0;
        while (s[i] != ' ' && s[i] != '\0') {
            word[j++] = s[i++];
        }

        word[j] = '\0';

        if (j != n) {
            if (strlen(result) > 0)
                strcat(result, " ");
            strcat(result, word);
        }

        if (s[i] == ' ')
            i++;
    }
}

int find(char s[], char buk) {
    int cnt = 0;
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] == buk)
            cnt++;
    }
    return cnt;
}

int main() {


    setlocale(LC_ALL, "RU");

    ifstream fin("input.txt");
    ofstream fout("output.txt");

    if (!fin.is_open()) {
        cout << "Не удалось открыть файл input.txt!" << endl;
        return 1;
    }

    if (!fout.is_open()) {
        cout << "Не удалось открыть файл output.txt!" << endl;
        return 1;
    }

    int n;

    if (!(fin >> n)) {
        cout << "Ошибка! В первой строке файла должно быть целое число n!" << endl;
        return 1;
    }

    if (n < 0) {
        cout << "Ошибка! n не может быть отрицательным!" << endl;
        return 1;
    }

    fin.ignore(numeric_limits<streamsize>::max(), '\n');

    char s[1000];
    char result[1000];

    while (fin.getline(s, 1000)) {

        if (strlen(s) == 0 || strspn(s, "\t") == strlen(s)) {
            fout << "Ошибка: пустая строка" << endl;
        }
        else {
            func(s, n, result);
            fout << result << endl;
        }
    }

    fin.close();
    fout.close();

    return 0;
}
