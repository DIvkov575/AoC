#include "../lib.hpp"


void p1() {
  auto get_distance = [](char state, char target) -> size_t {
    static const std::array<size_t, 26> ctoid = [] {
      std::array<size_t, 26> t{};
      t['r' - 'a'] = 0;
      t['o' - 'a'] = 1;
      t['y' - 'a'] = 2;
      t['g' - 'a'] = 3;
      t['b' - 'a'] = 4;
      t['v' - 'a'] = 5;
      return t;
    }();

    size_t a = ctoid[state - 'a'];
    size_t b = ctoid[target - 'a'];
    return b > a ? b - a : 6 + b - a;
  };

  std::ifstream in("input.txt");
  std::string line;
  if (!getline(in, line)) { std::runtime_error("getline error"); }

  // line = "roygbv";
  // line = "vbgyor";


  int acc = 0;
  acc += get_distance('r', line[0]);

  for (int i = 1; i < line.size(); ++i) {
    // std::cout << get_distance(line[i-1], line[i]) << std::endl;
    acc += get_distance(line[i-1], line[i]);
  }

  std::cout << acc << std::endl;

}


void p2() {

  std::ifstream in("input.txt");
  std::string line;
  if (!getline(in, line)) { std::runtime_error("getline error"); }
  // line = "roygbv";;
  // line = "vrvbvg";
  // line = "groovyyoyo";

  std::array<char, 6> chars = {'r', 'v', 'b', 'g', 'y', 'o'};
  std::array<size_t, 26> counts;
  for (int i = 0; i < 26; ++i)  {counts[i] = 0;}
  for (char c: line) { ++counts[c - 'a']; }


  size_t acc = 0;
  size_t l = 0;
  // for (; l < 6; ++l) { if (counts[chars[l] - 'a'] > 0) { break; }}
  // while (l < 6) {
  //   size_t lcidx = chars[l] - 'a';


  // cout << l << chars[l] << ' ' << r << ' ' << counts[chars[r] - 'a']<< endl;

  for (size_t r= 0; r < 6; ++r) {
    size_t rcidx = chars[r] - 'a';

    if (counts[rcidx] == 0) { continue;}
    acc += 6 * (counts[rcidx] - 1); 
    cout << r << ' ' << chars[r] << ' ' << rcidx << ' ' << ' '<< acc << endl;


    acc += 6 + l - r;
    l = r;
  }
  //   if (l == 5 || (r == 5 && counts[chars[r] - 'a'] == 0)) {break ;}
  // }

  std::cout << acc << std::endl;




}


int main() {
  cout << "running" << endl;
  p2();

} 
