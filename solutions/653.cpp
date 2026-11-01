#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<int> p1(n), p2(n), pos1(n + 1), pos2(n + 1);
    for (int i = 0; i < n; i++) {
        cin >> p1[i];
        pos1[p1[i]] = i;
    }
    for (int i = 0; i < n; i++) {
        cin >> p2[i];
        pos2[p2[i]] = i;
    }

    int l = min(pos1[1], pos2[1]);
    int r = max(pos1[1], pos2[1]);
    int rlen = n - 1 - r;
    int llen = l;
    i64 ans = 1LL * l * (l + 1) / 2;
    ans += 1LL * (r - l - 1) * (r - l) / 2;
    ans += 1LL * (n - 1 - r) * (n - r) / 2;

    for (int mex = 2; mex <= n; mex++) {
        int curl = min(pos1[mex], pos2[mex]);
        int curr = max(pos1[mex], pos2[mex]);

        if (curr < l) {
            ans += 1LL * (l - curr) * (n - r);
            l = curl;
        } else if (curl > r) {
            ans += 1LL * (curl - r) * (l + 1);
            r = curr;
        } else if (curl < l && curr > r) {
            ans += 1LL * (l - curl) * (curr - r);
            l = curl;
            r = curr;
        } else {
            l = min(l, curl);
            r = max(r, curr);
        }
    }

    ans += 1;
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
