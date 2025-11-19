#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <cctype>
using namespace std;

// Check if token is a keyword
bool isKeyword(const string& token) {
    string keywords[] = { "int", "float", "double", "char", "void",
                         "return", "if", "else", "while", "for", "main" };
    for (string k : keywords) {
        if (token == k) return true;
    }
    return false;
}

// Check if identifier
bool isIdentifier(const string& token) {
    if (!isalpha(token[0]) && token[0] != '_') return false;
    for (char c : token) {
        if (!isalnum(c) && c != '_') return false;
    }
    return true;
}

// Check if number
bool isNumber(const string& token) {
    for (char c : token) {
        if (!isdigit(c)) return false;
    }
    return true;
}

// Print table row
void printRow(string token, string type) {
    cout << "| " << left << setw(15) << token
<< "| " << left << setw(15) << type << "|\n";
}

int main() {
    ifstream file("sample.txt");
    string line, token;

    if (!file) {
        cout << "Error: Cannot open sample.txt!" << endl;
        return 1;
    }

    // Print table header
    cout << "-----------------------------------------\n";
    cout << "| TOKEN          | TYPE            |\n";
    cout << "-----------------------------------------\n";

    while (getline(file, line)) {
        token = "";

        for (int i = 0; i < line.size(); i++) {

            char ch = line[i];

            // Word or number
            if (isalnum(ch) || ch == '_') {
                token += ch;
            }
            else {
                if (!token.empty()) {
                    if (isKeyword(token))
                        printRow(token, "KEYWORD");
                    else if (isNumber(token))
                        printRow(token, "CONSTANT");
                    else if (isIdentifier(token))
                        printRow(token, "IDENTIFIER");

                    token = "";
                }

                // Operators
                if (ch == '+' || ch == '-' || ch == '*' || ch == '/' ||
                    ch == '=' || ch == '<' || ch == '>')
                {
                    printRow(string(1, ch), "OPERATOR");
                }
                // Punctuation
                else if (ch == '{' || ch == '}' || ch == '(' || ch == ')' ||
                    ch == ';' || ch == ',')
                {
                    printRow(string(1, ch), "PUNCTUATION");
                }
            }
        }

        // Last token in line
        if (!token.empty()) {
            if (isKeyword(token))
                printRow(token, "KEYWORD");
            else if (isNumber(token))
                printRow(token, "CONSTANT");
            else if (isIdentifier(token))
                printRow(token, "IDENTIFIER");
        }
    }

    cout << "-----------------------------------------\n";

    return 0;
}

