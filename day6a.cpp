#include <string>
#include <iostream>
#include <ranges>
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

// 91349415322732302 too high
// 10971967361262 too high


// Count columns in a file
int count_columns(ifstream& file) {
    streampos init_pos = file.tellg();

    // Send cursor to start
    file.clear();
    file.seekg(0);

    int num_col = 0;
    string line;
    if (getline(file, line)) {
        stringstream sline(line);
        string word;
        while (sline >> word) ++num_col;
    }

    // Restore cursor
    file.clear();
    file.seekg(init_pos);

    return num_col;
}

int count_lines(ifstream& file) {
    streampos init_pos = file.tellg();

    // Send cursor to start
    file.clear();
    file.seekg(0);

    int num_lines = 0;
    string line;
    while (getline(file, line)) ++num_lines;

    // Restore cursor
    file.clear();
    file.seekg(init_pos);

    return num_lines;
}

vector<int> get_header(ifstream& file) {
    streampos init_pos = file.tellg();

    // Send cursor to start
    file.clear();
    file.seekg(0);

    int num_lines = count_lines(file);    
    int num_columns = count_columns(file);

    vector<vector<int>> string_lengths(num_columns);
    for (int line_count = 0; line_count < num_lines - 1; ++line_count) {
        for (int col_count = 0; col_count < num_columns; ++col_count) {
            string buffer;
            file >> buffer;

            string_lengths[col_count].push_back(buffer.size());
        }
    }

    vector<int> header;
    for (int col_count = 0; col_count < num_columns; ++col_count) {
        header.push_back(*max_element(string_lengths[col_count].begin(), string_lengths[col_count].end()));
    }

    // Restore cursor
    file.clear();
    file.seekg(init_pos);

    return header;
}

vector<vector<string>> transpose(vector<vector<string>> data) {
    vector<vector<string>> transposed(data[0].size());
    for (int i = 0; i < data[0].size(); ++i) {
        for (int j = 0; j < data.size(); ++j) {
            transposed[i].push_back(data[j][i]);
        }
    }
    return transposed;
}



int main() {
    string filename("d6.txt");
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "file didn't open" << endl;
        throw ios_base::failure("Failed to open file: " + filename);
    }

    int num_columns = count_columns(file);
    int num_lines = count_lines(file);
    vector<int> header = get_header(file);
    vector<char> ops(num_columns);

    // load data
    vector<vector<string>> raw_data(num_columns);
    for (int line_num = 0; line_num < num_lines - 1; ++line_num) {
        for (int col_num = 0; col_num < num_columns; ++col_num) {
            int col_width = header[col_num];

            string buffer = "";
            for (int i = 0; i < col_width; ++i) {
                buffer += file.get();
            }
            file.get();

            raw_data[col_num].push_back(buffer);
        }
    }

    for (int i = 0; i < num_columns; ++i) {
        file >> ops[i];    
    }


    // parse data
    vector<vector<cpp_int>> parsed_data(num_columns);
    for (int col_num = 0; col_num < num_columns; ++col_num) {
        int col_width = header[col_num];
        vector<string> column = raw_data[col_num];
        for (int col_position = 0; col_position < col_width; ++col_position) {
            string buffer = "";
            for (string elem: column) {
                if (elem[col_position] != ' ') buffer += elem[col_position];
            }
            parsed_data[col_num].push_back(cpp_int(buffer));
        }
    }



    // apply operations
    cpp_int tot_agg = 0;
    for (int col_num = 0; col_num < num_columns; ++col_num) {
        vector<cpp_int> col = parsed_data[col_num];
        char op = ops[col_num];
        cpp_int agg = 0;
        if (op == '+') {
            agg = accumulate(col.begin(), col.end(), cpp_int(0));
        } else if (op == '*') {
            agg = accumulate(col.begin(), col.end(), cpp_int(1), multiplies<cpp_int>());
        }

        tot_agg += agg;
    }

    cout << tot_agg << endl;

    
}
