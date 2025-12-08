#include<string>
#include<iostream>
#include<unordered_set>
#include<numeric>
#include<fstream>
#include<cassert>
#include<vector>
#include<cmath>
#include<regex>
#include<print>
#include<cstdint>
#include<algorithm>


using namespace std;

typedef vector<pair<int64_t, int64_t> > range_t;
typedef vector<int64_t> value_t;

pair<range_t, value_t> load_values() {
  range_t ranges;
  value_t values;

  ranges.reserve(90);
  ranges.reserve(1002);

  // ifstream file("d5.1.txt");
  ifstream file("d5a.txt");
  if (!file.is_open()) { cerr << "file failed to open" << endl; throw "rip ...";}

  bool mode = true;
  string buffer;
  while (getline(file, buffer)) {
    if (buffer == "") { mode = false; }
    else {
      if (mode) {
        smatch matches;
        regex pattern("(\\d+)-(\\d+)");

        if (regex_match(buffer, matches, pattern)) {
          ranges.push_back({stoll(matches[1]), stoll(matches[2])});
          // cout << numeric_limits<int64_t>::max() << endl;
          // cout << stoll(matches[1]) << " " << stoll(matches[2]) << endl;
        } else {
          cerr << "no pattern match found!!" << endl;
          throw "(rip 2... pattern matching)";
        }
        
      } else {
        values.push_back(stoll(buffer));
      }

    }
  }
  return {ranges, values};
}


int main() {

  pair<range_t, value_t> rvp = load_values();
  range_t& ranges = rvp.first;
  sort(ranges.begin(), ranges.end());

  int64_t solution{};

  pair<int64_t, int64_t> range_tmp = ranges[0];
  for (int i = 1; i < ranges.size(); ++i) {
    pair<int64_t, int64_t> range = ranges[i];
    if (range.second <= range_tmp.second) {
      continue;
    } else if (range.first > range_tmp.second) {
      solution += 1 + (range_tmp.second - range_tmp.first);
      range_tmp = range;
    } else if (range.first <= range_tmp.second) {
      range_tmp = {range_tmp.first, range.second};
    }
  }
  solution += 1 + (range_tmp.second - range_tmp.first);
  cout << solution << endl;



  // // acc sizes
  // uint64_t ctr = 0;
  // for (pair<int64_t, int64_t> range: dedup) {
  //   ctr += range.second - range.first + 1;
  //   cout << ctr << endl;
  // }
  



}
