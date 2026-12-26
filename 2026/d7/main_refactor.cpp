#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <unordered_map>
#include <stdexcept>

using namespace std;

class Coord {
  public:
  int y = 0;
  int x = 0;
  Coord() = default;
  Coord(int y_, int x_): y(y_), x(x_) {}
  Coord operator+(const Coord& o) const { return Coord(y + o.y, x + o.x); }
  Coord operator/(int c) const { return Coord(y / c, x / c); }
};

ostream& operator<<(ostream& os, const Coord& c) {
  return os << "(" << c.x << ", " << c.y << ")";
}

enum class optype { Abs, Rel, Between };

// One parsed line. Replaces location_to_linenum + re-tokenizing on every visit.
//
//   Abs:      dst is at y,x            -> val = (y,x)
//   Rel:      dst is dy,dx from a      -> val = (dy,dx), a = dependency
//   Between:  dst is between a and b   -> a, b = the two registers
struct Instr {
  int line = -1;        // index into the input, kept for debugging
  optype type = optype::Abs;
  string dst;
  string a;             // Rel: dependency. Between: first register.
  string b;             // Between only: second register.
  Coord val;            // Abs: position. Rel: offset.
};

// "12,-5" -> Coord(12, -5)
Coord parse_coord(const string& raw) {
  // TODO: split on ',' and stoi both halves. Same code is currently
  // duplicated in the Abs and Rel branches of the old dfs.
  throw runtime_error("parse_coord: not implemented");
}

optype detect_type(const vector<string>& t) {
  if (t.at(2) == "at") return optype::Abs;
  if (t.at(3) == "from") return optype::Rel;
  if (t.at(2) == "between") return optype::Between;
  throw runtime_error("unknown optype");
}

Instr parse_instr(int line, const vector<string>& t) {
  Instr in;
  in.line = line;
  in.dst = t.at(0);
  in.type = detect_type(t);

  switch (in.type) {
    case optype::Abs:
      // TODO: in.val = parse_coord(t.at(3));
      break;
    case optype::Rel:
      // TODO: in.val = parse_coord(t.at(2));
      // TODO: in.a = t.at(4);
      break;
    case optype::Between:
      // TODO: in.a = t.at(3);
      // TODO: in.b = t.at(5);
      break;
  }
  return in;
}

int main() {
  ifstream file("input.txt");
  string buffer;
  int line = 0;

  // location name -> its parsed instruction (type, dst, a, b, val).
  unordered_map<string, Instr> program;
  while (getline(file, buffer)) {
    vector<string> tokens;
    stringstream ss(buffer);
    string word;
    while (ss >> word) tokens.push_back(word);

    Instr in = parse_instr(line++, tokens);
    program[in.dst] = in;
  }

  unordered_map<string, Coord> location;   // memo

  auto dfs = [&](auto&& self, const string& loc) -> Coord {
    if (auto it = location.find(loc); it != location.end()) return it->second;

    const Instr& in = program.at(loc);
    Coord out;
    switch (in.type) {
      case optype::Abs:
        // TODO: out = in.val;
        break;
      case optype::Rel:
        // TODO: out = self(self, in.a) + in.val;
        break;
      case optype::Between:
        // TODO: out = (self(self, in.a) + self(self, in.b)) / 2;
        break;
    }
    return location[loc] = out;
  };

  cout << dfs(dfs, "SHOVEL") << endl;
}
