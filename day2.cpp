#include<string>
#include<vector>
#include<fstream>
#include<iostream>

using namespace std;

// 28736514579 too low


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

void acc_fakes_in_range(long long& acc, const long long lower, const long long upper) {
  for (long long id_int = lower; id_int <= upper; ++id_int) {
    string id = to_string(id_int);

    if (validate(id)) {
      acc += id_int;
      cout << "id " << id << endl;
      cout << "acc  " << acc << endl;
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




  
  cout << acc << endl;


}
