#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    string s;
    cin >> n >> s;
    if (n % 2 == 1) {
        cout << -1 << endl;
        return;
    }
    int tot[26] = {0};
    for (char c : s) tot[c - 'a']++;
    for (int i = 0; i < 26; i++) {
        if (tot[i] > n / 2) {
            cout << -1 << endl;
            return;
        }
    }
    int same[26] = {0};
    int cur = 0;
    for (int i = 0; i < n / 2; i++) {
        if (s[i] == s[n - 1 - i]) {
            same[s[i] - 'a']++;
            cur++;
        }
    }
    int maxx = 0;
    for (int i = 0; i < 26; i++) maxx = max(maxx, same[i]);
    int ans = max(maxx, (cur + 1) / 2);
    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
