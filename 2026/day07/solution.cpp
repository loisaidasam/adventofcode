
#include <iostream>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace std;


const bool VERBOSE = true;

class Point {
    public:
        int x;
        int y;
        Point() = default;
        Point(int x_, int y_) {
            x = x_;
            y = y_;
        }

        string to_string() {
            return std::to_string(x) + ',' + std::to_string(y);
        }
};

/**
 * A is at 10606,13707
 * B is +17,-161 from A
 * C is -91,+60 from D
 * E is at 10379,13888
 * G is +0,-0 from H
 * SHOVEL is between F and C
 * F is at 9960,13817
 * D is between E and B
 */
class Instructions {
    public:
        /**
         * A is at 10606,13707
         */
        void handle_is_at(vector<string> tokens) {
            if (VERBOSE) {
                cout << "handle_is_at(" << tokens[0] << ")" << endl;
            }
            int x, y;
            char comma;
            istringstream iss(tokens[3]);
            // Magic
            iss >> x >> comma >> y;
            coords[tokens[0]] = Point(x, y);
        }

        /**
         * D is between E and B
         */
        void handle_is_between(vector<string> tokens) {
            if (VERBOSE) {
                cout << "handle_is_between(" << tokens[0] << ")" << endl;
            }
            Point p1 = coords[tokens[3]];
            Point p2 = coords[tokens[5]];
            int x = (p1.x + p2.x) / 2;
            int y = (p1.y + p2.y) / 2;
            coords[tokens[0]] = Point(x, y);
        }

        /**
         * C is -91,+60 from D
         */
        void handle_is_from(vector<string> tokens) {
            if (VERBOSE) {
                cout << "handle_is_from(" << tokens[0] << ")" << endl;
            }
            Point p = coords[tokens[4]];
            int x, y;
            char comma;
            istringstream iss(tokens[2]);
            // Magic
            iss >> x >> comma >> y;
            coords[tokens[0]] = Point(p.x + x, p.y + y);
        }

        void read_instructions() {
            string line;
            while (getline(cin, line)) {
                istringstream iss(line);
                string word;
                vector<string> tokens;
                while (iss >> word) {
                    tokens.push_back(word);
                }
                // Can there be multiple instructions for a key?
                if (! location_instructions.count(tokens[0])) {
                    location_instructions[tokens[0]] = vector<vector<string>>();
                }
                location_instructions[tokens[0]].push_back(tokens);
            }
        }

        string resolve_deps(string target) {
            queue<string> to_resolve;
            to_resolve.push(target);
            while (! coords.count(target)) {
                string location = to_resolve.front();
                to_resolve.pop();
                if (VERBOSE) {
                    cout << "Resolve: " << location << " - q.size()=" << to_resolve.size() << endl;
                }
                // Already resolved this one
                if (coords.count(location)) {
                    // cout << "Already resolved" << endl;
                    continue;
                }
                // If not, let's figure out how to resolve it
                bool resolved = false;
                // First see if any of the relevant instructions can be resolved
                for (const auto& tokens : location_instructions[location]) {
                    // cout << endl;
                    // for (const auto& token : tokens) {
                    //     cout << token << " ";
                    // }
                    // cout << endl;

                    // A is at 10606,13707
                    if (tokens[2] == "at") {
                        handle_is_at(tokens);
                        resolved = true;
                    }

                    // D is between E and B
                    else if (tokens[2] == "between") {
                        if (coords.count(tokens[3]) && coords.count(tokens[5])) {
                            handle_is_between(tokens);
                            resolved = true;
                        } else {
                            if (! coords.count(tokens[3])) {
                                to_resolve.push(tokens[3]);
                            }
                            if (! coords.count(tokens[5])) {
                                to_resolve.push(tokens[5]);
                            }
                        }
                    }

                    // C is -91,+60 from D
                    else {
                        if (coords.count(tokens[4])) {
                            handle_is_from(tokens);
                            resolved = true;
                        } else {
                            to_resolve.push(tokens[4]);
                        }
                    }

                    // Only need to resolve one 
                    if (resolved) {
                        break;
                    }
                }

                // If not resolved yet, resolve this location AFTER its deps
                if (! resolved) {
                    to_resolve.push(location);
                }
            }
            return coords[target].to_string();
        }

    private:
        unordered_map<string, vector<vector<string>>> location_instructions;
        unordered_map<string, Point> coords;
};


string solution1() {
    Instructions i;
    i.read_instructions();
    return i.resolve_deps("SHOVEL");
}

string solution2() {
    Instructions i;
    i.read_instructions();
    // JBH is between X and WMJVQ
    cout << i.resolve_deps("JBH") << endl;
    cout << i.resolve_deps("WMJVQ") << endl;
    return "";
}

int main() {
    // cout << solution1() << endl;
    cout << solution2() << endl;
    return 0;
}
