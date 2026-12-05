
#include <iostream>
#include <vector>

using namespace std;

vector<vector<char>> grid;

void read_grid() {
    string line;
    while (cin >> line) {
        grid.push_back(vector<char>());
        for (char c : line) {
            // grid[grid.size()-1].push_back(c);
            // Same!
            grid.back().push_back(c);
        }
    }
}

int solution1() {
    read_grid();
    const int LEN = grid.size();
    int matches = 0;
    for (int i = 0; i < LEN; i++) {
        for (int j = 0; j < LEN; j++) {
            // Only check if top left is a tree
            if (grid[i][j] != '#') {
                continue;
            }
            for (int size = 1; size <= LEN; size++) {
                if (i + size >= LEN || j + size >= LEN) {
                    continue;
                }
                if (grid[i+size][j] != '#') {
                    continue;
                }
                if (grid[i][j+size] != '#') {
                    continue;
                }
                if (grid[i+size][j+size] != '#') {
                    continue;
                }
                matches++;
            }
        }
    }
    return matches;
}

int solution2() {
    return 0;
}

int main() {
    cout << solution1() << endl;
    // cout << solution2() << endl;
    return 0;
}
