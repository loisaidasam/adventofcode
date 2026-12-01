
#include <iostream>
#include <unordered_map>
// utility for pair
#include <utility>
#include <vector>

using namespace std;

bool byValueAsc(const pair<int, int>& a, const pair<int, int>& b) {
    return a.second < b.second;
}

bool byValueDesc(const pair<int, int>& a, const pair<int, int>& b) {
    return a.second > b.second;
}

vector<pair<int, int>> get_ids_sorted(bool desc) {
    unordered_map<int, int> ids;
    int id;

    while (cin >> id) {
        // ids[id] sets the value to 0 implicitly
        ids[id] = ids[id] + 1;
    }

    vector<pair<int, int>> ids_sorted;
    ids_sorted.assign(ids.begin(), ids.end());
    if (desc) {
        sort(ids_sorted.begin(), ids_sorted.end(), byValueDesc);
    } else {
        sort(ids_sorted.begin(), ids_sorted.end(), byValueAsc);
    }
    return ids_sorted;
}

int solution1() {
    vector<pair<int, int>> ids_sorted = get_ids_sorted(true);
    return ids_sorted[0].first * ids_sorted[1].first * ids_sorted[2].first;
}

int solution2() {
    vector<pair<int, int>> ids_sorted = get_ids_sorted(false);
    return ids_sorted[0].first * ids_sorted[1].first * ids_sorted[2].first;
}

int main() {
    // cout << solution1() << endl;
    cout << solution2() << endl;
    return 0;
}
