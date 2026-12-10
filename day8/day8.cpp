#include <iostream>
#include <unordered_map>
#include <cmath>

using namespace std;

unordered_map<long long, char> known;

char char_at(string seed, long long n) {
    if (n < seed.size()) return seed[n];
    if (known.count(n)) return known[n];
    // we need to find which iteration it is, and which char within it
    // it 1: 7, it 2: 8-9, maybe just use a loop
    // no, (1+it) it = 2(n-front)
    long long match = 2 * (n-seed.size());
    long long root = static_cast<long long>(sqrtl(match)); 
    long long sum = root * (root + 1) / 2;
    if (sum +seed.size() <= n) root++;
    long long new_place = n - (root) * (root - 1) / 2 - seed.size();
    char c = char_at(seed, 2*root - new_place-2);
    known.emplace(n, c);
    return c;
}


int main() {
    string seed = "rqfdhsgw";


    for (int i = 0; i < 16; i++ ) {
        cout << char_at(seed,i+1297);
    }
    cout << endl;
    for (int i = 0; i < 16; i++ ) {
        cout << char_at(seed,i+1297+100000000000000);
    }
    cout << endl;

}
