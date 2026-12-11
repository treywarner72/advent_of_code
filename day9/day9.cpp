#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <initializer_list>
#include <queue>
#include <stack>

using namespace std;

struct Node {
    vector<int> directions; // right up left down
    vector<int> possible; // right up left down
    vector<int> forced; // right up left down
    bool locked;
    bool obstruction;
};

template <typename T>
std::ostream& operator<<(std::ostream& os, const std::vector<T>& vec) {
    os << "[";
    for (size_t i = 0; i < vec.size(); ++i) {
        os << vec[i];
        if (i < vec.size() - 1) {
            os << ", ";
        }
    }
    os << "]";
    return os;
}

void print_grid(vector<vector<Node>> grid) {
    for (int i = 0; i < grid.size(); i++) {
        for (int j = 0; j < grid.size(); j++) {
            if (grid[i][j].obstruction) {
                cout << '#';
            } else if (!grid[i][j].locked) {
                cout << '.';
            } else if (ranges::equal(grid[i][j].directions, initializer_list{1,0,1,0})) {
                cout << '-';
            } else if (ranges::equal(grid[i][j].directions, initializer_list{0,1,0,1})) {
                cout << '|';
            } else if (ranges::equal(grid[i][j].directions, initializer_list{1,0,0,1})) {
                cout << 'F';
            } else if (ranges::equal(grid[i][j].directions, initializer_list{0,0,1,1})) {
                cout << '7';
            } else if (ranges::equal(grid[i][j].directions, initializer_list{1,1,0,0})) {
                cout << 'L';
            } else if (ranges::equal(grid[i][j].directions, initializer_list{0,1,1,0})) {
                cout << 'J';
            } else {
                cout << '?';
            }
        }
        cout << endl;
    }
}

long long eval_grid(vector<vector<Node>> grid) {
    long long total = 0;
    for (int i = 0; i < grid.size(); i++) {
        for (int j = 0; j < grid.size(); j++) {
            int base = 0;
            if (grid[i][j].obstruction) {
            } else if (!grid[i][j].locked) {
            } else if (ranges::equal(grid[i][j].directions, initializer_list{1,0,1,0})) {
                base = 3;
            } else if (ranges::equal(grid[i][j].directions, initializer_list{0,1,0,1})) {
                base = 2;
            } else if (ranges::equal(grid[i][j].directions, initializer_list{1,0,0,1})) {
                base = 5;
            } else if (ranges::equal(grid[i][j].directions, initializer_list{0,0,1,1})) {
                base = 7;
            } else if (ranges::equal(grid[i][j].directions, initializer_list{1,1,0,0})) {
                base = 11;
            } else if (ranges::equal(grid[i][j].directions, initializer_list{0,1,1,0})) {
                base = 13;
            } else {
                throw runtime_error("illegal");
            }
            total+=((1+i)+1000*(j))*base;
        }
    }
    return total;
}

void calculate_possible_forced(vector<vector<Node>>& grid, int i, int j) {
    if (grid[i][j].locked || grid[i][j].obstruction) return;
    grid[i][j].possible = {1,1,1,1};
    if (j==grid.size()-1 || grid[i][j+1].obstruction || (grid[i][j+1].locked && !grid[i][j+1].directions[2])) grid[i][j].possible[0] = 0;
    if (i==0 || grid[i-1][j].obstruction || (grid[i-1][j].locked && !grid[i-1][j].directions[3])) grid[i][j].possible[1] = 0;
    if (j==0 || grid[i][j-1].obstruction || (grid[i][j-1].locked && !grid[i][j-1].directions[0])) grid[i][j].possible[2] = 0;
    if (i==grid.size()-1 || grid[i+1][j].obstruction || (grid[i+1][j].locked && !grid[i+1][j].directions[1])) grid[i][j].possible[3] = 0;


    // deduce necessity from locked
    grid[i][j].forced = {0,0,0,0};
    if (j!=grid.size()-1 && (grid[i][j+1].locked && grid[i][j+1].directions[2])) grid[i][j].forced[0] = 1;
    if (i!=0 && (grid[i-1][j].locked && grid[i-1][j].directions[3])) grid[i][j].forced[1] = 1;
    if (j!=0 && (grid[i][j-1].locked && grid[i][j-1].directions[0])) grid[i][j].forced[2] = 1;
    if (i!=grid.size()-1 && (grid[i+1][j].locked && grid[i+1][j].directions[1])) grid[i][j].forced[3] = 1;
}

