#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
  ifstream file("input.txt");
  if (!file) {
    cerr << "Could not open input.txt\n";
    return 1;
  }

  vector<string> input;
  string line;
  while (getline(file, line)) {
    input.push_back(line);
  }

  // Part 1

  // Part 2

  return 0;
}
