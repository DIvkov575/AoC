#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;


int count_all_rolls(vector<vector<int> >& map) {
  int ctr = 0;
  for (vector<int> row: map) {
    for (int elem: row) {
      ctr += elem;
    }
  }
  return ctr;
}


int count_rolls(vector<vector<int> >& map) {
    int rows = map.size();
    int cols = map[0].size();
    int accessible = 0;

    // Neighbor offsets for 8 directions
    const int di[8] = {-1,-1,-1,0,0,1,1,1};
    const int dj[8] = {-1,0,1,-1,1,-1,0,1};

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (map[i][j] == 0) continue; // skip empty cells

            int neighbor_count = 0;
            for (int k = 0; k < 8; ++k) {
                int ni = i + di[k];
                int nj = j + dj[k];
                if (ni >= 0 && ni < rows && nj >= 0 && nj < cols) {
                    neighbor_count += map[ni][nj];
                }
            }

            if (neighbor_count < 4) {
                ++accessible;
            }
        }
    }

    return accessible;
}


int check_movability(const vector<vector<int> >& mp, int i, int j) {
    int rows = mp.size();
    int cols = mp[0].size();

    int neighbors = 0;
    if (i == 0) { 
        if (j == 0) { 
            neighbors = mp[i][j + 1] + mp[i + 1][j] + mp[i + 1][j + 1];
        } else if (j == cols - 1) { 
            neighbors = mp[i][j - 1] + mp[i + 1][j - 1] + mp[i + 1][j];
        } else { 
            neighbors = mp[i][j - 1] + mp[i][j + 1] +
                        mp[i + 1][j - 1] + mp[i + 1][j] + mp[i + 1][j + 1];
        }
    } else if (i == rows - 1) { 
        if (j == 0) { 
            neighbors = mp[i - 1][j] + mp[i - 1][j + 1] + mp[i][j + 1];
        } else if (j == cols - 1) { 
            neighbors = mp[i - 1][j - 1] + mp[i - 1][j] + mp[i][j - 1];
        } else { 
            neighbors = mp[i - 1][j - 1] + mp[i - 1][j] + mp[i - 1][j + 1] +
                        mp[i][j - 1] + mp[i][j + 1];
        }
    } else { 
        if (j == 0) { 
            neighbors = mp[i - 1][j] + mp[i - 1][j + 1] +
                        mp[i][j + 1] +
                        mp[i + 1][j] + mp[i + 1][j + 1];
        } else if (j == cols - 1) { 
            neighbors = mp[i - 1][j - 1] + mp[i - 1][j] +
                        mp[i][j - 1] +
                        mp[i + 1][j - 1] + mp[i + 1][j];
        } else { 
            neighbors = mp[i - 1][j - 1] + mp[i - 1][j] + mp[i - 1][j + 1] +
                        mp[i][j - 1]               + mp[i][j + 1] +
                        mp[i + 1][j - 1] + mp[i + 1][j] + mp[i + 1][j + 1];
        }
    }

    return (neighbors < 4);

}

int main() {
    ifstream file("d4.txt"); // your input file
    if (!file.is_open()) {
        cerr << "file not opened\n";
        return 1;
    }

    vector<vector<int>> map;
    string line;
    while (getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back(); // handle Windows line endings
        vector<int> row;
        for (char c : line) {
            if (c == '@') row.push_back(1);
            else if (c == '.') row.push_back(0);
        }
        if (!row.empty()) map.push_back(row);
    }

    int count_i = count_all_rolls(map);


    bool removed = true;
    while (removed) {
      cout << "I";
      cout.flush();
      removed = false;
      for (int i = 0; i < map.size(); ++i) {
        for (int j = 0; j < map.size(); ++j) {

          if ((map[i][j] == 1) && (check_movability(map, i, j))) {
            removed = true;
            map[i][j] = 0;
          }

        }
      }
    }


    int count_f = count_all_rolls(map);


    cout << endl;
    cout << count_i << endl;
    cout << count_f << endl;
    cout << count_f - count_i << endl;




    return 0;
}

