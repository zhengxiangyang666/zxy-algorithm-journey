#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

string s;
int n;

string cut(int p) {
    int la = p, lb = n - p - 1, m = max(la, lb);
    string r(m, '0');
    for (int k = 0; k < m; ++k) {
        int xa = (k < la) ? s[p - 1 - k] - '0' : 0;
        int xb = (k < lb) ? s[n - 1 - k] - '0' : 0;
        r[m - 1 - k] = char('0' + (xa ^ xb));
    }
    int st = 0;
    while (st < m && r[st] == '0') ++st;
    if (st == m) return "0";
    return r.substr(st);
}

string mx(string a, string b) {
    if (a.size() != b.size()) return a.size() > b.size() ? a : b;
    return a > b ? a : b;
}

void solve() {
    cin >> s;
    n = s.size();
    string best = "0";
    int c = 0;
    for (int i = 1; i <= n - 2 && c < 2; ++i, ++c) {
        best = mx(best, cut(i));
        if (i + 1 <= n - 1 && s[i + 1] == '1') break;
    }
    c = 0;
    for (int i = n - 2; i >= 1 && c < 2; --i, ++c) {
        best = mx(best, cut(i));
        if (i - 1 >= 0 && s[i - 1] == '1') break;
    }
    cout << best << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
