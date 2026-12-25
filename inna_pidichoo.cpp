#include <algorithm>
#include <iostream>
#include <random>
#include <set>
#include <string>
using namespace std;

int main() {
    string digits = "0123456789";
    mt19937 gen(random_device{}());
    shuffle(digits.begin(), digits.end(), gen);
    string secret = digits.substr(0, 4);
    cout << "Guess the 4-digit code (no repeated digits).\n";

    int tries = 8;
    while (tries > 0) {
        string guess;
        cout << tries << " tries left: ";
        if (!(cin >> guess)) return 0;

        set<char> unique(guess.begin(), guess.end());
        if (guess.size() != 4 || unique.size() != 4 ||
            guess.find_first_not_of("0123456789") != string::npos) {
            cout << "Enter 4 different digits.\n";
            continue;
        }
        if (guess == secret) {
            cout << "You cracked it!\n";
            return 0;
        }
        int exact = 0, misplaced = 0;
        for (int i = 0; i < 4; ++i) {
            if (guess[i] == secret[i]) ++exact;
            else if (secret.find(guess[i]) != string::npos) ++misplaced;
        }
        cout << "Right place: " << exact << ", wrong place: " << misplaced << '\n';
        --tries;
    }
    cout << "Out of tries. The code was " << secret << '\n';
}