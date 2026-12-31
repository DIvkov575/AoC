#include <chrono>
#include <iostream>
#include <fstream>
#include <print>
#include <optional>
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
#include <concepts>
#include <cstdint>

using namespace std;

// template<std::integral... Args>
// uint64_t phmix(Args... args) {
//   uint64_t h = sizeof...(Args);
//   ((h ^= static_cast<uint64_t>(args) + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2)), ...);
//   h ^= h >> 30;
//   h *= 0xbf58476d1ce4e5b9ULL;
//   h ^= h >> 27;
//   h *= 0x94d049bb133111ebULL;
//   return h ^ (h >> 31);
// }
// template<std::integral... Args>
// uint64_t vech(Args... args) {
//   uint64_t h = sizeof...(Args);
//   ((h ^= static_cast<uint64_t>(args) + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2)), ...);
//   return h;
// }
struct VecHash2 {
  uint64_t operator()(const vector<int>& v) const noexcept {
    uint64_t h = 0;
    for (int x : v) {
      h ^= static_cast<uint64_t>(x) * 0x9e3779b97f4a7c15ULL;
    }
    return h;
  }
};

// bool vector<int>::operator==() {
//   assert (v1.size() == v2.size())
//
// }

int solve_board(const vector<vector<char>>& board) {
  cout << "solve board" << endl;
  int n = board.size();
  int m = board[0].size();
  int o = m * n;



  auto ph = [](pair<int,int> p) -> uint64_t {
    return (static_cast<uint64_t>(p.first) << 32) + p.second;
  };
  auto vech = [](const vector<int>& v) -> uint64_t {
    uint64_t h = v.size();
    for (int x : v) {
      h ^= static_cast<uint64_t>(x) + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2);
    }
    return h;
  };
  vector<pair<int,int>> itop;
  itop.reserve(o);
  unordered_map<pair<int,int>, int, decltype(ph)> ptoi;

  for (int i = 0, j = 0; i < n; ++j == m ? (++i, j = 0) : 0) { // mwuah hahahaha 🖕
    ptoi[{i, j}] =
    static_cast<int>(itop.size());
    itop.emplace_back(i, j);
  }
  assert (o == itop.size());

  vector<int> robots;
  vector<int> shelters;

  for (int i = 0; i < o; ++i) {
    auto [y,x] =itop[i];
    if (board[y][x] == '@') {
      robots.push_back(i);
    } else if (board[y][x] == 'S') {
      shelters.push_back(i);
    }
  }


  cout << "positions found" << endl;

  int k = robots.size();
  assert (k == shelters.size());

  sort(robots.begin(), robots.end());
  sort(shelters.begin(), shelters.end());


  auto isinbound = [&](const pair<int,int>& pos)->bool {
    if (pos.first < 0 || pos.first >= n || pos.second < 0 || pos.second >= m) {
      return false;
    }
    return true;
  };
  static constexpr int dirs[5] = {1,0,-1,0,1};
  bool solved = false;
  vector<int> nexclone;

  unordered_map<vector<int>, vector<int>, VecHash2> visited;
  visited.reserve(1 << 28); // 8.4M buckets  to avoid rehashing 
  deque<vector<int>> dq;
  dq.push_back(robots);



  uint64_t c1 = 0;
  auto t1 = chrono::steady_clock::now();

  cout << "should be q'n now " << dq.size() << endl;
  while (!dq.empty()) {
    auto cur = dq.front(); // this is a vector of node indices
    dq.pop_front();

    if (++c1 % 1'0'000 == 0) {
      auto t2 = chrono::steady_clock::now();
      cout << c1 << " states: "
           << chrono::duration_cast<chrono::milliseconds>(t2 - t1).count()
           << endl;
      t1 = t2;
    }

    // assert (cur.size() == k);
    // assert (shelters.size() == k);

    if (cur == shelters) {
      solved = true;
      break; // run TODO: end sequenece
    }

    // asserting sorted invariant
    nexclone = cur; 
    sort(nexclone.begin(), nexclone.end());
    assert(nexclone == cur);


    vector<int> nex; // state - vector of node idnices
    auto dfsiterate = [&](auto&& self, int t) -> void{
      if (t == k) {
        // real logi<

        // for (int i = 0; i < k; ++i) {
        //   assert(cur[i] < o);
        //   assert(o == itop.size());
        //   print("({} {})", itop[cur[i]].first, itop[cur[i]].second);
        // }
        nexclone = nex;
        sort(nexclone.begin(), nexclone.end());

        auto [it, inserted] = visited.try_emplace(nexclone, cur);
        if (inserted) {
          dq.push_back(nexclone);
        }
        

        return;
     }

      assert (t < k);

      pair<int,int> cp = itop[cur[t]];
      for (int j = 0, y = dirs[0], x = dirs[1]; j < 4; ++j < 4? (y = dirs[j], x = dirs[j+1]): 0) {
        pair<int,int> np(cp.first + y, cp.second + x);
        if (!isinbound(np)) continue;
        if (board[np.first][np.second] == '#') continue;
        if (nex.size() > 0 && find(nex.begin(), nex.end(), ptoi[np]) != nex.end()) continue;

        nex.push_back(ptoi[np]);
        self(self, t+1);
        nex.pop_back();
      }


    };

    // n,m dimensions; o = num board peices; k = state width;
    // cout << k  << endl;

    dfsiterate(dfsiterate, 0);
  }

  int num_moves = 0;
  vector<int> cur = shelters;
  while (cur != robots) {
    assert(solved == true);
    assert(visited.find(cur) != visited.end());
    cur = visited[cur];
    num_moves++;
  }
  cout << "num moves: " << num_moves << endl;
  return num_moves;
}








int main() {    
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  ifstream file("input.txt");
  string buffer;
  vector<vector<char>> board;

  auto run_board = [&]() {
    if (!board.empty()) {
      solve_board(board);
      board.clear();
    }
  };

  while (getline(file, buffer)) {
    if (!buffer.empty() && buffer.back() == '\r') {
      buffer.pop_back();
    }
    if (buffer.empty()) {
      run_board();
      continue;
    }
    board.emplace_back(buffer.begin(), buffer.end());
  }
  run_board();
}
