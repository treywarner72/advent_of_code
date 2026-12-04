#include <iostream>
#include <fstream>
#include <algorithm>
#include <set>
#include <vector>

using namespace std;

int minseq(string in) {

    if (in.find_first_not_of('?') == string::npos) return 1;

    string subseq = in.substr(in.find_first_not_of('?'), in.find_last_not_of('?')-in.find_first_not_of('?')+1);

    //below was wrong
    //if (subseq.find('?') == string::npos) return subseq.size();

    // now find n unique chars
    int unq = 0;
    set<char> seen;
    for (char& c : subseq) seen.insert(c);
    unq = seen.size() - 1;
    
    // now scan. the minimum length is unq
    string recurrence_base = subseq.substr(0,unq);
    
    bool found = false;
    int add_len = -1; 

    while (!found) {
        add_len++;
        string recurrence = recurrence_base + string(add_len, '?');
        found = true; // then set to false in loop
        for (int i = unq; i < subseq.size(); i++) {
            int req_index = i % recurrence.size();
            if (subseq[i] == '?') continue;
            if (recurrence[req_index] == '?') recurrence[req_index] = subseq[i];
            else if (recurrence[req_index] != subseq[i]) {
                found = false;
                break;
            }
        }
    }

    return unq + add_len;
}


int main() {
    ifstream in("input");
    string line;
    string longline;
    int total = 0;

    while (getline(in, line)) {
        total += minseq(line);
        longline += line;
    }
    /*string test[] = {"rgbrgbrgbr", "o??v???y", "??bg?v??", "??b?????", "???"};
    for (auto & s : test) {
        cout << s << ": " << minseq(s) << endl;
    }*/
    cout << total << endl;

    cout << minseq(longline) << endl;

}


