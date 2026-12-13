/*
Question:
On a house, there are 100 decorations in total, 1st decoration is a heart, 2nd decoration is a star,
3rd decoration is a heart, 4th and 5th decorations are stars. 
(After heart number n, there are n stars afterwards)
How many hearts are there in those 100 decorations?
*/

#include <iostream>
using namespace std;

int main() {
        int total = 100;
        int pos = 0;
        int hearts = 0;
        int n = 1;

        while (pos < total) {
                pos++;
                hearts++;
                for (int i = 0; i < n && pos < total; i++) {
                        pos++;
                }
                n++;
        }
        cout << hearts << endl;
        return 0;
}