#include "../lib.hpp"
#include <chrono>
#include <cstdlib>


void p1() {

  auto process_line = [&](const string& line) -> int {

    int n = line.size();
    int len = 1;
    for (; len <= n; ++len) {
      // check len
      bool res = [&]()->bool{
        for (int offset = 0; offset < len; ++offset) {
          // define orac
          char orac = '?';
          for (int idx = offset; idx < n; idx += len) {
            if (line[idx] != '?') orac = line[idx];
          }
          if (orac == '?') continue;




          // check orac
          for (int idx = offset; idx < n; idx += len) {
            if (line[idx] != orac && line[idx] != '?') { return false; }
          }
        }
        return true;
      }();

      if (res) { return len; }
    }
    return n;
  };


  size_t acc{};
  string line;
  string buf;
  std::ifstream in("input.txt");
  auto t1 = chrono::steady_clock().now();
  while (getline(in, buf)) {
    line += buf;
  }
  auto t2 = chrono::steady_clock().now();
  cout << duration_cast<chrono::microseconds>(t2 - t1).count() << endl;
 
  int res = process_line(line);
  cout << "resultL " << res << endl;

}

int p2() {
  ifstream file("input.txt");
  string input;
  string buffer;
  while (getline(file, buffer)) {
    input += buffer;
  }




}

int main() {
  p1();

}
