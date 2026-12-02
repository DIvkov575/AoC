#include <algorithm>
#include<unordered_map>
#include<fstream>
#include<string>
#include <cstdlib>
#include <utility>
#include <iostream>


void p1() {
  std::ifstream in("input.txt");

  std::vector<int> input;

  std::string line;
  while (getline(in, line)) {
    input.push_back(std::atoi(line.c_str()));
  }

  std::unordered_map<int, int> counts;
  for (int num: input) {
    ++counts[num];
  }

  std::vector<std::pair<int,int> > ctv; // maybe we cna just extract thsi
  for (auto kv: counts) {
    ctv.emplace_back(kv.second, kv.first);
  }

  std::nth_element(ctv.begin(), ctv.end() - 4, ctv.end());

  int n = ctv.size();
  int a = ctv[n-1].second;
  int b = ctv[n-2].second;
  int c = ctv[n-3].second;

  std::cout << a * b * c << std::endl;
}
void p2() {
  std::ifstream in("input.txt");

  std::vector<int> input;

  std::string line;
  while (getline(in, line)) {
    input.push_back(std::atoi(line.c_str()));
  }

  std::unordered_map<int, int> counts;
  for (int num: input) {
    ++counts[num];
  }

  std::vector<std::pair<int,int> > ctv; // maybe we cna just extract thsi
  for (auto kv: counts) {
    ctv.emplace_back(kv.second, kv.first);
  }

  std::nth_element(ctv.begin(), ctv.begin() + 2, ctv.end());

  int a = ctv[0].second;
  int b = ctv[1].second;
  int c = ctv[2].second;

  std::cout << a * b * c << std::endl;
}




int main() {
  p2();


}
