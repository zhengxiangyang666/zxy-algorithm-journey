#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

struct Node {
    int a, b;
};

int getLen(int x) {
    int res = 0;
    while (x) {
        ++res;
        x /= 10;
    }
    return res;
}

void solve() {
    int n;
    cin >> n;
    int len = getLen(n);
    string s = to_string(n);
    vector<Node> ans;

    string now;
    for (int a = 1; a <= 10000; ++a) {
        now += s;
        for (int b = max(len * a - 6, 1); b < len * a; ++b) {
            string cur = now.substr(0, len * a - b);
            if (to_string(1LL * a * n - b) == cur) {
                ans.push_back({a, b});
            }
        }
    }

    cout << ans.size() << endl;
    for (auto &p : ans) {
        cout << p.a << ' ' << p.b << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}
