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
#include <numeric>

using namespace std;

int main() {
  ifstream file("input.txt");
  string buffer;
  vector<vector<char>> board;
  while (getline(file, buffer)) {
    vector<char> v(buffer.begin(), buffer.end());
    board.push_back(v);
  }
  const vector<vector<char>> orig = board;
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


  
  // loop rule 
  // I hate this shit; I gave up; I might hand rewrite later
  {
    int N = n * m, cells = 0;
    for (int y = 0; y < n; ++y) {
      for (int x = 0; x < m; ++x) cells += orig[y][x] != '#';
    }

    auto nbr = [&](int c, int k) -> int {
      int ny = c / m + dirs[k].first, nx = c % m + dirs[k].second;
      if (ny < 0 || ny >= n || nx < 0 || nx >= m || orig[ny][nx] == '#') return -1;
      return ny * m + nx;
    };
    auto edge_of = [&](int c, int k) -> int {
      int o = nbr(c, k);
      if (o < 0) return -1;
      if (k == 0) return 2 * c + 1;
      if (k == 1) return 2 * o + 1;
      if (k == 2) return 2 * c;
      return 2 * o;
    };

    vector<signed char> es(2 * N, -1), used(N, 0), unk(N, 0);
    vector<int> other(N), len(N, 1);
    iota(other.begin(), other.end(), 0);
    for (int c = 0; c < N; ++c) {
      if (orig[c / m][c % m] == '#') continue;
      for (int k : {0, 2}) {
        int o = nbr(c, k);
        if (o < 0) continue;
        es[edge_of(c, k)] = 0;
        ++unk[c];
        ++unk[o];
      }
    }

    deque<int> work;
    auto set_edge = [&](int e, int val) -> bool {
      if (es[e] == val) return true;
      if (es[e] != 0) return false;
      int a = e / 2, b = e % 2 ? a + m : a + 1;
      es[e] = val;
      --unk[a]; --unk[b];
      work.push_back(a); work.push_back(b);
      if (val < 0) return true;

      if (used[a] == 2 || used[b] == 2) return false;
      ++used[a]; ++used[b];
      int ea = other[a], eb = other[b];
      if (ea == b) return len[a] == cells;

      int L = len[ea] + len[eb];
      other[ea] = eb; other[eb] = ea;
      len[ea] = len[eb] = L;
      if (L < cells) {
        for (int k = 0; k < 4; ++k) {
          int ne = edge_of(ea, k);
          if (ne >= 0 && nbr(ea, k) == eb && es[ne] == 0) {
            es[ne] = -1;
            --unk[ea]; --unk[eb];
            work.push_back(ea); work.push_back(eb);
          }
        }
      }
      return true;
    };

    auto propagate = [&]() -> bool {
      while (!work.empty()) {
        int c = work.front();
        work.pop_front();
        int u = used[c], k = unk[c];
        if (u > 2 || u + k < 2) return false;
        if (k == 0 || (u < 2 && u + k > 2)) continue;

        int val = u == 2 ? -1 : 1;
        for (int d = 0; d < 4; ++d) {
          int e = edge_of(c, d);
          if (e >= 0 && es[e] == 0 && !set_edge(e, val)) return false;
        }
      }
      return true;
    };

    for (int c = 0; c < N; ++c) {
      int ex = exits(orig[c / m][c % m]);
      if (!ex) continue;
      for (int d = 0; d < 4; ++d) {
        int e = edge_of(c, d);
        bool want = (ex >> d) & 1;
        if (want && e < 0) throw logic_error("tile points at nothing");
        if (e >= 0 && !set_edge(e, want ? 1 : -1)) throw logic_error("contradiction");
      }
    }
    for (int c = 0; c < N; ++c) {
      if (orig[c / m][c % m] != '#') work.push_back(c);
    }
    if (!propagate()) throw logic_error("no single loop");

    for (int c = 0; c < N; ++c) {
      if (orig[c / m][c % m] == '#') continue;
      if (unk[c] != 0) throw logic_error("rule alone is not enough");
      int mask = 0;
      for (int d = 0; d < 4; ++d) {
        int e = edge_of(c, d);
        if (e >= 0 && es[e] == 1) mask |= 1 << d;
      }
      board[c / m][c % m] = shape_of(mask);
    }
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
