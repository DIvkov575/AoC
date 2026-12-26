// [A]: When pressed, appends A to the displayed value. (If the displayed value was 0, it is replaced with A instead.) So, if the screen currently shows 0, pushing [3] once would change the value to 3, and pushing it a second time would change the value to 33.
// [*A]: When pressed, multiplies the displayed value by A. If the screen currently shows 0, pushing [*11] once would leave the value as 0; if the screen currently shows 123, pushing [*11] would change the value to 1353.
// [/A]: When pressed, divides the displayed value by A, rounded down. If the screen currently shows 118, pushing [/7] would change the value to 16; pushing [/7] again would change the value to 2.
// [A->B]: When pressed, replaces all instances of A in the displayed value with B. If the screen currently shows 101, pushing [1->8] would change the value to 808. If the screen currently shows 0, pushing [0->8] would change the value to 8.
// [oct]: When pressed, replaces the displayed value with the digits of its octal representation. If the screen currently shows 123, pushing [oct] would change the value to 173; pushing [oct] a second time would change the value to 255.
// [bksp]: When pressed, removes the rightmost digit of the displayed value. (If the displayed value only had one digit, the value becomes 0 instead.) If the screen currently shows 26, pushing [bksp] would change the value to 2; pushing [bksp] a second time would change the value to 0, and pushing [bksp] again would leave the value as 0.
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <unordered_map>
#include <unordered_set>
#include <deque>
#include <format>


using namespace std;

int main() {
  std::vector<string> buttons;

  ifstream file("input.txt");
  string buffer;
  getline(file, buffer);
  stringstream ss(buffer);
  while (ss >> buffer) {buttons.push_back(buffer);}

  long long total_score = 0;
  unordered_map<int, int> G;  // score -> steps
  deque<pair<int,int>> q; // score , step
  q.push_back({0,0});
  unordered_set<int> ts;

  while (!q.empty()) {
    auto [score, t] = q.front();
    q.pop_front();

    for (const string& button: buttons) {
      int new_score = -1;
      if (button[1] =='/') {
        int a = button[2] - '0';
        new_score = score/a;
      } else if (button[1] =='*') {
        int a = button[2] - '0';
        new_score = score * a;
      } else if (button[1] =='o') {
        string buf = format("{:o}", score);
        if (buf.size() > 4) continue;
        new_score = stoi(buf);
      } else if (button[1] =='b') {
        new_score = score/10;
      } else if (button[2] =='-') {
        char key = button[1];
        char val = button[4];
        string buf = to_string(score);
        for (int i =0; i < buffer.size(); ++i) {
          if (buf[i] == key) {
            buf[i] = val;
          }
        }
        if (buf.size() > 4) continue;
        new_score = stoi(buf);
      } else {
        int a = button[1] - '0';
        new_score = score * 10 + a;
      }


      if (new_score == -1 || score == new_score) {
        continue;
      }

      if (new_score <= 9999 && G.find(new_score) == G.end()) {
          total_score += new_score;
          G[new_score] = t;
          q.push_back({new_score, t+1});
      }
      // cout << t << " " << score << " " << q.size() << " "<<total_score << endl;
      // [/2] [*8] [3] [oct] [1->9] [4] [bksp] [0->9] [*6]
    }
  }
  cout << '\n' << total_score << endl;

}
