#include <algorithm>
#include <cassert>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <queue>
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

struct VecHash {
  size_t operator()(const vector<int>& v) const noexcept {
    size_t h = 0;
    for (int x : v) {
      h = h * 1000003 + x;
    }
    return h;
  }
};

struct State {
  int d;
  vector<int> pos;

  bool operator>(const State& other) const {
    return d > other.d;
  }
};

unordered_map<vector<int>, int, VecHash> dist(1 << 24);
static constexpr int ds[5] = {1, 0, -1, 0, 1};

int run_board(const vector<vector<char>>& board) {
  // setup
  dist.clear();
  int n = board.size();
  int m = board[0].size();
  auto itop = [&](int i) -> pair<int, int> { return {i / m, i % m}; };
  auto ptoi = [&](int y, int x) -> int { return y * m + x; };

  vector<int> robots, shelters;
  for (int i = 0; i < n * m; ++i) {
    auto [y, x] = itop(i);
    if (board[y][x] == '@') robots.push_back(i);
    else if (board[y][x] == 'S') shelters.push_back(i);
  }
  sort(robots.begin(), robots.end());
  sort(shelters.begin(), shelters.end());


  // regular code


















  priority_queue<State, vector<State>, greater<State>> pq;

  dist[robots] = 0;
  pq.push({0, robots});

  while (!pq.empty()) {
    State cur = pq.top();
    pq.pop();

    if (cur.d > dist[cur.pos]) continue;
    if (cur.pos == shelters) return cur.d;

    for (int dir = 0; dir < 4; ++dir) {
      vector<int> nxt = cur.pos;
      for (int& p : nxt) {
        auto [y, x] = itop(p);
        int ny = y + ds[dir];
        int nx = x + ds[dir + 1];
        if (ny >= 0 && ny < n && nx >= 0 && nx < m && board[ny][nx] != '#') {
          p = ptoi(ny, nx);
        }
      }
      sort(nxt.begin(), nxt.end());

      int nd = cur.d + 1;
      auto [it, inserted] = dist.try_emplace(nxt, nd);
      if (inserted || nd < it->second) {
        it->second = nd;
        pq.push({nd, std::move(nxt)});
      }
    }
  }

  return -1;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  ifstream file("input.txt");
  string buffer;
  vector<vector<char>> board;
  uint64_t total = 1;

  auto process_board = [&]() {
    if (!board.empty()) {
      int ans = run_board(board);
      cout << ans << '\n';
      total *= static_cast<uint64_t>(ans);
      board.clear();
    }
  };

  while (getline(file, buffer)) {
    if (!buffer.empty() && buffer.back() == '\r') buffer.pop_back();
    if (buffer.empty()) {
      process_board();
      continue;
    }
    board.emplace_back(buffer.begin(), buffer.end());
  }
  process_board();

  cout << "total: " << total << '\n';
}
