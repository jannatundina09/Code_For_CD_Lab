#include <iostream>
using namespace std;
bool isSpace(char c) {
    return c == ' ';
}
bool re_a_star(string s) {
    for (char c : s) {
        if (isSpace(c)) continue;
        if (c != 'a') return false;
    }
    return true;
}

bool re_a_plus_b(string s) {
    char letter = ' ';
    for (char c : s) {
        if (isSpace(c)) continue;
        if (letter == ' ') letter = c;
        else return false;
    }
    return (letter == 'a' || letter == 'b');
}
bool re_ab(string s) {

    string t = "";
    for (char c : s) if (!isSpace(c)) t += c;

    return (t == "ab");
}

bool re_a_or_b_star(string s) {
    for (char c : s) {
        if (isSpace(c)) continue;
        if (c != 'a' && c != 'b') return false;
    }
    return true;
}

int main() {

    string s;
    int ch;

    cout << "Enter string: ";
    getline(cin, s);

    cout << "\nChoose Regular Expression:\n";
    cout << "1. a*\n";
    cout << "2. a + b\n";
    cout << "3. ab\n";
    cout << "4. (a + b)*\n";
    cout << "Your choice: ";
    cin >> ch;

    bool ok = false;

    if (ch == 1) ok = re_a_star(s);
    if (ch == 2) ok = re_a_plus_b(s);
    if (ch == 3) ok = re_ab(s);
    if (ch == 4) ok = re_a_or_b_star(s);

    if (ok)
        cout << "\nValid String\n";
    else
        cout << "\nInvalid String\n";

    return 0;
}