int main() {
    string line;
    int size = 140;
    vector<vector<Node>> grid(size, vector<Node>(size));
    for (int i = 0; i < size; i++) {
        for (int j =0; j < size; j++) {
            char c;
            cin >> c;
            switch (c) {
                case '#': grid[i][j].obstruction = true; break;
                case '-': grid[i][j].directions = {1,0,1,0}; grid[i][j].locked=true; break;
                case '|': grid[i][j].directions = {0,1,0,1}; grid[i][j].locked=true; break;
                case 'F': grid[i][j].directions = {1,0,0,1}; grid[i][j].locked=true; break;
                case '7': grid[i][j].directions = {0,0,1,1}; grid[i][j].locked=true; break;
                case 'L': grid[i][j].directions = {1,1,0,0}; grid[i][j].locked=true; break;
                case 'J': grid[i][j].directions = {0,1,1,0}; grid[i][j].locked=true; break;
                case '.': grid[i][j].directions = {0,0,0,0}; break;
            }
        }
    }

    bool nothing = false;
    while (!nothing) {
        nothing = true;
        for (int i = 0; i < size; i++) {
            for (int j =0; j < size; j++) {
                if (grid[i][j].locked || grid[i][j].obstruction) continue;
                //cout << i << "," << j << endl;
                grid[i][j].possible = {1,1,1,1};
                if (j==size-1 || grid[i][j+1].obstruction || (grid[i][j+1].locked && !grid[i][j+1].directions[2])) grid[i][j].possible[0] = 0;
                if (i==0 || grid[i-1][j].obstruction || (grid[i-1][j].locked && !grid[i-1][j].directions[3])) grid[i][j].possible[1] = 0;
                if (j==0 || grid[i][j-1].obstruction || (grid[i][j-1].locked && !grid[i][j-1].directions[0])) grid[i][j].possible[2] = 0;
                if (i==size-1 || grid[i+1][j].obstruction || (grid[i+1][j].locked && !grid[i+1][j].directions[1])) grid[i][j].possible[3] = 0;

                int sum = accumulate(grid[i][j].possible.begin(), grid[i][j].possible.end(), 0);
                if (sum == 1) throw runtime_error("how");
                else if (sum == 2) {
                    nothing=false;
                    grid[i][j].directions = grid[i][j].possible;
                    grid[i][j].locked = true;
                    //cout << "locked " << i << "," << j << ": " << possible << endl;
                }
                // deduce necessity from locked
                grid[i][j].forced = {0,0,0,0};
                if (j!=size-1 && (grid[i][j+1].locked && grid[i][j+1].directions[2])) grid[i][j].forced[0] = 1;
                if (i!=0 && (grid[i-1][j].locked && grid[i-1][j].directions[3])) grid[i][j].forced[1] = 1;
                if (j!=0 && (grid[i][j-1].locked && grid[i][j-1].directions[0])) grid[i][j].forced[2] = 1;
                if (i!=size-1 && (grid[i+1][j].locked && grid[i+1][j].directions[1])) grid[i][j].forced[3] = 1;

                sum = accumulate(grid[i][j].forced.begin(), grid[i][j].forced.end(), 0);
                if (sum == 2) {
                    nothing=false;
                    grid[i][j].directions = grid[i][j].forced;
                    grid[i][j].locked = true;
                }
            }
        }
        //cout << "pass done" << endl;
        //print_grid(grid);
    }
    cout << "cost: " << eval_grid(grid) << endl;


    // now its time to do DFS constraint propogation
    priority_queue<pair<int, pair<int,int>>> pq;
    for (int i = 0; i < size; i++) {
        for (int j =0; j < size; j++) {
            if (!grid[i][j].locked && !grid[i][j].obstruction) {
                int forced = accumulate(grid[i][j].forced.begin(), grid[i][j].forced.end(), 0);
                int possible = accumulate(grid[i][j].possible.begin(), grid[i][j].possible.end(), 0);
                int priority = max(forced, 4-possible);
                pq.push({priority, {i,j}});
            }
        }
    }
    vector<pair<int,int>> work_order;
    while (!pq.empty()) {
        work_order.push_back(pq.top().second); pq.pop();
    }

    // denote the searches as vector of quadruples
    // at each time, copy grid, make all the changes, this should be legal
    // for the next choice, look at the possibilities, only add to stack if neighbors are good, and each forced neighbor's neighbor is good
    // good = possible >= 2 && forced <= 2. forced = possible == 2 || forced == 2

    stack<vector<Node>> search;
    search.push({});
    vector<Node> fin;
    //cout << work_order.size() << endl;
    int iter = 0;
    bool printt = false;
    while (!search.empty()) {
        vector<Node> config = search.top(); search.pop();
        iter++;
        printt = (iter % 100) == 0;
        if (printt)
        cout << "searching... " << config.size() << "/" << work_order.size() << endl;
        vector<vector<Node>> work_grid(grid);
        for (int i = 0; i < config.size(); i++) {
            auto coords = work_order[i];
            work_grid[coords.first][coords.second] = config[i];
        }
        if (config.size() == work_order.size()) {

            vector<vector<bool>> visited(size, vector<bool>(size, false));
            int pi = 0; int pj = 0;
            int direction=-1;
            do {
                //cout << pi << "," << pj << endl;
                visited[pi][pj] = true;
                auto possible_dirs = work_grid[pi][pj].directions;
                for (int i = 0; i < 4; i++) {
                    bool done = false;
                    if (possible_dirs[i] && i != direction) {
                        switch (i) {
                             case 0: pj++; direction = 2; done = true; break;
                             case 1: pi--; direction = 3; done = true; break;
                             case 2: pj--; direction = 0; done = true; break;
                             case 3: pi++; direction = 1; done = true; break;
                        }
                    }
                    if (done) break;
                } 
            } while (pi != 0 || pj !=0);
            
            bool all = true;
            for (int i = 0; i < size; i++) {
                for (int j = 0; j < size; j++) {
                    if (!visited[i][j] && !work_grid[i][j].obstruction) {all = false; break;}
                }
            }
            if (all) {
                fin = config; break;
            }
            else {
                cout << "oof" <<endl;
                continue;
            }
        }
        int mi = work_order[config.size()].first;
        int mj = work_order[config.size()].second;
        //print_grid(work_grid);
        //cout << "looking at: " << mi << ", " << mj << endl;
        vector<int> directions = {0,0,1,1};
        calculate_possible_forced(work_grid,mi,mj);
        //cout << "possible: " << work_grid[mi][mj].possible << endl;
        //cout << "forced: " << work_grid[mi][mj].forced << endl;
        do {
            bool ok = true;
            for (int i = 0; i < 4; i++) {
                if (work_grid[mi][mj].forced[i] && !directions[i]) ok = false;
                if (!work_grid[mi][mj].possible[i] && directions[i]) ok = false;
            }
            if (!ok) continue;
            //cout << "adding: " << directions << endl;
                
            Node to_add = work_grid[mi][mj]; to_add.locked=true;
            to_add.directions = directions;
            work_grid[mi][mj] = to_add;


            // if i can loop around without getting to any unlocked, then no good
            ok = true;
            vector<vector<bool>> lvisited(size, vector<bool>(size, false));
            int pi = mi; int pj = mj;
            int direction=-1;
            do {
                //cout << pi << "," << pj << endl;
                auto possible_dirs = work_grid[pi][pj].directions;
                if (accumulate(possible_dirs.begin(),possible_dirs.end(),0) == 0) break;
                if (lvisited[pi][pj]) {ok = false; break;}
                lvisited[pi][pj] = true;
                for (int i = 0; i < 4; i++) {
                    bool done = false;
                    if (possible_dirs[i] && i != direction) {
                        switch (i) {
                             case 0: pj++; direction = 2; done = true; break;
                             case 1: pi--; direction = 3; done = true; break;
                             case 2: pj--; direction = 0; done = true; break;
                             case 3: pi++; direction = 1; done = true; break;
                        }
                    }
                    if (done) break;
                } 
            } while (true);

            if (!ok && config.size()+1 < work_order.size()) { if (printt) cout << "closed loop" << endl; continue; }


            // time to propogate 
            ok = true; 
            queue<pair<int,int>> look;
            look.push({mi-1,mj});
            look.push({mi+1,mj});
            look.push({mi,mj-1});
            look.push({mi,mj+1});

            vector<vector<bool>> visited(size, vector<bool>(size, false));
            visited[mi][mj] = true;
            
            while (!look.empty()) {
                int li = look.front().first;
                int lj = look.front().second;
                look.pop();

                if (li<0 || lj<0 || li>=size || lj>=size) continue;
                if (work_grid[li][lj].locked || work_grid[li][lj].obstruction) continue;
                if (visited[li][lj]) continue;

                visited[li][lj] = true;

                calculate_possible_forced(work_grid,li,lj);
                int forced = accumulate(work_grid[li][lj].forced.begin(), work_grid[li][lj].forced.end(), 0);
                int possible = accumulate(work_grid[li][lj].possible.begin(), work_grid[li][lj].possible.end(), 0);
                if (forced>2 || possible<2) {ok = false; break; }
                else if (forced==2 || possible==2) {
                    look.push({li-1,lj});
                    look.push({li+1,lj});
                    look.push({li,lj-1});
                    look.push({li,lj+1});
                }
            }

            if (!ok) { 
                if (printt) cout << "cut somethign! " << endl;
                continue; }
            vector<Node> new_config(config);
            new_config.push_back(to_add);
            search.push(new_config);

        } while (next_permutation(directions.begin(), directions.end()));
    }


    for (int i = 0; i < fin.size(); i++) {
        auto coords = work_order[i];
        grid[coords.first][coords.second] = fin[i];
    }

    //print_grid(grid);
    cout << "cost: " << eval_grid(grid) << endl;
    
}
