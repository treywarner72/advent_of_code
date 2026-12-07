#include <iostream>
#include <unordered_map>
#include <vector>
#include <list>
#include <string>
#include <ranges>
#include <algorithm>
#include <queue>

using namespace std;

int main() {
   unordered_map<int, vector<int>> grid;

   string line;
   while (getline(cin, line)) {
       replace(line.begin(),line.end(),'-',',');
       list<int> to;
       for (auto part : views::split(line, ',')) {
           string token (part.begin(), part.end());
           to.push_back(stoi(token));
       }
       int from = to.front(); to.pop_front();
       for (int& t : to) {
           grid[from].push_back(t);
           grid[t].push_back(from);
       }
   }
   vector<int> starts;
   for (auto& [node, adj] : grid) {
       if (adj.size() <= 2) starts.push_back(node);
   }

   // now, BFS from all 4 until the first node that is visited by all four
   queue<pair<int, int>> to_visit;
   unordered_map<int, int> visited(4); // bitmap
   for (int i = 0; i < 4; i ++) to_visit.emplace(make_pair(i,starts[i]));

   int center = 0;

   while (!to_visit.empty()) {
       int source = to_visit.front().first;
       int visiting = to_visit.front().second;
       to_visit.pop();
       if (visited[visiting] == 0b1111) {
           center = visiting;
           break;
       }
       for (int & to : grid[visiting]) {
           if ((visited[to] >> source) & 1) continue;
           visited[to] |= 1 << source;
           to_visit.emplace(make_pair(source,to));
       }
   }

   cout << "center: " << center << endl;

   // 1: (47,30), 2: (29,59), 3: (56, 35)

   // maybe work out the outer edges first 
   // work out row 1
   vector<int> row1;
   row1.push_back(starts[0]);
   int ptr = starts[0];
   while (ptr != starts[1] && ptr != starts[2] && ptr !=starts[3]) {
       for (int &i : grid[ptr]) {
           if (grid[i].size() <=3 && (row1.size() < 2 || i != row1[row1.size()-2]) && i != ptr) {
               ptr = i;
               row1.push_back(i);
               break;
           }
       }
   }

   vector<vector<int>> lights(row1.size(), vector<int>(row1.size()));
   lights[0] = row1;
   for (int i = 1; i < lights.size(); i++) {
       for (int j = 0; j < lights.size(); j++) {
           // determine the index by looking at up and left neighbor. up always exists and is discrimantory, so just look up
           int up = lights[i-1][j];
           for (int& n : grid[up]) {
               if (i>1 && n == lights[i-2][j]) continue;
               if (j>0 && n == lights[i-1][j-1]) continue;
               if (j<=lights.size()-2 && lights[i-1][j+1] == n) continue;
               lights[i][j] = n; break;
           }
       }
   }

   // now find coordinates of 1,2,3,2026
   unordered_map<int,pair<int,int>> coords;
   for (int i = 0; i < lights.size(); i++) {
       for (int j = 0; j < lights.size(); j++) {
           if (lights[i][j] == 1) coords[1] = make_pair(i,j); 
           else if (lights[i][j] == 2) coords[2] = make_pair(i,j);
           else if (lights[i][j] == 3) coords[3] = make_pair(i,j);
           else if (lights[i][j] == 2026) coords[2026] = make_pair(i,j);
       }
   }


   // first check orientation
   auto cross = [](pair<int,int> a, pair<int,int> b, pair<int,int> c){ return (b.first - a.first) * (c.second - b.second) - (b.second - a.second) * (c.first - b.first) > 0;};

   if (cross(make_pair(47,30), make_pair(29, 59), make_pair(56, 35)) != cross(coords[1], coords[2], coords[3])) {
       // then flip it...
   }

   //rotation
   while (coords[1].first - coords[2].first != 47-29 && coords[1].second - coords[2].second != 30-59) {
       for (auto & [k,c] : coords) {
           int old_first = c.first;
           c.first = lights.size()-1 - c.second;
           c.second = old_first;
       }
   }

   cout << "2016: (" << coords[2026].first + 47 - coords[1].first << ", " << coords[2026].second + 30 - coords[1].second << ")" << endl;

}
