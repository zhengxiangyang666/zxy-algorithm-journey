#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    string s;
    cin >> s;
    int n = (int)s.size();
    int cntl = 0, cntr = 0;
    for (char c : s) {
        if (c == '(') ++cntl;
        else if (c == ')') ++cntr;
    }
    int needl = n / 2 - cntl;
    int needr = n / 2 - cntr;

    if (needl == 0 || needr == 0) {
        cout << "YES" << endl;
        return;
    }

    vector<int> a(n, 0);
    for (int i = 0; i < n; ++i) {
        if (s[i] == '(') a[i] = 1;
        else if (s[i] == ')') a[i] = -1;
    }

    int used = 0;
    for (int i = 0; i < n; ++i) {
        if (s[i] == '?' && used < needl) {
            a[i] = 1;
            ++used;
        } else if (s[i] == '?') {
            a[i] = -1;
        }
    }

    int sum = 0;
    bool ok = true;
    for (int i = 0; i < n; ++i) {
        sum += a[i];
        if (sum < 0) { ok = false; break; }
    }
    if (!ok) {
        cout << "NO" << endl;
        return;
    }

    int last_left = -1, first_right = -1;
    for (int i = 0; i < n; ++i) {
        if (s[i] == '?' && a[i] == 1) last_left = i;
    }
    for (int i = 0; i < n; ++i) {
        if (s[i] == '?' && a[i] == -1) {
            first_right = i;
            break;
        }
    }

    if (last_left != -1 && first_right != -1) {
        swap(a[last_left], a[first_right]);
        sum = 0;
        bool ok2 = true;
        for (int i = 0; i < n; ++i) {
            sum += a[i];
            if (sum < 0) { ok2 = false; break; }
        }
        if (ok2 && sum == 0) {
            cout << "NO" << endl;
            return;
        }
    }
    cout << "YES" << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
