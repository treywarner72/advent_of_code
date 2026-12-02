#include <iostream>
#include <fstream>
#include <algorithm>
#include <set>

using namespace std;

int main() {
    ifstream in("day1input");
    string line;
    unordered_map<int,int> hash;
    priority_queue<pair<int,int>> max;
    priority_queue<pair<int,int>> min;
    while (getline(in, line)) {
        int num = stoi(line);
        hash[num]++;
        max.push({hash[num], num});
    }
    for (auto &[k, v] : hash) {
        min.push({-v, k});
    }
    in.close();

    cout << "most repeated:" << endl;
    set<int> seen;
    while (seen.size() < 3) {
        if (!seen.contains(max.top().second)) {
            seen.insert(max.top().second);
            cout << max.top().second << ", ";
        }
        max.pop();
    }

    cout << endl << "least repeated:" << endl;
    for (int i =0; i < 3; i ++) {
        cout << min.top().second << ", ";
        min.pop();
    }
    cout << endl;

}


