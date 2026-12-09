
#include <cmath>
#include <iostream>
#include <string>
#include <unordered_set>

using namespace std;

/**
 * Test: [9] [*9] [/2] [1->9] [oct] [bksp]
 * Real: [/2] [*8] [3] [oct] [1->9] [4] [bksp] [0->9] [*6]
 */

class FancyMicrowave {
public:
    // Test machine
    // static const int NUM_BUTTONS = 6;
    static const int NUM_BUTTONS = 9;

    FancyMicrowave() = default;

    FancyMicrowave(long long value_) {
        value = value_;
    }

    FancyMicrowave clone() {
        return FancyMicrowave(value);
    }

    /**
     * https://en.wikipedia.org/wiki/Octal
     */
    // long long to_octal(long long value_) {
    //     long long result = 0;
    //     long long power = 0;
    //     string s = to_string(value_);
    //     for (int i = s.size()-1; i >= 0; i--) {
    //         // the ASCII code for the int
    //         long long value_place = s[i];
    //         // converted to the actual value
    //         value_place -= '0';
    //         result += pow(value_place, power);
    //         power++;
    //     }
    //     return result;
    // }

    // Try 2
    long long to_octal(long long value_) {
        if (! value_) {
            return 0;
        }
        string s = "";
        while (value_) {
            s = to_string(value_ % 8) + s;
            value_ /= 8;
        }
        return stoll(s);
    }

    // Test machine
    // long long press_button(int button_id) {
    //     string s;
    //     switch (button_id) {
    //         case 0:
    //             cout << "[9] ";
    //             if (value == 0) {
    //                 value = 9;
    //             } else {
    //                 s = to_string(value);
    //                 s += '9';
    //                 value = stoll(s);
    //             }
    //             break;
    //         case 1:
    //             cout << "[*9] ";
    //             value *= 9;
    //             break;
    //         case 2:
    //             cout << "[/2] ";
    //             value /= 2;
    //             break;
    //         case 3:
    //             cout << "[1->9] ";
    //             s = to_string(value);
    //             replace(s.begin(), s.end(), '1', '9');
    //             value = stoll(s);
    //             break;
    //         case 4:
    //             cout << "[oct] ";
    //             value = to_octal(value);
    //             break;
    //         case 5:
    //             cout << "[bksp] ";
    //             s = to_string(value);
    //             if (s.size() == 1) {
    //                 value = 0;
    //             } else {
    //                 s = s.substr(0, s.size() - 1);
    //                 value = stoll(s);
    //             }
    //             break;
    //     }
    //     return value;
    // }

    long long press_button(int button_id) {
        string s;
        switch (button_id) {
            case 0:
                // cout << "[/2] ";
                value /= 2;
                break;
            case 1:
                // cout << "[*8] ";
                value *= 8;
                break;
            case 2:
                // cout << "[3] ";
                if (value == 0) {
                    value = 3;
                } else {
                    s = to_string(value);
                    s += '3';
                    value = stoll(s);
                }
                break;
            case 3:
                // cout << "[oct] ";
                value = to_octal(value);
                break;
            case 4:
                // cout << "[1->9] ";
                s = to_string(value);
                replace(s.begin(), s.end(), '1', '9');
                value = stoll(s);
                break;
            case 5:
                // cout << "[4] ";
                if (value == 0) {
                    value = 4;
                } else {
                    s = to_string(value);
                    s += '4';
                    value = stoll(s);
                }
                break;
            case 6:
                // cout << "[bksp] ";
                s = to_string(value);
                if (s.size() == 1) {
                    value = 0;
                } else {
                    s = s.substr(0, s.size() - 1);
                    value = stoll(s);
                }
                break;
            case 7:
                // cout << "[0->9] ";
                s = to_string(value);
                replace(s.begin(), s.end(), '0', '9');
                value = stoll(s);
                break;
            case 8:
                // cout << "[*6] ";
                value *= 6;
                break;
        }
        return value;
    }

    static long long sum_three_button_presses() {
        unordered_set<long long> values;
        for (int i = 0; i < NUM_BUTTONS; i++) {
            for (int j = 0; j < NUM_BUTTONS; j++) {
                for (int k = 0; k < NUM_BUTTONS; k++) {
                    FancyMicrowave fm;
                    long long value;
                    value = fm.press_button(i);
                    // cout << value << endl;
                    value = fm.press_button(j);
                    // cout << value << endl;
                    value = fm.press_button(k);
                    // cout << value << endl << endl;
                    values.insert(value);
                }
            }
        }
        long long total = 0;
        for (long long value : values) {
            total += value;
        }
        return total;
    }

private:
    long long value = 0;
};

int solution1() {
    return FancyMicrowave::sum_three_button_presses();
}

int solution2() {
    return 0;
}

int main() {
    cout << solution1() << endl;
    // cout << solution2() << endl;
    return 0;
}
