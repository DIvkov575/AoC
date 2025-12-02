#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int main() {
    ifstream file("key.txt");
    if (!file.is_open()) {
        cout << "Failed to open file" << endl;
        return 1;
    }

    int count = 0;
    int base = 50;
    string buffer;

    while (file >> buffer) {
        char dir = buffer[0];
        int n = stoi(buffer.substr(1));

        if (dir == 'L') {
            count += (base - 1 + n) / 100;
            base = (base - n % 100 + 100) % 100;
        } else if (dir == 'R') {
            count += (base + n - 1) / 100;
            base = (base + n) % 100;
        } else {
            throw runtime_error("Invalid input");
        }
    }

    cout << count << endl;
}
