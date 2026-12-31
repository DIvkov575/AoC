#include <algorithm>
#include <chrono>
#include <fstream>
#include <limits>
#include <ranges>
#include <iostream>
#include <string>
#include <vector>
#include <cassert>
#include <set>
#include <sstream>
#include <cstdint>
#include <stdexcept>
#include <tuple>
// #include <logic_error>

using namespace std;

using Inst = tuple<char, int64_t, char, int64_t>; // op, val, cmp ('\0' if none), threshold

vector<Inst> parse_insts(const string& path) {
  ifstream file(path);
  if (!file) {
    throw runtime_error("Could not open " + path);
  }

  vector<Inst> insts;
  string buf;
  while (getline(file, buf)) {
    stringstream line(buf);
    vector<string> tokens;
    while (line >> buf) { tokens.push_back(buf); }
    if (tokens.empty()) continue;

    char op = tokens[3][0];
    int64_t val;
    if (op == '+') {
      val = stoll(tokens[4]);
    } else if (op == '-') {
      val = stoll(tokens[2]);
    } else {
      throw logic_error("uncreachble apply op");
    }

    char cmp = '\0';
    int64_t c = 0;
    if (tokens.size() > 5) {
      if (tokens.size() < 9) {
        throw logic_error("malformed conditional");
      }
      cmp = tokens[7][0];
      c = stoll(tokens[8]);
      if (cmp != '<' && cmp != '>') {
        throw logic_error("unreachable cmp");
      }
    }

    insts.emplace_back(op, val, cmp, c);
  }
  return insts;
}


int64_t d1() {
  vector<Inst> insts = parse_insts("input.txt");

  int64_t acc = 2026;

  for (size_t i = 0; i < insts.size(); ++i) {
    auto [op, val, cmp, c] = insts[i];

    auto apply_op = [&]() -> int64_t {
      if (op == '+') {
        return acc + val;
      } else if (op == '-') {
        return val - acc;
      } else {
        throw logic_error("uncreachble apply op");
      }
    };

    auto apply_cmp = [&]() -> bool {
      assert(cmp != '\0');

      if (cmp == '<') {
        return acc < c;
      } else if (cmp == '>') {
        return acc > c;
      } else {
        throw logic_error("unreachable cmp");
      }
    };

    if (cmp != '\0' && !apply_cmp()) {
      continue;
    }

    acc = apply_op();
  }
  cout << "acc: " << acc << endl;
  return acc;
}

int main(int argc, char* argv[]) {
  const string path = (argc > 1) ? argv[1] : "input.txt";
  vector<Inst> insts;
  try {
    insts = parse_insts(path);
  } catch (const exception& e) {
    cerr << e.what() << '\n';
    return 1;
  }

  using Range = pair<int64_t, int64_t>;
  constexpr int64_t INF_LO = numeric_limits<int64_t>::min();
  constexpr int64_t INF_HI = numeric_limits<int64_t>::max();

  auto merge_ranges = [&](vector<Range>& ranges) {
    if (ranges.empty()) return;
    sort(ranges.begin(), ranges.end());
    size_t out = 0;
    for (size_t i = 1; i < ranges.size(); ++i) {
      auto [lo, hi] = ranges[i];
      if (ranges[out].second < INF_HI && lo > ranges[out].second + 1) {
        ranges[++out] = {lo, hi};
      } else {
        ranges[out].second = max(ranges[out].second, hi);
      }
    }
    ranges.resize(out + 1);
  };

  vector<Range> candidates{{2026, 2026}};
  vector<Range> tmpcandidates;

  for (int64_t i = static_cast<int64_t>(insts.size()) - 1; i >= 0; --i) {
    auto [op, val, cmp, c] = insts[i];
    tmpcandidates.clear();

    auto push_if_valid = [&](int64_t lo, int64_t hi) {
      if (lo <= hi) {
        tmpcandidates.emplace_back(lo, hi);
      }
    };

    for (auto [ca, cb] : candidates) {
      int64_t na, nb;
      if (op == '+') {
        na = ca - val;
        nb = cb - val;
      } else if (op == '-') {
        na = val - cb;
        nb = val - ca;
      } else {
        throw logic_error("unreachable apply op");
      }

      if (cmp == '\0') {
        push_if_valid(na, nb);
      } else if (cmp == '>') {
        if (c < INF_HI) {
          push_if_valid(max(na, c + 1), nb);
        }
        push_if_valid(ca, min(cb, c));
      } else if (cmp == '<') {
        if (c > INF_LO) {
          push_if_valid(na, min(nb, c - 1));
        }
        push_if_valid(max(ca, c), cb);
      }
    }

    merge_ranges(tmpcandidates);
    candidates.swap(tmpcandidates);
  }

  int64_t count = 0;
  for (auto [lo, hi] : candidates) {
    count += hi - lo + 1;
  }

  cout << count << endl;

  // set<int64_t> cands1(candidates.begin(), candidates.end());
  // vector<int64_t> key = {412, 415, 416, 421, 422, 423, 424, 429, 430, 433, 438, 441, 442, 447, 448, 449, 450, 455, 456, 459, 460, 463, 464, 469, 470, 471, 472, 477, 478, 481, 486, 489, 490, 495, 496, 497, 498, 503, 504, 507};
  // set<int64_t> cands2(key.begin(), key.end());
  // cout << ((cands1 == cands2)? "same" : "diff") << endl;
}

