
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

string keywords[] = {
    "int","float","double","char","void","if","else",
    "while","for","return","using","namespace","main"
};
int keywordCount = 13;

bool isKeyword(string s) {
    for (int i = 0; i < keywordCount; i++) {
        if (keywords[i] == s) return true;
    }
    return false;
}

int main() {
    ifstream file("sample.txt");
    if (!file.is_open()) {
        cout << "Cannot open file!" << endl;
        return 0;
    }

    string line;
    int lineNo = 1;
    bool inMultiline = false;

    while (getline(file, line)) {
        cout << "Line " << lineNo++ << ":" << endl;

        for (int i = 0; i < line.size(); i++) {
            char ch = line[i];

            if (inMultiline) {
                if (ch == '*' && i + 1 < line.size() && line[i + 1] == '/') {
                    inMultiline = false;
                    i++;
                }
                continue;
            }

            if (ch == '/' && i + 1 < line.size()) {
                if (line[i + 1] == '/') break;
                if (line[i + 1] == '*') {
                    inMultiline = true;
                    i++;
                    continue;
                }
            }

            if (isspace(ch)) continue;

            if (ch == '"') {
                string s = "\"";
                i++;
                while (i < line.size() && line[i] != '"') {
                    s += line[i++];
                }
                s += '"';
                cout << s << " -> string literal" << endl;
                continue;
            }

            if (ch == '\'') {
                string s = "'";
                i++;
                s += line[i++];
                if (line[i] == '\'') s += "'";
                cout << s << " -> character literal" << endl;
                continue;
            }

            if (isalnum(ch) || ch == '_') {
                string word = "";
                while (i < line.size() && (isalnum(line[i]) || line[i] == '_')) {
                    word += line[i++];
                }
                i--;

                if (isKeyword(word))
                    cout << word << " -> keyword" << endl;
                else if (isdigit(word[0]))
                    cout << word << " -> number" << endl;
                else
                    cout << word << " -> identifier" << endl;

                continue;
            }

            if (i + 1 < line.size()) {
                string op = "";
                op += ch;
                op += line[i + 1];
                if (op == "<<" || op == ">>" || op == "==" || op == ">=" || op == "<=") {
                    cout << op << " -> operator" << endl;
                    i++;
                    continue;
                }
            }


            if (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '=' ||
                ch == '<' || ch == '>' || ch == '!') {
                cout << ch << " -> operator" << endl;
                continue;
            }
            if (ch == ';' || ch == '(' || ch == ')' || ch == '{' ||
                ch == '}' || ch == ',' ) {
                cout << ch << " -> punctuation" << endl;
                continue;
            }
        }

        cout << endl;
    }

    return 0;
}
