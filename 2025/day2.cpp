#include<string>
#include<vector>
#include<fstream>
#include<iostream>

using namespace std;

// 31126339231 too low


bool validate_pattern(const string& pattern, const string& id) {
    for (long long j = 0; j < id.size(); j += pattern.size()) {
      if (j + pattern.size() > id.size()) {return false; }

      if (id.substr(j, pattern.size()) != pattern) {return false;}
    }
    return true;
}


void acc_fakes_in_range(long long& acc, const long long lower, const long long upper) {
  for (long long id_int = lower; id_int <= upper; ++id_int) {
    string id= to_string(id_int);

    string buf{};
    buf += id[0];

    for (long long i = 1; i < id.size(); ++i) {
      // if (id == "1188511885") {
      //   cout << i << " " << buf << " " << id.substr(i, buf.size()) << endl;
      // }
      // pattern match
      // if (id.substr(i, buf.size()) == buf) {
        if (validate_pattern(buf, id)) { 
          acc += id_int;
          cout << id_int << endl;
          break;
        // }
      } else {
        buf += id[i];
      }
    }
  }
}



int main() {
  long long acc = 0;

  fstream file("ranges.txt");
  if (!file.is_open()) { throw runtime_error("wom womp"); }

  long long a;
  long long b;
  string buf;
  char c;
  while (file.get(c)) {
    switch (c) {
      case '-':
        a = stoll(buf);
        buf = "";
        break;
      case ',':
        b = stoll(buf);
        buf = "";
        acc_fakes_in_range(acc, a, b);
        // cout << a << " - " << b << endl;
        break;
      default:
        buf += c;
    }
  }

  // acc_fakes_in_range(acc, 1188511880, 1188511890);



  
  cout << acc << endl;
}
