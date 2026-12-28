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

using namespace std;

int main() {
  ifstream file("input.txt");
  string buffer;
  string seed;
  size_t start;
  size_t password_length;

  file >> buffer >> seed;
  file >> buffer >> buffer >> buffer;
  start = stoi(buffer) +  100000000000000; 
  file >> buffer >> buffer >> buffer;
  password_length = stoi(buffer);

  size_t n = seed.size();
  vector<size_t> S{n};
  while (S.back() < start + password_length) S.push_back(S.back() + S.size());

  auto A = [&](auto&& self, size_t idx) -> char {
    if (idx < n+1) {return seed[idx-1];}

    auto it = prev(lower_bound(S.begin(), S.end(), idx));
    size_t n = it - S.begin();
    size_t gels = *it;
    size_t r = idx - gels;

    size_t nidx = 2*n + 2 - r;
    assert (nidx < idx);
    return self(self, nidx);
  };


  vector<char> out;
  for (size_t i = 0; i < password_length; ++i) {
    out.push_back(A(A, start + i));
  } 
  cout << string(out.begin(), out.end()) << endl;

  


} 
