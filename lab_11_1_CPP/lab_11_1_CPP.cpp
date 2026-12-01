#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <windows.h>

using namespace std;

bool isComma(const string& ch) {
    return ch == ",";
}

bool isDash(const string& ch) {
    return ch == "-" || ch == "\xE2\x80\x93" || ch == "\xE2\x80\x94";
}

vector<string> splitUtf8(const string& line) {
    vector<string> chars;
    size_t i = 0;

    while (i < line.size()) {
        unsigned char b = static_cast<unsigned char>(line[i]);
        size_t len = 1;

        if ((b & 0x80) == 0) {
            len = 1;
        }
        else if ((b & 0xE0) == 0xC0) {
            len = 2;
        }
        else if ((b & 0xF0) == 0xE0) {
            len = 3;
        }
        else if ((b & 0xF8) == 0xF0) {
            len = 4;
        }

        if (i + len > line.size()) {
            len = 1;
        }

        chars.push_back(line.substr(i, len));
        i += len;
    }

    return chars;
}

int countCommaDashPairs(ifstream& f) {
    string line;
    int count = 0;

    while (getline(f, line)) {
        vector<string> s = splitUtf8(line);
        if (s.size() < 3) {
            continue;
        }

        for (size_t j = 1; j + 1 < s.size(); ++j) {
            if (isComma(s[j - 1]) && isDash(s[j + 1])) {
                ++count;
            }
        }
    }

    return count;
}

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    string fileName;
    cout << "Введіть ім'я вхідного текстового файлу: ";
    getline(cin, fileName);

    while (!fileName.empty() && (fileName.front() == ' ' || fileName.front() == '\t')) {
        fileName.erase(fileName.begin());
    }
    while (!fileName.empty() && (fileName.back() == ' ' || fileName.back() == '\t' || fileName.back() == '\r')) {
        fileName.pop_back();
    }

    if (fileName.empty()) {
        cout << "Помилка: ім'я файлу не може бути порожнім." << endl;
        return 1;
    }

    ifstream f(fileName);
    if (!f.is_open()) {
        cout << "Помилка: не вдалося відкрити файл \"" << fileName << "\"." << endl;
        return 1;
    }

    int total = countCommaDashPairs(f);
    f.close();

    if (total > 0) {
        cout << "Так, у файлі є такі елементи. Кількість: " << total << endl;
    }
    else {
        cout << "Ні, у файлі немає таких елементів." << endl;
    }

    return 0;
}



//                   C:\Users\laptop\Desktop\test.txt