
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
            return (int) seed.size() >= password_start-1 + password_length;
        }

        string password() {
            return seed.substr(password_start-1, password_length);
        }

    private:
        int N = 0;

        // // Test input
        // string seed = "abcde";
        // int password_start = 60;
        // int password_length = 8;

        // Real input
        string seed = "tqwjdmvk";
        int password_start = 1622;
        int password_length = 16;
};

string solution1() {
    Password p;
    while (! p.good()) {
        p.step();
    }
    return p.password();
}

int solution2() {
    return 0;
}

int main() {
    cout << solution1() << endl;
    // cout << solution2() << endl;
    return 0;
}
