#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cassert>
#include <sstream>
#include <unordered_map>
#include <map>
#include <set>
#include <unordered_set>
#include <deque>
#include <format>


using namespace std;

int main() {
  set<pair<int,int>> edges;

  // string parsing
  ifstream input("input.txt");
  string buf;
  while (getline(input, buf)) {
    int dpos = buf.find('-');
    string a = buf.substr(0, dpos);
    string b = buf.substr(dpos+1);
    replace(b.begin(), b.end(), ',', ' ');
    stringstream ss(b);
    while (ss >> b) {
      edges.insert({stoi(a), stoi(b)});
    }
  }

  // graph setup
  unordered_map<int,vector<int>> G;
  for (const auto& [a,b]: edges) {

    G[a].push_back(b);
    G[b].push_back(a);
  }
  int n = G.size();

  // seeding
  cout << "seeds ";
  vector<int> seeds;
  for (auto& [k,v]: G) {
    if (v.size() == 2) {
      seeds.push_back(k);
      cout << k << " ";
    }
  }
  cout << endl;
  assert(seeds.size() == 4);


  unordered_map<int,vector<int>> distances;

  for (int i = 0; i < 4; ++i) {
    deque<int> q;
    q.push_back(seeds[i]);
    if (distances.find(seeds[i]) == distances.end()) distances[seeds[i]] = vector<int>(4, -1);
    distances[seeds[i]][i] = 0;

    while (!q.empty()) {
      int cur = q.front();
      q.pop_front();
      if (distances.find(cur) == distances.end()) { distances[cur] = vector<int>(4, -1); }
      int cur_distance = distances[cur][i];

      for (const auto& neighbor: G[cur]) {
        if (distances.find(neighbor) == distances.end()) { distances[neighbor] = vector<int>(4, -1); }
        if (distances[neighbor][i] != -1) continue;
        distances[neighbor][i] = cur_distance + 1;
        q.push_back(neighbor);
      }
    }
  }

  cout << distances[145][0]  << " " << n << endl;
  cout << distances[145][1]  << " " << n << endl;
  cout << distances[145][2]  << " " << n << endl;
  cout << distances[145][3]  << " " << n << endl;


  // int origin = 4;
  // int axis0 = 0;
  // int axis1 = 1;

  auto coords = [&](int node) -> pair<int,int> {
    int d1 = (distances[node][3] + distances[node][0] - 40) / 2;
    int d2 = (distances[node][3] + distances[node][1] - 40) / 2;
    return {d1, d2};
  };


// // experiments
// //   The light with ID 1 goes at coordinates 47,30.
// // The light with ID 2 goes at coordinates 29,59.
// // The light with ID 3 goes at coordinates 56,35
//   cout << endl;
//   cout << coords(1).first - coords(2).first << " " << coords(1).second  - coords(2).second << " " << 47 - 29 << " " << 30 - 59<< endl;
//   cout << coords(1).first - coords(3).first << " " << coords(1).second  - coords(3).second << " " << 47 - 56<< " " << 30 - 35<< endl;
//   cout << coords(2).first - coords(3).first << " " << coords(2).second  - coords(3).second << " " << 29- 56<< " " << 59- 35<< endl;
//   // cout << "coords" << endl;
//   // cout << coords(145).first << " " << coords(145).second << endl;
//   // cout << coords(1168).first << " " << coords(1168).second << endl;
//   // cout << coords(844).first << " " << coords(844).second << endl;
//   // cout << coords(636).first << " " << coords(636).second << endl;


  int coordx = 47 - (coords(1).first - coords(2026).first);
  int coordy = 30 + (coords(1).second- coords(2026).second);
  cout << endl << coordx << " " << coordy << endl;













  // auto get_direction = [&](int old, int next) -> pair<int,int> {
  //   int d1 = distances[old][0] + distances[old][1] - (distances[next][0] + distances[next][1]);
  //   int d2 = distances[old][0] + distances[old][2] - (distances[next][0] + distances[next][2]);
  //   if (d1 > 0) {
  //     return {1, 0};
  //   } else if (d1 < 0){
  //     return {-1, 0};
  //   } else if (d2 > 0) {
  //     return {0, 1};
  //   } else if (d2 < 0) {
  //     return {0, -1};
  //   } else {
  //     throw runtime_error("unreachable");
  //   }
  // };

  // deque<tuple<int, int,int>> q; // nodeid, dxs, dys
  // q.push_back({1,0,0});
  // int dxs, dys;
  // while (!q.empty()) {
  //   auto [node, dx, dy] = q.front();
  //   q.pop_front();
  //
  //   if 
  //
  //
  //
  // }

}
