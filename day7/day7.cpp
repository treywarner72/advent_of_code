#include <iostream>
#include <unordered_map>
#include <utility>
#include <vector>
#include <unordered_set>

using namespace std;


struct Position;

unordered_map<string,Position> map;
unordered_map<string,vector<string>> ref_list;

struct Position {
    string base;
    int type;
    pair<int,int> coords;
    string from;
    pair<string, string> between;

    Position() {
        throw runtime_error("Undefined position");
    }
    Position(int x, int y) {
        this->coords = make_pair(x,y);
        this->type = 1;
    }
    Position(string from, int x, int y) {
        this->from = from;
        this->coords = make_pair(x,y);
        this->type = 2;
    }
    Position(string from, string to) {
        this->between = make_pair(from, to);
        this->type = 3;
    }

    pair<int,int> locate() {
        if (this->type == 1) return this->coords;
        if (this->type == 2) {
            pair<int,int> c = map[this->from].locate();
            c.first = c.first + this->coords.first;
            c.second = c.second + this->coords.second;
            return c;
        }
        else {
            auto a = map[this->between.first].locate();
            auto b = map[this->between.second].locate();
            return make_pair((a.first+b.first)/2, (a.second+b.second)/2);
        }
    }

};

ostream& operator<<(ostream& os, const Position& p) {
    if (p.type == 1) {
        os << "(" << p.coords.first << ", " << p.coords.second << ")";
    }
    else if (p.type == 2) {
        os << "[" << p.from << " + " << "(" << p.coords.first << ", " << p.coords.second << ")]" ;
    }
    else if (p.type == 3) {
        os << "[" << p.between.first << ", " << p.between.second << "]";
    }
    return os; 
}

template <typename T>
std::ostream& operator<<(std::ostream& os, const std::vector<T>& vec) {
    os << "[";
    for (size_t i = 0; i < vec.size(); ++i) {
        os << vec[i] << (i + 1 < vec.size() ? ", " : "");
    }
    return os << "]";
}


int main() {
    string line;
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
            map.emplace(key, Position(nums[0],nums[1]));
        }
        else if (type == 2) {
            map.emplace(key, Position(strs[0],nums[0],nums[1]));
            ref_list[key].push_back(strs[0]);
            ref_list[strs[0]].push_back(key);
        }
        else if (type == 3) {
            map.emplace(key, Position(strs[0],strs[1]));
            ref_list[key].push_back(strs[0]);
            ref_list[key].push_back(strs[1]);
            ref_list[strs[0]].push_back(key);
            ref_list[strs[1]].push_back(key);
        }
        nums.clear();
        strs.clear();

    }


    auto pp = [] (pair<int,int> p ) { return to_string(p.first) + ", " + to_string(p.second); };

    cout << "SHOVEL: " <<  pp(map["SHOVEL"].locate()) << endl;

    unordered_set<string> front;
    unordered_set<string> back;
    unordered_set<string> front_border;

    for (auto &[k,v] : map) {
        try {
            v.locate();
            front.insert(k);
        } catch (...) {
            back.insert(k);
            for (auto & n : ref_list[k]) {
                try {
                    map[n].locate();
                    front_border.insert(n);
                } catch(...) {}
            }
        }
    }

    // compute all paths from X to known
    vector<vector<string>> active_paths = {{"X"}};
    vector<vector<string>> finished_paths;

    int depth = 0;
    while (!active_paths.empty()) {
        cout << "Depth: " << depth++ 
         << " | Active: " << active_paths.size() 
         << " | Finished: " << finished_paths.size() << "\n";
        vector<vector<string>> next_paths;

        for (auto& path : active_paths) {
            if (front.count(path.back())) {
                finished_paths.push_back(std::move(path));
                continue;
            }

            for (const string& s : ref_list[path.back()]) {
                if (find(path.begin(), path.end(), s) == path.end()) {
                    vector<string> extended = path;
                    extended.push_back(s);
                    next_paths.push_back(std::move(extended));
                }
            }
        }

        active_paths = std::move(next_paths);
    }
    cout << ref_list["X"] << endl;
    cout << ref_list["WJB"] << endl;
    cout << ref_list["FFQ"] << endl;
    cout << ref_list["SGVMND"] << endl;

    return 0;

    int total = 0;
    for (auto &[k,v] : map) {
        try {
            v.locate();
            total ++;
            front.insert(k);
        } catch (...) {
            back.insert(k);
            for (auto & n : ref_list[k]) {
                try {
                    map[n].locate();
                    front_border.insert(n);
                } catch(...) {}
            }
        }
    }
    
    for (auto & b : front_border) {
        cout << "border " << b << ": ";
        for (auto & n : ref_list[b]) {
            try {
                map[n].locate();
            } catch(...) {
                if (map.count(n))
                    cout << n << "'" <<map[n] << "'; ";
                else
                    cout << n << "; ";
            }
        }
        cout << endl;
    }

    cout << front_border.size() << endl;

}
