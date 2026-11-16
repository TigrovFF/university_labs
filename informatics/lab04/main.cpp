#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

string readFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("File not found: " + filename);
    }
    ostringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

string longestCommonSubstring(const string& s1, const string& s2) {
    const string& a = (s1.size() >= s2.size()) ? s1 : s2;
    const string& b = (s1.size() >= s2.size()) ? s2 : s1;

    vector<size_t> prev(b.size() + 1, 0);
    vector<size_t> curr(b.size() + 1, 0);

    size_t maxLen = 0;
    size_t endIdx = 0;

    for (size_t i = 1; i <= a.size(); ++i) {
        for (size_t j = 1; j <= b.size(); ++j) {
            if (a[i - 1] == b[j - 1]) {
                curr[j] = prev[j - 1] + 1;
                if (curr[j] > maxLen) {
                    maxLen = curr[j];
                    endIdx = i;
                }
            } else {
                curr[j] = 0;
            }
        }
        swap(prev, curr);
    }

    return a.substr(endIdx - maxLen, maxLen);
}

int main() {
    cout << "Longest common substring\n";

    while (true) {
        string fn1, fn2;

        cout << "Input a filename>";
        if (!getline(cin, fn1)) break;

        cout << "Input a filename>";
        if (!getline(cin, fn2)) break;

        try {
            string text1 = readFile(fn1);
            string text2 = readFile(fn2);
            cout << "Result: '" << longestCommonSubstring(text1, text2) << "'\n";
        } catch (const exception& e) {
            cerr << "Error: " << e.what() << '\n';
        }

        cout << "Continue? (Y/N)>";
        string ans;
        if (!getline(cin, ans) || ans.empty() || (ans[0] != 'Y' && ans[0] != 'y')) {
            break;
        }
    }

    return 0;
}