
#include <iostream>
#include <string>

using namespace std;


class WaypointRobot {
public:
    // Whoa this is cool!!!
    WaypointRobot() = default;

    WaypointRobot(int state, int distance) {
        state_ = state;
        distance_ = distance;
    }

    WaypointRobot clone() {
        return WaypointRobot(state_, distance_);
    }

    int instruction(char input) {
        int distance_instruction = 0;
        for (int i = 0; i < NUM_STATES; i++) {
            state_++;
            distance_++;
            distance_instruction++;
            if (state_ >= NUM_STATES) {
                state_ = 0;
            }
            if (STATES[state_] == input) {
                return distance_instruction;
            }
        }
        cerr << "!! Didn't find instruction" << endl;
        return distance_instruction;
    }

    int distance_traveled(string input) {
        for (char c : input) {
            instruction(c);
        }
        return distance_;
    }

    int distance_traveled_greedy(string input) {
        while (input.size()) {
            char char_max;
            int distance_max = 0;
            int pos_max = -1;
            for (int i = 0; i < (int)input.size(); i++) {
                WaypointRobot robot_potential = clone();
                char c = input[i];
                int distance = robot_potential.instruction(c);
                if (distance > distance_max) {
                    char_max = c;
                    distance_max = distance;
                    pos_max = i;
                }
            }
            // cout << char_max;
            instruction(char_max);
            input.erase(pos_max, 1);
        }
        return distance_;
    }

private:
    inline static const string STATES = "roygbv";
    inline static const int NUM_STATES = (int)STATES.size();
    int state_ = 0;
    int distance_ = 0;
};

int solution1() {
    WaypointRobot robot;
    string input;
    cin >> input;
    return robot.distance_traveled(input);
}

int solution2() {
    WaypointRobot robot;
    string input;
    cin >> input;
    return robot.distance_traveled_greedy(input);
}

int main() {
    // cout << solution1() << endl;
    cout << solution2() << endl;
    return 0;
}
