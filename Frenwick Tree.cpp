#include <bits/stdc++.h>
using namespace std;

const int MAXV = 100000; // value limit
int bit[MAXV+1];

void update(int idx, int delta) {
    while (idx <= MAXV) {
        bit[idx] += delta;
        idx += (idx & -idx);
    }
}

int sum(int idx) {
    int res = 0;
    while (idx > 0) {
        res += bit[idx];
        idx -= (idx & -idx);
    }
    return res;
}

int main() {
    vector<int> arr = {5, 1, 2, 5, 3};

    for (int x : arr) update(x, 1); // frequency add

    cout << "Count <= 3: " << sum(3) << "\n"; // কতগুলো ≤ 3
    cout << "Count <= 5: " << sum(5) << "\n"; // কতগুলো ≤ 5
}
