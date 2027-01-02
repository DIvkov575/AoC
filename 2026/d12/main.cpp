#include <array>
#include <chrono>
#include <cstdint>
#include <deque>
#include <fstream>
#include <iostream>
#include <queue>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

// Door order: 0 = top, 1 = bottom, 2 = left, 3 = right
static constexpr int DY[4] = {-1, 1, 0, 0};
static constexpr int DX[4] = {0, 0, -1, 1};
static constexpr int OPP[4] = {1, 0, 3, 2};
static constexpr int64_t INF = 1e17;

using Grid = vector<vector<char>>;
using Mat = array<array<int64_t, 4>, 4>;

int main(int argc, char* argv[]) {
  const string path = (argc > 1) ? argv[1] : "input.txt";
  const int expansions = (argc > 2) ? stoi(argv[2]) : 8;

  ifstream file(path);
  if (!file) {
    cerr << "Could not open " << path << '\n';
    return 1;
  }

  unordered_map<string, Grid> rrooms;
  unordered_map<string, Grid> mrooms;

  string buffer;
  while (getline(file, buffer)) {
    if (buffer.empty()) continue;
    stringstream s(buffer);
    string tok;
    s >> tok >> tok;
    string room_name = tok.substr(1, tok.size() - 3);

    getline(file, buffer);

    Grid rroom;
    while (getline(file, buffer) && !buffer.empty()) {
      rroom.emplace_back(buffer.begin(), buffer.end());
    }
    Grid mroom;
    while (getline(file, buffer) && !buffer.empty()) {
      mroom.emplace_back(buffer.begin(), buffer.end());
    }

    rrooms.emplace(room_name, std::move(rroom));
    mrooms.emplace(room_name, std::move(mroom));
  }

  const int room_size = static_cast<int>(mrooms.begin()->second.size());
  const int mid = room_size / 2;
  const pair<int, int> door_pos[4] = {
      {0, mid}, {room_size - 1, mid}, {mid, 0}, {mid, room_size - 1}};

  // Base layer: mundane mode shortest paths between doors
  unordered_map<string, Mat> dp;
  for (const auto& [room_name, board] : mrooms) {
    Mat mat;
    for (auto& row : mat) row.fill(INF);

    for (int sd = 0; sd < 4; ++sd) {
      vector<vector<int64_t>> dist(room_size, vector<int64_t>(room_size, INF));
      deque<pair<int, int>> dq;
      auto [sy, sx] = door_pos[sd];
      dist[sy][sx] = 0;
      dq.emplace_back(sy, sx);

      while (!dq.empty()) {
        auto [cy, cx] = dq.front();
        dq.pop_front();
        for (int i = 0; i < 4; ++i) {
          int ny = cy + DY[i];
          int nx = cx + DX[i];
          if (ny < 0 || ny >= room_size || nx < 0 || nx >= room_size) continue;
          if (board[ny][nx] == '#' || dist[ny][nx] != INF) continue;
          dist[ny][nx] = dist[cy][cx] + 1;
          dq.emplace_back(ny, nx);
        }
      }

      for (int ed = 0; ed < 4; ++ed) {
        auto [ey, ex] = door_pos[ed];
        mat[sd][ed] = dist[ey][ex];
      }
    }
    dp[room_name] = mat;
  }

  struct State {
    int64_t d;
    int y;
    int x;
    int entry;
    bool operator>(const State& b) const { return d > b.d; }
  };

  unordered_map<string, Mat> dpt;
  for (int step = 0; step <= expansions; ++step) {
    auto t0 = chrono::steady_clock::now();
    dpt.clear();

    for (const auto& [room_name, board] : rrooms) {
      const int n = static_cast<int>(board.size());
      Mat mat;
      for (auto& row : mat) row.fill(INF);

      for (int sd = 0; sd < 4; ++sd) {
        vector<int64_t> dist(n * n * 4, INF);
        priority_queue<State, vector<State>, greater<State>> pq;

        auto idx = [n](int y, int x, int e) { return (y * n + x) * 4 + e; };

        for (int k = 0; k < n; ++k) {
          int sy = (sd == 0) ? 0 : (sd == 1) ? n - 1 : k;
          int sx = (sd == 2) ? 0 : (sd == 3) ? n - 1 : k;
          dist[idx(sy, sx, sd)] = 0;
          pq.push(State{0, sy, sx, sd});
        }

        while (!pq.empty()) {
          auto [cd, cy, cx, entry] = pq.top();
          pq.pop();
          if (cd != dist[idx(cy, cx, entry)]) continue;

          const string sub(1, board[cy][cx]);
          const auto& costs = dp.at(sub)[entry];
          for (int out = 0; out < 4; ++out) {
            int64_t c = costs[out];
            if (c >= INF) continue;
            int64_t nd = cd + c;
            int ny = cy + DY[out];
            int nx = cx + DX[out];
            if (ny < 0 || ny >= n || nx < 0 || nx >= n) {
              mat[sd][out] = min(mat[sd][out], nd);
            } else {
              int nentry = OPP[out];
              int64_t nd1 = nd + 1;
              int id = idx(ny, nx, nentry);
              if (nd1 < dist[id]) {
                dist[id] = nd1;
                pq.push(State{nd1, ny, nx, nentry});
              }
            }
          }
        }
      }

      dpt[room_name] = mat;
    }

    swap(dp, dpt);
    auto t1 = chrono::steady_clock::now();
    auto dur = chrono::duration_cast<chrono::microseconds>(t1 - t0).count();
    cout << "duration: " << dur << "us\n";
  }

  cout << dp.at("T")[2][3] << '\n';
  return 0;
}
