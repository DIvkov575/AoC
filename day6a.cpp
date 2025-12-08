#include <string>
#include <iostream>
#include <unordered_set>
#include <numeric>
#include <fstream>
#include <cassert>
#include <vector>
#include <cmath>
#include <regex>
#include <sstream>
#include <stdexcept>
#include <algorithm>

#include <boost/multiprecision/cpp_int.hpp>

using boost::multiprecision::cpp_int;
using namespace std;

// count columns in a file
int count_columns(ifstream& file) {
    streampos init_pos = file.tellg();

    // send cursor to start
    file.clear();
    file.seekg(0);

    int num_col = 0;
    string line;
    getline(file, line);
    stringstream sline(line);
    string word;
    while (sline >> word) ++num_col;

    // restore cursor
    file.clear();
    file.seekg(init_pos);

    return num_col;
}

int main() {
    // load input data
    string filename("d6.txt");
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "file didn't open" << endl;
        throw ios_base::failure("Failed to open file: " + filename); 
    }

    int num_cols = count_columns(file);

    // use cpp_int for arbitrarily large numbers
    vector<vector<cpp_int>> nums(num_cols);
    vector<char> ops(num_cols);

    cout << "done count columns" << endl;

    // read data
    string buffer;
    while (getline(file, buffer)) {
        stringstream s(buffer);
        for (int i = 0; i < num_cols; ++i) {
            string word;
            s >> word;

            try {
                nums[i].push_back(cpp_int(word)); // parse as cpp_int
            } catch (const runtime_error&) {
            // } catch (const std::invalid_argument&) {
                ops[i] = word[0];
            }
        }
    }

    cout << "done reading data" << endl;

    // fold data
    cpp_int agg = 0;
    for (int i = 0; i < num_cols; ++i) {
        cpp_int acc;
        switch (ops[i]) {
            case '+':
                acc = accumulate(nums[i].begin(), nums[i].end(), cpp_int(0));
                break;
            case '*':
                acc = accumulate(nums[i].begin(), nums[i].end(), cpp_int(1), [](cpp_int a, cpp_int b) { return a * b; });
                break;
            default:
                acc = 0; // fallback if operator not set
        }

        agg += acc;
    }

    cout << agg << endl;
}

