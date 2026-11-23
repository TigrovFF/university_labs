#include <iostream>
#include <fstream>
#include <string>
#include <limits>

using namespace std;

string readFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "File not found: " << filename << endl;
        return "";
    }
    return string((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
}

string longestCommonSubstring(const string& a, const string& b) {
    size_t maxLen = 0;
    size_t bestPos = 0;
    for (size_t i = 0; i < a.size(); i++) {
        for (size_t j = 0; j < b.size(); j++) {
            size_t len = 0;

            while (i + len < a.size() && j + len < b.size() && a[i + len] == b[j + len]) {
                len++;
            }

            if (len > maxLen) {
                maxLen = len;
                bestPos = i;
            }
        }
    }

    return a.substr(bestPos, maxLen);
}

int main() {
    string file1, file2;
    char answer;

    do {
        cout << "Input a filename>";
        getline(cin, file1);

        cout << "Input a filename>";
        getline(cin, file2);

        string text1 = readFile(file1);
        string text2 = readFile(file2);

        if (text1.empty() || text2.empty()) {
            cout << "One of the files is empty or unavailable." << endl;
        }
        else {
            string result = longestCommonSubstring(text1, text2);
            cout << "Result: '" << result << "'" << endl;
        }

        cout << "Continue? (Y/N)>";
        cin >> answer;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

    } while (answer == 'Y' || answer == 'y');

    return 0;
}