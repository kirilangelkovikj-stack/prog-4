#include <iostream>
#include <fstream>
#include <string>
#include <locale>
#include <limits>
using namespace std;

const wchar_t BASECHAR = L'а';

wchar_t mkd(const int i) {
    if (i <= 7) return static_cast<wchar_t>(BASECHAR + i);
    if (i == 8) return static_cast<wchar_t>(BASECHAR + 8);
    if (i <= 23) return static_cast<wchar_t>(BASECHAR + i + 1);

    switch (i) {
        case 24: return L'ѓ';
        case 25: return L'ѕ';
        case 26: return L'ј';
        case 27: return L'љ';
        case 28: return L'њ';
        case 29: return L'ќ';
        case 30: return L'џ';
        default: return L'\0';
    }
}

int rmkd(const wchar_t c) {
    if (c >= L'а' && c <= L'з')
        return static_cast<int>(c - BASECHAR);

    if (c == L'и') return 8;

    if (c >= L'к' && c <= L'ш')
        return static_cast<int>(c - BASECHAR) - 1;

    if (c == L'ѓ') return 24;
    if (c == L'ѕ') return 25;
    if (c == L'ј') return 26;
    if (c == L'љ') return 27;
    if (c == L'њ') return 28;
    if (c == L'ќ') return 29;
    if (c == L'џ') return 30;

    return -1;
}

struct Node {
    int f;
    bool last;
    wchar_t c;
    Node** p;

    Node(const wchar_t c) : c(c) {
        p = new Node*[31];

        for (int i = 0; i < 31; i++) {
            p[i] = nullptr;
        }

        last = false;
        f = -2;
    }

    ~Node() {
        for (int i = 0; i < 31; i++) {
            delete p[i];
        }

        delete[] p;
    }

    void add(const wchar_t c) {
        int t = rmkd(c);

        if (t < 0 || t >= 31) return;

        if (!last && f != -1) {
            for (int i = 0; i < 31; i++) {
                if (p[i] != nullptr && t != i) {
                    f = -1;
                    break;
                }
            }
        }

        if (p[t] == nullptr) {
            if (f == -2) {
                f = t;
            }

            p[t] = new Node(mkd(t));
        }
    }
};

void funk(Node* R, const wstring& s) {
    Node* curr = R;

    for (int i = 0; i < s.size(); i++) {
        int idx = rmkd(s[i]);

        if (idx < 0 || idx >= 31) {
            return;
        }

        curr->add(s[i]);
        curr = curr->p[idx];
    }

    curr->last = true;
    curr->f = -1;
}

void loadDictionary(Node* R) {
    wifstream file("dictionary.txt");

    if (!file.is_open()) {
        wcout << L"Dictionary file not found!\n";
        wcout << L"Make sure dictionary.txt is in the working directory.\n";
        return;
    }

    wstring word;
    int count = 0;

    while (file >> word) {
        funk(R, word);
        count++;
    }

    file.close();

    wcout << L"Loaded " << count << L" words!\n\n";
}

void print(Node* R) {
    Node* curr = R;
    wstring prefix = L"";

    while (true) {
        while (curr->f >= 0) {
            curr = curr->p[curr->f];

            if (curr == nullptr) return;

            prefix += curr->c;
        }

        wcout << L"\nCurrent word: " << prefix;

        if (curr->last) {
            wcout << L" (complete word)";
        }

        wcout << L"\n";

        bool hasNext = false;

        for (int i = 0; i < 31; i++) {
            if (curr->p[i] != nullptr) {
                hasNext = true;
                wcout << L"-" << mkd(i) << L"\n";
            }
        }

        if (!hasNext) {
            wcout << L"No more characters.\n";
            return;
        }

        wcout << L"Enter next character (empty line to stop): ";

        wstring input;
        getline(wcin, input);

        if (input.empty()) {
            return;
        }

        int idx = rmkd(input[0]);

        if (idx < 0 || idx >= 31 || curr->p[idx] == nullptr) {
            wcout << L"Character not found!\n";
            continue;
        }

        curr = curr->p[idx];
        prefix += input[0];
    }
}

int main() {
    locale loc("");

    locale::global(loc);
    wcin.imbue(loc);
    wcout.imbue(loc);

    Node R(L' ');

    loadDictionary(&R);

    while (true) {
        wcout << L"0: exit\n";
        wcout << L"1: add word\n";
        wcout << L"2: check word, char by char\n";
        wcout << L"3: add n words\n\n";

        int t = 0;
        wcin >> t;

        wcin.ignore(numeric_limits<streamsize>::max(), L'\n');

        if (t == 0) {
            break;
        }

        if (t == 1) {
            wstring s;
            wcin >> s;

            funk(&R, s);

            wcin.ignore(numeric_limits<streamsize>::max(), L'\n');
        }
        else if (t == 2) {
            wcout << L"Press Enter to stop.\n";
            print(&R);
        }
        else if (t == 3) {
            int n;
            wcin >> n;

            for (int i = 0; i < n; i++) {
                wstring s;
                wcin >> s;

                funk(&R, s);
            }

            wcin.ignore(numeric_limits<streamsize>::max(), L'\n');
        }
    }

    return 0;
}

