#include<string>
#include<vector>
#include<fstream>
#include<iostream>

using namespace std;

// 865098811 too low

bool validate_pattern(const string& pattern, const string& id) {
    for (int j = 0; j < id.size(); j += pattern.size()) {
      if (j + pattern.size() > id.size()) {return false; }

      if (id.substr(j, pattern.size()) != pattern) {return false;}
    }
    return true;
}


void acc_fakes_in_range(int& acc, const int lower, const int upper) {
  for (int id_int = lower; id_int <= upper; ++id_int) {
    string id = to_string(id_int);

    string buf{};
    buf += id[0];

    for (int i = 1; i < id.size(); ++i) {
      // pattern match
      if (id.substr(i, buf.size()) == buf) {
        if (validate_pattern(buf, id)) { acc += id_int; cout << id_int << endl;}
      } else {
        buf += id[i];
      }
    }
  }
}

int main() {
  int acc = 0;

  // fstream file("ranges.txt");
  // if (!file.is_open()) { throw runtime_error("wom womp"); }
  //
  // int a;
  // int b;
  // string buf;
  // char c;
  // while (file.get(c)) {
  //   switch (c) {
  //     case '-':
  //       a = stoi(buf);
  //       buf = "";
  //       break;
  //     case ',':
  //       b = stoi(buf);
  //       buf = "";
  //       acc_fakes_in_range(acc, a, b);
  //       break;
  //     default:
  //       buf += c;
  //   }
  // }
  //



  acc_fakes_in_range(acc, 95, 115);
  cout << acc << endl;
  acc = 0;
  // acc_fakes_in_range(acc, 242424, 242424);
  // cout << acc << endl;
  // acc = 0;
  // acc_fakes_in_range(acc, 1235123, 1235123);
  // cout << acc << endl;
  // acc = 0;
  // acc_fakes_in_range(acc, 5789578957893, 5789578957893);
  // cout << acc << endl;
  // acc = 0;
  // cout << acc << endl;

}
