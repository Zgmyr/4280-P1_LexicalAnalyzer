/* testMain.cpp
 * Zachary Gmyr
 * Last Updated: 10.12.2026
 * Description: Testing/experimental driver for brainstorming LA implementation
 */

#include <iostream>
#include <string>
#include <utility>
#include <fstream>
#include "scanner.h"

using namespace std;

void printCharsNLines(const string);
pair<char, int> getNextChar(ifstream&);
void scanner(const string);

void updateTk(Token& token) {
    token.lineNum = 1;
    token.tokenID = GOtk;
    token.tokenInstance = "go";
}

Token createTk(TokenID id, string instance, int line) {
    return {id, instance, line};
}

int main() {

    // testing KW_LOOKUP using small KEYWORDS table from scanner.cpp
    // for (const auto& [word, token] : KEYWORDS) {
    //     cout << "Keyword: " << word
    //         << ", Token ID: " << token << endl;
    // }
    
    
    // testing table representation using named final transitions
    // constexpr int FINAL_INT = 1002;
    // constexpr int ERROR_INT = -4;

    // const int testTable[2][3] = {
    //     {0, 1, FINAL_INT},
    //     {1, ERROR_INT, FINAL_INT}
    // };

    // for (int r=0; r<2; r++) {
    //     for (int c=0; c<3; c++) {
    //         cout << "[" << r << "][" << c << "] " << testTable[r][c] << endl;
    //     }
    // }
    
    Token token = createTk(IDtk, "x438", 7);
    cout << "token ID: " << token.tokenID << endl;
    cout << "instance: " << token.tokenInstance << endl;
    cout << "line num: " << token.lineNum << endl;    

    updateTk(token);

    cout << "token ID: " << token.tokenID << endl;
    cout << "instance: " << token.tokenInstance << endl;
    cout << "line num: " << token.lineNum << endl;



    
    
    
    // 1st test: reading individual characters & line number
    // printCharsNLines("InputFile.fs26s2");

    // 2nd test: read characters via getNextChar(), with peek() lookahead
    // scanner("InputFile.fs26s2");
    
    
    return 0;
}

/* printCharsNLines
 * pass "InputFile.fs26s2" to print each character & line# count.
 * demonstrates how ifstream can be used to get each char,
 * and how line numbers can be tracked when reading an input file.
 */
void printCharsNLines(const string filename) {
    ifstream inputF(filename);
    
    int counter = 0;
    int lines = 0;
    bool sawCharacter = false;
    bool endedWithNewline = false;
    char c;
    while (inputF.get(c)) {
        sawCharacter = true;
        endedWithNewline = (c == '\n');
        if (c == '\n') {
            lines++;
        }
        else {
            cout << "[" << counter++ << "]: " << c << endl;
        }
    }
    // The final unterminated line also counts as a line.
    if (sawCharacter && !endedWithNewline)
        lines++;

    cout << "Lines = " << lines << endl;
}

/* getNextChar:
 * takes an input file (ref) & gets the next character.
 * demonstrates how a preprocessor filter could be called by scanner(),
 * and then returns a pair (char, line#), tracking line numbers across calls.
 * Note: static line number persists if this function is used with a new file.
 * Comments and whitespace are NOT filtered by this experiment.
 */
pair<char, int> getNextChar(ifstream& infile) {
    static int lineNum = 1;
    char nextCh;

    if (!infile.get(nextCh)) {
        return {'\0', lineNum};
    }

    int currentLine = lineNum;

    if (nextCh == '\n') {
        lineNum++;
    }

    return {nextCh, currentLine};
}

/* scanner:
 * accepts a filename to open as an ifstream & reads characters until EOF.
 * demonstrates how scanner can call a preprocessor filter for the next
 * character & line#, while using peek() to look ahead without consuming.
 * displays newline characters as '\n' & detects EOF through lookahead.
 */
void scanner(const string filename) {
    ifstream inputF(filename);

    // file error
    if (!inputF.is_open()) {
        cerr << "Error opening file: " << filename << endl;
        return;
    }

    while (true) {
        auto [nextCh, lineNum] = getNextChar(inputF);

        if (!inputF) {
            break;
        }

        int lookahead = inputF.peek();

        cout << "Next char= ";

        if (nextCh == '\n')
            cout << "\\n";
        else
            cout << nextCh;

        cout << ", Line#= " << lineNum
            << ", Lookahead= ";

        if (lookahead == char_traits<char>::eof())
            cout << "EOF";
        else if (lookahead == '\n')
            cout << "\\n";
        else
            cout << static_cast<char>(lookahead);

        cout << endl;
    }
}