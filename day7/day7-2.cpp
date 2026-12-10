#include <iostream>
#include <unordered_map>
#include <utility>
#include <vector>
#include <unordered_set>
#include <ranges>
#include <algorithm>

using namespace std;

unordered_map<string, pair<int,int>> map;

struct Equation {
    vector<int> coeffs;
    vector<string> points;
    pair<int,int> rhs;

    Equation(vector<int> coeffs, vector<string> points, pair<int,int> rhs) : coeffs(coeffs), points(points), rhs(rhs) {}
    
    bool solved() {
        for (auto & s : points) { if (!map.count(s)) return false; }
        return true;
    }

    bool solve () {
        pair<int,int> eq = rhs;
        string unknown = "";
        int unknown_coeff = 0;
        for (auto [i, s] : views::enumerate(points)) {
            if (!map.count(s))  {
                if (unknown != "") return false;
                unknown = s;
                unknown_coeff = coeffs[i];
            } else {
                eq.first += -1 * coeffs[i] * map[s].first;
                eq.second += -1 * coeffs[i] * map[s].second;
            }
        }
        if (unknown != "") {
            eq.first /= unknown_coeff;
            eq.second /= unknown_coeff;
            map.emplace(unknown, eq);
            return true;
        }
        return false;
    }
};

ostream& operator<<(ostream& os, const Equation& p) {
    for (auto [i, s] : views::enumerate(p.points)) {
        os << p.coeffs[i];
        if (!map.count(s))  {
            os << s;
        } else {
            os << "(" << map[s].first << "," << map[s].second << ")";
        }
        os << " ";
    }
    os << "= (" << p.rhs.first << "," << p.rhs.second << ")";
    return os;
}

vector<Equation> eqs;


Equation combine(string k, Equation a, Equation b) {
    int coeff2 = -1 * a.coeffs[find(a.points.begin(), a.points.end(), k) - a.points.begin()];
    int coeff1 = b.coeffs[find(b.points.begin(), b.points.end(), k) - b.points.begin()];
    //cout << "coeffs: " << coeff1 << ", " << coeff2 << endl;
    vector<int> new_coeffs(a.coeffs.begin(), a.coeffs.end());

    for (auto  & i : new_coeffs) i*=coeff1;
    vector<string> new_points(a.points.begin(), a.points.end());
    pair<int,int> new_rhs = {coeff1 * a.rhs.first + coeff2 * b.rhs.first, coeff1 * a.rhs.second + coeff2 * b.rhs.second };
    for (auto [i,p] : views::enumerate(b.points)) {
        if (ranges::contains(new_points, p))  { 
            int spot = find(new_points.begin(), new_points.end(), p) - new_points.begin();
            new_coeffs[spot] += coeff2 * b.coeffs[i];
        }
        else {
            new_points.push_back(p);
            new_coeffs.push_back(coeff2 * b.coeffs[i]);
        }
    }

    auto zipped = views::zip(new_coeffs, new_points);

    auto ret = std::ranges::remove_if(zipped, [](const auto& pair) {
        return std::get<0>(pair) == 0;
    });

    auto new_size = std::ranges::distance(zipped.begin(), ret.begin());

    new_coeffs.resize(new_size);
    new_points.resize(new_size);
    return Equation(new_coeffs, new_points, new_rhs);

}


int main() {
    string line;
    int total = 0;
    while (getline(cin, line)) {
        size_t start = 0;
        size_t end = line.find(" ");


        int type=-1;
        vector<int> nums;
        vector<string> strs;

        string key = line.substr(start, end-start);
        start = end + 1;
        end = line.find(" ", start);


        bool time_to_end = false;
        while (!time_to_end) {
            if (end == string::npos) time_to_end = true;
            string token = line.substr(start, end-start);

            if (token == "at") type = 1;
            else if (token == "from") type = 2;
            else if (token == "between") type = 3;
            else if (token == "is" || token == "and");
            else { 
                try {
                int num = stoi(token);
                nums.push_back(num);    
            } catch (...) {
               strs.push_back(token); 
            }
            }
            start = end + 1;
            end = min(line.find(" ", start), line.find(",", start));
        }

        if (type == 1) {
            map[key] = {nums[0],nums[1]};
        }
        else if (type == 2) {
            eqs.push_back(Equation({1,-1}, {key, strs[0]}, {nums[0], nums[1]}));
        }
        else if (type == 3) {
            eqs.push_back(Equation({1,1,-2}, {strs[0], strs[1], key}, {0,0}));
        }
        total++;
        nums.clear();
        strs.clear();

    }

    cout << map.size() << endl;
    cout << eqs.size() << endl;
    bool done = false;
    while (!done) {
        done = true;
        for (auto & eq : eqs) {
            if (eq.solve()) done = false;
        }
        cout <<"pass: " <<  map.size() << endl;
    }
    
    cout << "SHOVEL: " << map["SHOVEL"].first << ", " << map["SHOVEL"].second << endl;

    bool done_done = false;
    
    while (!done_done) {
        done_done = true;

        unordered_map<string,vector<Equation>> eqs_with;
        for (auto & eq : eqs) {
            if (!eq.solved()) {
                for (auto& p : eq.points) {
                    if (!map.count(p)) {
                        eqs_with[p].push_back(eq);
                    }
                }
            }
        }
        
        for (auto &[k,v] : eqs_with) {
            //cout << k << ": \n";
            if (v.size() >= 2) {
                for (const auto& [a, b] : std::views::cartesian_product(v, v)) {
                    eqs.push_back(combine(k,a,b));
                    //cout << "  " << eqs.back() << endl;
                }
            }
        }

        done = false;
        while (!done) {
            done = true;
            for (auto & eq : eqs) {
                if (eq.solve()) { done = false; done_done = false;}
            }
            cout <<"pass: " <<  map.size() << endl;
            if (map.count("X"))
            cout << "X: " << map["X"].first << ", " << map["X"].second << endl;
        }

    }

    cout << "X: " << map["X"].first << ", " << map["X"].second << endl;
}
