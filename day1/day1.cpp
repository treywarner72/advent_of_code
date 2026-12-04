#include <iostream>
#include <fstream>
#include <algorithm>
#include <set>

using namespace std;

int main() {
    ifstream in("input");
    string line;
    unordered_map<int,int> hash;
    priority_queue<pair<int,int>> max;
    priority_queue<pair<int,int>> min;
    while (getline(in, line)) {
        int num = stoi(line);
        hash[num]++;
    }
    for (auto &[k, v] : hash) {
        min.push({v, k});
        max.push({-v, k});
        if (min.size() > 3) min.pop();
        if (max.size() > 3) max.pop();
    }
    in.close();

    cout << "most repeated:" << endl;
    for (int i =0; i < 3; i ++) {
        cout << max.top().second << ", ";
        max.pop();
    }

    cout << endl << "least repeated:" << endl;
    for (int i =0; i < 3; i ++) {
        cout << min.top().second << ", ";
        min.pop();
    }
    cout << endl;

}


