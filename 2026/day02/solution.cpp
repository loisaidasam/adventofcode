
#include <iostream>
#include <string>

using namespace std;


class WaypointRobot {
public:
    void instruction(char input) {
        for (int i = 0; i < NUM_STATES; i++) {
            state_++;
            distance_++;
            if (state_ >= NUM_STATES) {
                state_ = 0;
            }
            if (STATES[state_] == input) {
                return;
            }
        }
        return;
    }

    int distance_traveled(string input) {
        for (char c : input) {
            instruction(c);
        }
        return distance_;
    }

private:
    const string STATES = "roygbv";
    const int NUM_STATES = (int)STATES.size();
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
    return 0;
}

int main() {
    cout << solution1() << endl;
    // cout << solution2() << endl;
    return 0;
}
