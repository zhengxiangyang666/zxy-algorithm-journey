#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;

    map<int, int> freq;
    i64 s = 0, sum = 0;

    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        if (x & 1) {
            freq[x]++;
            s += x - 1;
        } else {
            s += x;
        }
        sum += x;
    }

    i64 A = s / 2;
    vector<int> b;
    for (auto &p : freq) {
        b.push_back(p.second);
    }

    sort(b.begin(), b.end(), greater<int>());  
    for (int i = 0; i < (int)b.size(); i += 2) {
        A += b[i];
    }

    cout << A << ' ' << sum - A << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        solve();
    }

    return 0;
}
