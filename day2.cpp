#include<string>
#include<vector>
#include<fstream>
#include<iostream>

using namespace std;


bool validate(const string& id) {
    if (id.size()%2 == 1) {
      return false;
    }

    if (id.substr(0, id.size() / 2) == id.substr(id.size()/2, id.size())) {
      return true;
    } else {
      return false;
    }
}

void acc_fakes_in_range(int& acc, const int lower, const int upper) {
  for (int id_int = lower; id_int <= upper; ++id_int) {
    string id = to_string(id_int);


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



  // acc_fakes_in_range(acc, 95, 115);
  // cout << acc << endl;
  // acc = 0;


  cout << validate("11") << endl;
}
