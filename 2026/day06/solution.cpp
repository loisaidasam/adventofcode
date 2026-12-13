
#include <array>
#include <iostream>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace std;


int bfs(unordered_map<string, unordered_set<string>> connections, string src, string dest) {
    queue<string> q;
    q.push(src);
    unordered_map<string, int> distances;
    distances[src] = 0;
    while (q.size()) {
        string node = q.front();
        q.pop();
        if (node == dest) {
            return distances[node];
        }
        for (const string& connection : connections[node]) {
            if (! distances.count(connection)) {
                distances[connection] = distances[node] + 1;
                q.push(connection);
            }
        }
    }
    return -1;
}

string solution1() {
    // Build the grid
    unordered_map<string, unordered_set<string>> connections;
    string s;
    while (cin >> s) {
        size_t dash = s.find('-');

        // Add the key
        string key  = s.substr(0, dash);
        if (connections.find(key) == connections.end()) {
            connections[key] = unordered_set<string>();
        }

        // Add the values
        string right = s.substr(dash + 1);
        istringstream iss(right);
        string token;
        while (getline(iss, token, ',')) {
            connections[key].insert(token);

            // Add key for each value too
            if (connections.find(token) == connections.end()) {
                connections[token] = unordered_set<string>();
            }
            connections[token].insert(key);
        }
    }

    // Find the corners of the grid
    cout << "4 corners: ";
    array<string, 4> corners;
    int i = 0;
    // C++17 structured bindings style
    for (const auto& [key, values] : connections) {
        if (values.size() == 2) {
            corners[i] = key;
            i++;
            cout << key << " ";
        }
    }
    cout << endl;

    // Find all distances from each corner to ALL squares
    unordered_map<string, unordered_map<string, int>> distances;
    unordered_set<string> seen;
    for (const string& corner : corners) {
        distances[corner] = unordered_map<string, int>();
        for (const auto& [key, values] : connections) {
            distances[corner][key] = bfs(connections, corner, key);
            // cout << "distance from " << corner << " to " << key << ": " << distances[corner][key] << endl;
        }
    }

    // There should be one square that is equidistant from all four corners
    for (const auto& [key, values] : distances[corners[0]]) {
        if (distances[corners[0]][key] == distances[corners[1]][key] &&
            distances[corners[0]][key] == distances[corners[2]][key] &&
            distances[corners[0]][key] == distances[corners[3]][key]) {
                return key;
        }
    }

    return "";
}

int solution2() {
    return 0;
}

int main() {
    cout << solution1() << endl;
    // cout << solution2() << endl;
    return 0;
}
