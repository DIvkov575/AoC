#include<iostream>
#include<string>
#include<vector>
#include<fstream>
#include<cassert>
#include<cmath>
#include <cstdint>

using namespace std;


int64_t max_joltage(string bank) {

  int64_t acc = 0;

  int64_t last_idx = 0;
  for (int64_t digit_count = 12; digit_count > 0; --digit_count) {
    int64_t best = bank[last_idx] - '0';

    for (int64_t i = last_idx; i < bank.size() - digit_count + 1; ++i) {
      // cout << bank[i] - '0';
      if (bank[i] - '0' > best) {
        best = bank[i] - '0';
        last_idx = i;
      }
    }

    // cout << last_idx << endl;
    // cout << best * pow(10, digit_count-1) << " " << endl;


    // cout << best << " " <<acc << endl;
    acc *= 10;
    acc += best;

    last_idx += 1;
  }

  return acc;
}

int main() {
  // cout << max_joltage(string("811111111111119")) << endl;
  // exit(1);

  ifstream file("d3.txt");

  if (!file.is_open()) {
    cout << "bs" << endl;
    assert (false);
  }


  int64_t acc = 0;
  string buf;
  while (file >> buf) {
    acc += max_joltage(buf);
  }
  cout << acc << endl;


}
