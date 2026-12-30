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
#include <algorithm>
#include <bit>
#include <tuple>
#include <climits>

using namespace std;

int main() {
  ifstream file("input.txt");
  string buffer;
  vector<vector<char>> board;
  while (getline(file, buffer)) {
    vector<char> v(buffer.begin(), buffer.end());
    board.push_back(v);
  }
//
// | takes 2 microseconds to print.
// - takes 3 microseconds to print.
// F takes 5 microseconds to print.
// 7 takes 7 microseconds to print.
// L takes 11 microseconds to print.
// J takes 13 microseconds to print.

  int n = board.size();
  int m = board[0].size();

  // bit k of a direction mask: 0 down, 1 up, 2 right, 3 left. k ^ 1 is the opposite
  const vector<pair<int,int>> dirs = {{1,0}, {-1,0}, {0,1}, {0,-1}};

  auto cost = [&](int y, int x) -> size_t {
    static const string shapes = "|-F7LJ";
    static const int base[] = {2, 3, 5, 7, 11, 13};
    size_t i = shapes.find(board[y][x]);
    return i == string::npos ? 0 : base[i] * (size_t)(1 + y + 1000*x);
  };

  // board cell, '#' outside the board
  auto at = [&](int y, int x) -> char {
    return (y < 0 || y >= n || x < 0 || x >= m) ? '#' : board[y][x];
  };

  // directions a tile points in, as a mask. 0 for '.' and '#'
  auto exits = [](char t) -> int {
    switch (t) {
      case '|': return 3;
      case '-': return 12;
      case 'F': return 5;
      case '7': return 9;
      case 'L': return 6;
      case 'J': return 10;
    }
    return 0;
  };

  auto shape_of = [&](int mask) -> char {
    for (char t : string("|-F7LJ")) if (exits(t) == mask) return t;
    throw logic_error("no shape for mask");
  };

  // does the neighbor of (y,x) in direction k point back at (y,x)?
  auto good = [&](int y, int x, int k) -> bool {
    return (exits(at(y + dirs[k].first, x + dirs[k].second)) >> (k ^ 1)) & 1;
  };

  // can the neighbor never point back? a '.' might still
  auto bad = [&](int y, int x, int k) -> bool {
    char t = at(y + dirs[k].first, x + dirs[k].second);
    return t != '.' && !((exits(t) >> (k ^ 1)) & 1);
  };

  auto fill_from = [&](int sy, int sx) {
    deque<pair<int,int>> q;
    q.push_back({sy, sx});

    while (!q.empty()) {
      auto [cy, cx] = q.front();
      q.pop_front();

      if (board[cy][cx] != '.') continue;

      int good_mask = 0, open_mask = 0;
      for (int k = 0; k < 4; ++k) {
        if (good(cy, cx, k)) good_mask |= 1 << k;
        if (!bad(cy, cx, k)) open_mask |= 1 << k;
      }
      if (popcount((unsigned)open_mask) < 2) throw logic_error("no shape fits");

      int mask = popcount((unsigned)good_mask) == 2 ? good_mask : open_mask;
      if (popcount((unsigned)mask) != 2) continue;
      board[cy][cx] = shape_of(mask);

      for (auto [dy, dx] : dirs) {
        if (at(cy + dy, cx + dx) == '.') q.push_back({cy + dy, cx + dx});
      }
    }
  };

  cout << "baord setup" << endl;
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < m; ++j) {
      fill_from(i, j);
    }
  }

  cout << "baord mapped phase 1" << endl;



  for (auto& vec: board ) {
    for (char c: vec) {
      cout << c;
    }
    cout << endl;
  }

  // part 2 


  auto ph = [](const pair<int,int>& p) -> size_t {
    return ((size_t)p.first<<32) + p.second;
  };
  unordered_set<pair<int,int>, decltype(ph)> s;
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < m; ++j) {
      // if ((board[i][j] != '.' && board[i][j] != '#') && degree(i, j) > 0) {
      if (board[i][j] == '.') {
        s.insert({i,j});
      }
    }
  }


  // this is entry point we run while set contains shit because tha tmenas there are unadress clusters
  for (auto it = s.begin(); it != s.end(); ++it)  {
    // build bipartite graph
    // unordered_map<pair<int,int>, int, decltype(ph)> cluster; // pair -> k
    unordered_map<pair<int,int>, vector<pair<int,int>>, decltype(ph)> G;
    unordered_map<pair<int,int>, int, decltype(ph)> need;
    auto [y,x] = *it;
    if (board[y][x] != '.') continue;

    deque<pair<int,int>> q;
    q.push_back({y,x});
    G[{y,x}];
    while (!q.empty()) {
      auto c = q.front();
      auto [cy,cx] = c;
      q.pop_front();

      int stubs = 0;
      for (int i = 0; i < 4; ++i) {
        int ny = cy + dirs[i].first;
        int nx = cx + dirs[i].second;
        pair<int,int> nex = {ny,nx};

        if (at(ny, nx) == '.') {
          G[c].push_back(nex);
          if (!G.count(nex)) {
            G[nex];
            q.push_back(nex);
          }
        } else if (good(cy, cx, i)) {
          ++stubs;
        }
      }
      need[c] = 2 - stubs;
      assert(need[c] >= 1 && need[c] <= 2);
    }

    auto bw = [&](const pair<int,int>& p) -> bool {
      return (p.first + p.second)%2;
    };

    // refacto to make easier to use iny <-> pair
    vector<pair<int,int>> cells;
    unordered_map<pair<int,int>, int, decltype(ph)> id;
    for (auto& [cell, nbrs] : G) {
      id[cell] = cells.size();
      cells.push_back(cell);
    }
    int N = cells.size(), S = N, T = N + 1;

    // biparitte classificatino
    vector<int> to, cap;
    vector<vector<int>> adj(N + 2);
    auto add_edge = [&](int u, int v, int c) -> int {
      int e = to.size();
      adj[u].push_back(e);     to.push_back(v); cap.push_back(c);
      adj[v].push_back(e + 1); to.push_back(u); cap.push_back(0);
      return e;
    };

    vector<tuple<int,int,int>> links;
    int need_black = 0, need_white = 0;
    for (int i = 0; i < N; ++i) {
      auto c = cells[i];
      if (bw(c)) {
        add_edge(i, T, need[c]);
        need_white += need[c];
      } else {
        add_edge(S, i, need[c]);
        need_black += need[c];
        for (auto& nb : G[c]) {
          int j = id[nb];
          links.push_back({i, j, add_edge(i, j, 1)});
        }
      }
    }

    // edmonds karp
    int flow = 0;
    while (true) {
      vector<int> pe(N + 2, -1);
      deque<int> bq;
      bq.push_back(S);
      pe[S] = -2;
      while (!bq.empty() && pe[T] == -1) {
        int u = bq.front();
        bq.pop_front();
        for (int e : adj[u]) {
          if (cap[e] > 0 && pe[to[e]] == -1) {
            pe[to[e]] = e;
            bq.push_back(to[e]);
          }
        }
      }
      if (pe[T] == -1) break;

      int f = INT_MAX;
      for (int v = T; v != S; v = to[pe[v] ^ 1]) f = min(f, cap[pe[v]]);
      for (int v = T; v != S; v = to[pe[v] ^ 1]) {
        cap[pe[v]] -= f;
        cap[pe[v] ^ 1] += f;
      }
      flow += f;
    }

    if (flow != need_black || flow != need_white) throw logic_error("no valid fill");

    // writing shit back
    vector<int> mask(N, 0);
    for (int i = 0; i < N; ++i) {
      auto [cy,cx] = cells[i];
      for (int d = 0; d < 4; ++d) {
        if (good(cy, cx, d)) mask[i] |= 1 << d;
      }
    }
    for (auto [i, j, e] : links) {
      if (cap[e] != 0) continue;
      pair<int,int> diff = {cells[j].first - cells[i].first, cells[j].second - cells[i].second};
      int d = find(dirs.begin(), dirs.end(), diff) - dirs.begin();
      mask[i] |= 1 << d;
      mask[j] |= 1 << (d ^ 1);
    }
    for (int i = 0; i < N; ++i) {
      assert(popcount((unsigned)mask[i]) == 2);
      board[cells[i].first][cells[i].second] = shape_of(mask[i]);
    }

    //
    // for (auto& k: s) {
    //   cout << k.first << " " << k.second << endl;
    // }
    // cout << endl;
    //
    // for (auto& [k,v]: G) {
    //   cout << k.first << " " << k.second << endl;
    // }




  }





  for (auto& vec: board ) {
    for (char c: vec) {
      cout << c;
    }
    cout << endl;
  }


size_t total_cost = 0;
for (int i = 0; i < n; ++i) {
  for (int j = 0; j < m; ++j) {
      total_cost += cost(i,j);

    }
  }

  cout << endl << total_cost << endl << endl;




  


} 
