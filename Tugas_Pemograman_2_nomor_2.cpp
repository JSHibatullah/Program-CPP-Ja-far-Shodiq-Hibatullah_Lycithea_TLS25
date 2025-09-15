#include <iostream>
#include <vector>
using namespace std;


string my_reverse(const string &s) {
    string t = s;
    int i = 0, j = (int)t.size() - 1;
    while (i < j) {
        char tmp = t[i];
        t[i] = t[j];
        t[j] = tmp;
        ++i; --j;
    }
    return t;
}
bool is_vowel(char c) {
    char x = c;
    if ('A' <= x && x <= 'Z') x = x - 'A' + 'a';
    return (x=='a' || x=='e' || x=='i' || x=='o' || x=='u');
}

string encrypt_machine(const string &word) {
    if (word.empty()) return "";

    // 1. remove vowels (preserve case of consonants)
    string cons;
    for (char c : word) if (!is_vowel(c)) cons.push_back(c);

    // 2. reverse using user-defined function
    string rev_cons = my_reverse(cons);

    // 3. get ascii code of first char of original (as INTEGER first)
    int ascii_code = int(word[0]);            // store as int first
    string ascii_str = to_string(ascii_code);

    // 4. insert ascii_str at position ceil(len/2)
    int n = (int)rev_cons.size();
    int pos = (n + 1) / 2; // ceil(n/2) in 1-based -> insert after pos chars -> 0-based insert index = pos
    // example: n=3 -> pos=(3+1)/2=2 -> insert at index 2 => after 2 chars (0,1) then rest
    string result = rev_cons.substr(0, pos) + ascii_str + rev_cons.substr(pos);
    return result;
}

// demo main
int main() {
    vector<string> tests = {"banana", "Jakarta", "TANGERANG", "German", "germane"};
    for (auto &w : tests) {
        cout << w << " -> " << encrypt_machine(w) << "\n";
    }
    // interactive
    string s;
    cout << "Enter a word to encrypt (or empty to exit): ";
    while (getline(cin, s)) {
        if (s.empty()) break;
        cout << s << " -> " << encrypt_machine(s) << "\n";
        cout << "Enter a word to encrypt (or empty to exit): ";
    }
    return 0;
}
