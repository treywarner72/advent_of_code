#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <unordered_map>

using namespace std;

int main() {
    ifstream file("input.txt");
    string input;
    getline(file, input);
    vector<int> ints(input.size());
    for (int i = 0; i < input.size(); i++) {
        switch (input[i]) {
            case 'r': ints[i] = 0;
            break;
            case 'o': ints[i] = 1;
            break;
            case 'y': ints[i] = 2;
            break;
            case 'g': ints[i] = 3;
            break;
            case 'b': ints[i] = 4;
            break;
            case 'v': ints[i] = 5;
            break;
        }
    }

    int total_dist = 0;
    int current = 0;
    for (auto& i : ints) {
        total_dist += i-current;
        if (i <= current) total_dist += 6;
        current = i;
    }    

    cout << "Total dist: " << total_dist << endl;

    // rearrange to rvbgyo
    // so 6 * count r
    int revised_dist = 0;
    unordered_map<char, int> occ;
    for (auto & c : input) occ[c]++;

    revised_dist += 6 * occ['r'];
    int dist_to_next=5;
    char to_visit[] = {'v', 'b', 'g', 'y', 'o'};
    for (auto & c : to_visit) {
        if (occ.count(c)) {
            revised_dist += 6 * (occ[c] - 1) + dist_to_next;
            dist_to_next=5;
        } else {
            dist_to_next--;
        }
    }

    cout << "Revised dist: " << revised_dist << endl;
}
