#include <iostream>
using namespace std;

int scorer(int score, int distance) {
    return score;
}

int main() {
    char starr;
    int highscore = 0;
    cout << "Start (y/n) ";
    while (true) {
        cin >> starr;
        if (starr == 'n') {
            break;
        }
        else {

        }
        cout << "GAMEOVER\n Replay? (y/n) ";
    }
}