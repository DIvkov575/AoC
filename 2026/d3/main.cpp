#include "../lib.hpp"
#include <sstream>
#include <print>

using namespace std;

void p1() {

  std::ifstream input("input.txt");
  // std::istringstream input("#.#.#\n.....\n#.#.#\n.....\n#.#.#");
  string line;


  vector<vector<bool>> map;
  while (getline(input, line)) {
    vector<bool> buf{};
    for (char c: line) {
      if (c == '#') { buf.push_back(true);
      } else { buf.push_back(false); }
    }
    map.push_back(std::move(buf));
  }


  // for (const auto& row: map) {
  //   for (bool v: row) {
  //     cout << (v? '#': '.');
  //   }
  //   cout << endl;
  // }

  int n = map.size();
  int m = map[0].size();

  size_t count = 0;
  int len = 0;

  cout << n << ' ' << m << ' ' << min(n,m) - 1 << endl;
  println("");

  for (int len = 1; len <= min(n,m)-1; ++len) {
    // println("a{}", len);
    for (int r = 0; r < n - len; ++r) {
    for (int c = 0; c < m - len; ++c) {
      // if (map[r+len][c]) {++count;}
      println("{} {} {} {} {}", len, r, c, 0, 0);
      if (map[r][c] && map[r + len][c] && map[r][c+len] && map[r+len][c + len]) { 
        ++count;
        // println("{} {} {}", r, c, len);
      }
    }
    }
  }

  cout << count << endl;

}
void p2() {

  std::ifstream input("input.txt");
  // std::istringstream input("#.#.#\n.....\n#.#.#\n.....\n#.#.#");
  string line;


  vector<vector<bool>> map;
  while (getline(input, line)) {
    vector<bool> buf{};
    for (char c: line) {
      if (c == '#') { buf.push_back(true);
      } else { buf.push_back(false); }
    }
    map.push_back(std::move(buf));
  }


  // for (const auto& row: map) {
  //   for (bool v: row) {
  //     cout << (v? '#': '.');
  //   }
  //   cout << endl;
  // }

  int n = map.size();
  int m = map[0].size();

  size_t count = 0;
  int len = 0;

  cout << n << ' ' << m << ' ' << min(n,m) - 1 << endl;
  println("");

  auto valid = [&](int r, int c){
    return (0 <= r && r < n && 0 <= c && c <= m && map[r][c]);
  };

  for (int dx = 0; dx < max(m, n); ++dx) {
  for (int dy = 1; dy < max(m, n); ++dy) {

    if (dx == 0 && dy == 0) { continue; }
    for (int r = 0; r < n; ++r) {
    for (int c = 0; c < m; ++c) {
      // println("{} {} {} {} {}", len, r, c, 0, 0);
      if (valid(r,c) && valid(r+dx, c + dy) && valid(r + dx + dy, c + dy - dx) && valid(r + dy, c - dx)) {
        ++count;
      }
      
      // if (map[r][c] && map[r + dx][c + dy] && map[r][c+len] && map[r+len][c + len]) { 
      //   ++count;
      // }
    }
    }
  }
  }

  cout << count << endl;

}

int main() {




  p2();

}

