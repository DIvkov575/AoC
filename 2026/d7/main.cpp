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

using namespace std;

class Coord {
  public:
  int y;
  int x;
  Coord() = default;
  Coord(int y_, int x_): y(y_), x(x_) {}
  Coord operator-(const Coord& other) const {
    return Coord(y - other.y, x - other.x);
  }
  Coord operator+(const Coord& other) const {
    return Coord(y + other.y, x + other.x);
  }
  Coord operator/(int c) const {
    return Coord(y/c, x/c);
  }
};

ostream& operator<<(ostream& os, const Coord& c) {
  return os <<c.y << "," << c.x;
}

enum class optype {
  Abs,
  Rel,
  Between,
};
optype get_optype(const vector<string>& instruction) {
  if (instruction[2] == "at") {
    return optype::Abs;
  } else if (instruction[3] == "from") {
    return optype::Rel;
  } else if (instruction[2] == "between") {
    return optype::Between;
  } else {
    throw runtime_error("undefuned optype");
  }
}

Coord parse_coord(const string& raw) {
  int compos = raw.find(",");
  return Coord(stoi(raw.substr(0, compos)), stoi(raw.substr(compos+1)));
}

int main() {
  ifstream file("input.txt");
  vector<vector<string>> instructions;
  string buffer;
  while(getline(file, buffer)) {
    vector<string> instruction;
    stringstream ss(buffer);
    string word;
    while (ss >> word) {
      instruction.push_back(word);
    }
    instructions.push_back(instruction);
  }

  int n = instructions.size();

  unordered_map<string, vector<int>> refs;
  for (int i = 0; i < n; ++i) {
    const auto& t = instructions[i];
    refs[t[0]].push_back(i);
    switch (get_optype(t)) {
      case optype::Abs: break;
      case optype::Rel: refs[t[4]].push_back(i); break;
      case optype::Between: refs[t[3]].push_back(i); refs[t[5]].push_back(i); break;
    }
  }

  unordered_map<string, Coord> location;
  deque<string> work;
  int conflicts = 0;

  auto known = [&](const string& r) { return location.count(r) > 0; };
  auto set_loc = [&](const string& r, Coord c) {
    auto [it, inserted] = location.emplace(r, c);
    if (inserted) work.push_back(r);
    else if (it->second.y != c.y || it->second.x != c.x) ++conflicts;
  };

  auto apply = [&](int i) {
    const auto& t = instructions[i];
    const string& dst = t[0];
    switch (get_optype(t)) {
      case optype::Abs:
        set_loc(dst, parse_coord(t[3]));
        break;
      case optype::Rel: {
        Coord d = parse_coord(t[2]);
        const string& dep = t[4];
        if (known(dep)) set_loc(dst, location.at(dep) + d);
        else if (known(dst)) set_loc(dep, location.at(dst) - d);
        break;
      }
      case optype::Between: {
        const string& A = t[3];
        const string& B = t[5];
        if (known(A) && known(B)) {
          set_loc(dst, (location.at(A) + location.at(B)) / 2);
        } else if (known(dst) && known(A)) {
          Coord d = location.at(dst);
          set_loc(B, d + d - location.at(A));
        } else if (known(dst) && known(B)) {
          Coord d = location.at(dst);
          set_loc(A, d + d - location.at(B));
        }
        break;
      }
    }
  };

  for (int i = 0; i < n; ++i) apply(i);
  while (!work.empty()) {
    string reg = work.front();
    work.pop_front();
    for (int line : refs[reg]) apply(line);
  }

  if (!known("X")) {
    unordered_map<string, int> col;
    for (const auto& kv : refs) if (!known(kv.first)) col[kv.first] = col.size();
    int V = col.size();

    vector<vector<double>> M;
    auto add_eq = [&](vector<pair<string,int>> terms, Coord rhs) {
      vector<double> row(V + 2, 0.0);
      row[V] = rhs.y;
      row[V + 1] = rhs.x;
      bool has_unknown = false;
      for (auto& [reg, coef] : terms) {
        if (known(reg)) {
          row[V]     -= coef * location.at(reg).y;
          row[V + 1] -= coef * location.at(reg).x;
        } else {
          row[col.at(reg)] += coef;
          has_unknown = true;
        }
      }
      if (has_unknown) M.push_back(row);
    };
    for (int i = 0; i < n; ++i) {
      const auto& t = instructions[i];
      switch (get_optype(t)) {
        case optype::Abs: break;
        case optype::Rel:
          add_eq({{t[0], 1}, {t[4], -1}}, parse_coord(t[2]));
          break;
        case optype::Between:
          add_eq({{t[0], 2}, {t[3], -1}, {t[5], -1}}, Coord(0, 0));
          break;
      }
    }

    int R = M.size();
    vector<int> pivot_row_of_col(V, -1);
    int r = 0;
    for (int c = 0; c < V && r < R; ++c) {
      int best = r;
      for (int k = r; k < R; ++k) if (abs(M[k][c]) > abs(M[best][c])) best = k;
      if (abs(M[best][c]) < 1e-9) continue;
      swap(M[r], M[best]);
      double pv = M[r][c];
      for (double& v : M[r]) v /= pv;
      for (int k = 0; k < R; ++k) {
        if (k == r || abs(M[k][c]) < 1e-12) continue;
        double f = M[k][c];
        for (int j = c; j < V + 2; ++j) M[k][j] -= f * M[r][j];
      }
      pivot_row_of_col[c] = r++;
    }

    auto itx = col.find("X");
    if (itx != col.end() && pivot_row_of_col[itx->second] != -1) {
      int row = pivot_row_of_col[itx->second];
      bool determined = true;
      for (int c = 0; c < V; ++c)
        if (c != itx->second && abs(M[row][c]) > 1e-9) determined = false;
      if (determined) {
        location["X"] = Coord((int)llround(M[row][V]), (int)llround(M[row][V + 1]));
      }
    }
  }

  if (conflicts) cerr << "conflicting positions: " << conflicts << endl;
  if (!known("X")) throw runtime_error("X not resolved");
  cout << location.at("X") << endl;

}
