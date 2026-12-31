#include <chrono>
#include <fstream>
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

int main() {
  vector<Inst> insts;
  try {
    insts = parse_insts("input.txt");
  } catch (const exception& e) {
    cerr << e.what() << '\n';
    return 1;
  }
  cout << "inited insts" << endl;

  int64_t n = insts.size();
  // int64_t acc = 2026;
  vector<int64_t> candidates{2026};
  candidates.reserve(1ul << 32);
  // vector<int64_t> candidates(6994190, 0);


  auto t1 = chrono::system_clock::now();
  auto t2 = chrono::system_clock::now();
  t1 = chrono::system_clock::now();
  for (int64_t i = n-1; i >= 0;--i) {
    t2 = chrono::system_clock::now();
    auto td = duration_cast<chrono::seconds>(t2-t1).count();
    t1 = chrono::system_clock::now();
    cout << i << " " << candidates.size() << " " << td<< endl;

    auto [op, val, cmp, c] = insts[i];
    vector<int64_t> tmpcandidates;
    tmpcandidates.reserve(1ul << 32);

    for (int64_t candidate: candidates) {
      int64_t acc;

      if (op == '+') {
        acc = candidate - val;
      } else if (op == '-') {
        acc = val - candidate;
      } else {
        throw logic_error("uncreachble apply op");
      }

      if (cmp != '\0') {
        if (cmp == '>' && candidate <= c) {
          tmpcandidates.push_back(candidate);
        } else if (cmp == '<' && candidate >= c) {
          tmpcandidates.push_back(candidate);
        }

        if (cmp == '>' && acc > c) {
          tmpcandidates.push_back(acc);
        } else if (cmp == '<' && acc < c) {
          tmpcandidates.push_back(acc);
        }
      } else {
        tmpcandidates.push_back(acc);
      }
    } // canidate: candidates
    std::swap(candidates, tmpcandidates);
    tmpcandidates.clear();
  }

  cout << endl;
  for (auto candidate: candidates) {
    cout << candidate << " ";
  }
  cout << endl;

  // set<int64_t> cands1(candidates.begin(), candidates.end());
  // vector<int64_t> key = {412, 415, 416, 421, 422, 423, 424, 429, 430, 433, 438, 441, 442, 447, 448, 449, 450, 455, 456, 459, 460, 463, 464, 469, 470, 471, 472, 477, 478, 481, 486, 489, 490, 495, 496, 497, 498, 503, 504, 507};
  // set<int64_t> cands2(key.begin(), key.end());
  // cout << ((cands1 == cands2)? "same" : "diff") << endl;
}

