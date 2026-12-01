
#include <iostream>
#include <unordered_map>
// utility for pair
#include <utility>
#include <vector>

using namespace std;

bool byValueDesc(const pair<int, int>& a, const pair<int, int>& b) {
    return a.second > b.second;
}

int solution1() {
    unordered_map<int, int> ids;
    int id;

    while (cin >> id) {
        // ids[id] sets the value to 0 implicitly
        ids[id] = ids[id] + 1;
    }

    vector<pair<int, int>> ids_sorted;
    ids_sorted.assign(ids.begin(), ids.end());
    sort(ids_sorted.begin(), ids_sorted.end(), byValueDesc);

    return ids_sorted[0].first * ids_sorted[1].first * ids_sorted[2].first;
}

int solution2() {
    return 0;
}

int main() {
    cout << solution1() << endl;
    // cout << solution2() << endl;
    return 0;
}
