#include <string>
#include <iostream>

using namespace std;

// Проверяет, содержит ли подстрока все символы T
bool containsAll(string substr, string T) {
    int countT[256] = {0};
    int countSub[256] = {0};

    for (char c : T)
        countT[c]++;
    for (char c : substr)
        countSub[c]++;

    for (char c : T) {
        if (countSub[c] < countT[c])
            return false;
    }
    return true;
}

string minWindow(string S, string T) {
    string result;
    int minLen = 1000000; // Большое число

    for (int i = 0; i < S.length(); ++i) {
        for (int j = i; j < S.length(); ++j) {
            string sub = S.substr(i, j - i + 1);
            if (containsAll(sub, T) && sub.length() < minLen) {
                minLen = sub.length();
                result = sub;
            }
        }
    }

    return result.empty() ? "Не найдено" : result;
}

int main() {
    cout << minWindow("ADOBECODEBANC", "ABC") << endl; // BANC
    cout << minWindow("a", "aa") << endl; // Не найдено

    return 0;
}
