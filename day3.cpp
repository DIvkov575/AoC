#include<iostream>
#include<string>
#include<vector>
#include<fstream>
#include<cassert>

using namespace std;


int max_joltage(string bank) {
  int a = bank[0] - '0';
  int a_idx = 0;

  for (int i = 0; i < bank.size() - 1; ++i) {
    if (bank[i] - '0' > a) {
      a = bank[i] - '0';
      a_idx = i;

    }
  }

  int b = bank[a_idx + 1] - '0';
  // int b = idx;

  for (int j = a_idx + 1; j < bank.size(); ++j) {
    if (bank[j] - '0' > b) {
      b = bank[j] - '0';
    }
  }

  return 10*a + b;
}

int main() {
  // cout << max_joltage(string("811111111111119")) << endl;

  ifstream file("d3.txt");

  if (!file.is_open()) {
    cout << "bs" << endl;
    assert (false);
  }


  int acc = 0;
  string buf;
  while (file >> buf) {
    acc += max_joltage(buf);
  }

  cout << acc << endl;


}
