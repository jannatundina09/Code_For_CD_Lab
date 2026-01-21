#include <iostream>
#include <string>
using namespace std;

bool isValid(string s)
{
    int i = 0;
    int n = s.length();

    while (i + 1 < n && s[i] == 'b' && s[i + 1] == 'a') {
        i += 2;
    }

    while (i < n && s[i] == 'b') {
        i++;
    }
    if (i < n && s[i] == 'a') {
        i++;
    }
    else {
        return false;
    }

    while (i < n) {
        if (s[i] == 'a') {
            i++;
        }
        else if (i + 2 < n && s[i] == 'b' && s[i + 1] == 'a') {
            if (s[i + 2] == 'a' || s[i + 2] == 'b') {
                i += 3;
            }
            else {
                return false;
            }
        }
        else {
            return false;
        }
    }

    return true;
}

int main()
{
    string input;
    cout << "Enter string to validate: ";
    cin >> input;

    if (isValid(input)) {
        cout << "The string is VALID" << endl;
    }
    else {
        cout << "The string is INVALID" << endl;
    }

    return 0;
}
