
#include <iostream>
#include <string>

using namespace std;

class Password {
    public:
        void step() {
            string extension = seed.substr(N, N+1);
            reverse(extension.begin(), extension.end());
            seed += extension;
            // cout << seed << endl;
            N++;
        }

        bool good() {
            return (long long) seed.size() >= password_start-1 + password_length;
        }

        string password() {
            return seed.substr(password_start-1, password_length);
        }

        void part2_tweak() {
            password_start += 100000000000000;
        }

    private:
        long long N = 0;

        // // Test input
        string seed = "abcde";
        long long password_start = 60;
        long long password_length = 8;

        // Real input
        // string seed = "tqwjdmvk";
        // long long password_start = 1622;
        // long long password_length = 16;
};

string solution1() {
    Password p;
    while (! p.good()) {
        p.step();
    }
    return p.password();
}

string solution2() {
    Password p;
    p.part2_tweak();
    while (! p.good()) {
        p.step();
    }
    return p.password();
}

int main() {
    // cout << solution1() << endl;
    cout << solution2() << endl;
    return 0;
}
