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

using namespace std;

int main() {
  ifstream file("input.txt");
  string buffer;
  vector<vector<char>> board;
  while (getline(file, buffer)) {
    vector<char> v(buffer.begin(), buffer.end());
    board.push_back(v);
  }

  int n = board.size();
  int m = board[0].size();

  


} 
