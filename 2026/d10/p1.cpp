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

int hungarian(const vector<vector<int>>& cost) {
  int k = static_cast<int>(cost.size());
  constexpr int INF = 1e9;
  vector<int> u(k + 1), v(k + 1), p(k + 1), way(k + 1);

  for (int i = 1; i <= k; ++i) {
    p[0] = i;
    int j0 = 0;
    vector<int> minv(k + 1, INF);
    vector<char> used(k + 1, 0);
    do {
      used[j0] = 1;
      int i0 = p[j0], delta = INF, j1 = 0;
      for (int j = 1; j <= k; ++j) {
        if (!used[j]) {
          int cur = cost[i0 - 1][j - 1] - u[i0] - v[j];
          if (cur < minv[j]) {
            minv[j] = cur;
            way[j] = j0;
          }
          if (minv[j] < delta) {
            delta = minv[j];
            j1 = j;
          }
        }
      }
      for (int j = 0; j <= k; ++j) {
        if (used[j]) {
          u[p[j]] += delta;
          v[j] -= delta;
        } else {
          minv[j] -= delta;
        }
      }
      j0 = j1;
    } while (p[j0] != 0);

    do {
      int j1 = way[j0];
      p[j0] = p[j1];
      j0 = j1;
    } while (j0);
  }
  return -v[0];
}

int solve_board(const vector<vector<char>>& board) {
  int n = static_cast<int>(board.size());
  int m = static_cast<int>(board[0].size());
  int o = n * m;

  vector<int> robots;
  vector<int> shelters;
  vector<int> shelter_id(o, -1);

  for (int y = 0; y < n; ++y) {
    for (int x = 0; x < m; ++x) {
      int idx = y * m + x;
      if (board[y][x] == '@') {
        robots.push_back(idx);
      } else if (board[y][x] == 'S') {
        shelter_id[idx] = static_cast<int>(shelters.size());
        shelters.push_back(idx);
      }
    }
  }

  int k = static_cast<int>(robots.size());
  assert(k == static_cast<int>(shelters.size()));

  constexpr int INF = 1e9;
  static constexpr int dirs[5] = {1, 0, -1, 0, 1};
  vector<vector<int>> cost(k, vector<int>(k, INF));
  vector<int> dist(o);
  deque<int> dq;

  for (int r = 0; r < k; ++r) {
    fill(dist.begin(), dist.end(), -1);
    dq.clear();

    dist[robots[r]] = 0;
    dq.push_back(robots[r]);

    while (!dq.empty()) {
      int u = dq.front();
      dq.pop_front();
      int y = u / m, x = u % m;

      if (shelter_id[u] != -1) {
        cost[r][shelter_id[u]] = dist[u];
      }

      for (int j = 0; j < 4; ++j) {
        int ny = y + dirs[j], nx = x + dirs[j + 1];
        if (ny < 0 || ny >= n || nx < 0 || nx >= m) continue;
        if (board[ny][nx] == '#') continue;
        int v = ny * m + nx;
        if (dist[v] != -1) continue;
        dist[v] = dist[u] + 1;
        dq.push_back(v);
      }
    }
  }

  int num_moves = hungarian(cost);
  cout << "board " << n << "x" << m << " (k=" << k << "): " << num_moves << '\n';
  return num_moves;
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  ifstream file("input.txt");
  string buffer;
  vector<vector<char>> board;
  uint64_t total = 1;

  auto run_board = [&]() {
    if (!board.empty()) {
      total *= static_cast<uint64_t>(solve_board(board));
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

  cout << "total: " << total << '\n';
}
