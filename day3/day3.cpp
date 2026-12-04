#include <iostream>
#include <fstream>
#include <algorithm>
#include <set>
#include <vector>

using namespace std;

int main() {
    ifstream in("input.txt");
    string line;
    vector<string> grid;
    while (getline(in, line)) {
        grid.push_back(line);
    }

    int cnt1 = 0;
    int cnt2 = 0;

    for (int i = 0; i < grid.size(); i ++) {

        for (int j = 0; j < grid[0].size(); j++) {

            // go right until next #, 
            if (grid[i][j] != '#') continue;
            int radvance = j+1;
            while (radvance < grid[0].size() && i+radvance-j < grid.size()) {
                if (grid[i][radvance] == '#' && grid[i+radvance-j][j] == '#' && grid[i+radvance-j][radvance] == '#') {
                    cnt1++; cnt2++;
                }
                radvance++;
            }
            // now find every slanted below. let # be detected at dx and dy, dy always positive. we need one at (dx+dy, dy-dx) and one at (dy, -dx)
            for (int ii = i+1; ii < grid.size(); ii++){
                for (int jj = 0; jj < j; jj++) {
                    if (jj == j) continue;
                    if (grid[ii][jj] != '#') continue;
                    int dy = ii-i; int dx = jj-j;
                    auto inbounds = [grid](int i, int j) {return i >= 0 && j >= 0 && i < grid.size() && j < grid[0].size(); };
                    if (inbounds(ii-dx,jj+dy) && grid[ii-dx][jj+dy] == '#' && inbounds(i-dx, j+dy) && grid[i-dx][j+dy] == '#') {
                        cnt2++; 
                    }
                }
            }
            
        }

    }
    cout << cnt1 << endl;
    cout << cnt2 << endl;

}


