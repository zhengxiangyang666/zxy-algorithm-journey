#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    string s;
    cin >> n >> s;

    if (n % 2 == 0) {
        vector<int> cnt[2];
        cnt[0].assign(26, 0);
        cnt[1].assign(26, 0);
        for (int i = 0; i < n; ++i) {
            cnt[i & 1][s[i] - 'a']++;
        }
        int mx0 = *max_element(cnt[0].begin(), cnt[0].end());
        int mx1 = *max_element(cnt[1].begin(), cnt[1].end());
        cout << n - mx0 - mx1 << endl;
        return;
    }

    vector<vector<vector<int>>> pref(n + 1, vector<vector<int>>(2, vector<int>(26, 0)));
    for (int i = 0; i < n; ++i) {
        pref[i + 1] = pref[i];
        pref[i + 1][i & 1][s[i] - 'a']++;
    }

    vector<vector<vector<int>>> suf(n + 1, vector<vector<int>>(2, vector<int>(26, 0)));
    for (int i = n - 1; i >= 0; --i) {
        suf[i] = suf[i + 1];
        suf[i][i & 1][s[i] - 'a']++;
    }

    int ans = n;
    for (int i = 0; i < n; ++i) {
        vector<int> even(26, 0), odd(26, 0);
        for (int c = 0; c < 26; ++c) {
            even[c] = pref[i][0][c] + suf[i + 1][1][c];
            odd[c] = pref[i][1][c] + suf[i + 1][0][c];
        }
        int mx_even = *max_element(even.begin(), even.end());
        int mx_odd = *max_element(odd.begin(), odd.end());
        int need = (n - 1) - mx_even - mx_odd;
        ans = min(ans, need + 1);
    }

    cout << ans << endl;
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
