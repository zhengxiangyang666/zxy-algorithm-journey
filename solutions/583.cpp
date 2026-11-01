#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

string XOR(string s1, string s2) {
    int n = s1.size();
    string s = "";
    for (int i = 0; i < n; i++) {
        if (s1[i] != s2[i]) s += '1';
        else s += '0';
    }
    return s;
}

i64 get_val(string s) {
    int n = s.size();
    int cnt = 0;
    for (int i = 0; i < n; i++) {
        if (s[i] == '0') cnt++;
    }
    return 1LL * cnt * (n - cnt);
}

void solve() {
    int n, k;
    cin >> n >> k;
    string s1, s2;
    cin >> s1 >> s2;

    i64 two_k = 1LL << k;
    i64 u1, u2;
    if (k % 2 == 1) {
        u1 = (two_k + 1) / 3;
        u2 = (two_k + 1) / 3;
    } else {
        u1 = (two_k - 1) / 3;
        u2 = (two_k + 2) / 3;
    }

    string s = XOR(s1, s2);
    i64 ans = get_val(s1) * u2 + get_val(s2) * u2 + get_val(s) * u1;
    cout << ans << '\n';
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
