#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
vector<string> v = {"BG", "BR", "GR", "GY", "RY", "BY"};
string rs(const string& s) {
    if (s == "BG") return "RY";
    if (s == "BR") return "GY";
    if (s == "GR") return "BY";
    if (s == "RY") return "BG";
    if (s == "GY") return "BR";
    return "GR";
}
void solve() {
    int n, q;
    cin >> n >> q;
    vector<string> s(n + 1);
    vector<int> a(n + 1, 0), b(n + 1, 1000000);
    for (int i = 1; i <= n; ++i) cin >> s[i];
    unordered_map<string, int> mp;
    for (int i = 1; i <= n; ++i) {
        for (const string& y : v) {
            if (y != rs(s[i]) && s[i] != y) {
                a[i] = max(a[i], mp[y]);
            }
        }
        mp[s[i]] = i;
    }
    mp.clear();
    for (int i = n; i >= 1; --i) {
        for (const string& y : v) {
            if (y != rs(s[i]) && s[i] != y) {
                int pos = mp.count(y) ? mp[y] : 1000000;
                b[i] = min(b[i], pos);
            }
        }
        mp[s[i]] = i;
    }
    while (q--) {
        int l, r;
        cin >> l >> r;
        if (l > r) swap(l, r);

        if (s[r] != rs(s[l])) {
            cout << r - l << endl;
            continue;
        }

        int ans = INT_MAX;

        if (a[l] != 0) ans = min(ans, abs(l - a[l]) + abs(r - a[l]));
        if (b[r] != 1000000) ans = min(ans, abs(l - b[r]) + abs(r - b[r]));
        if (a[r] != 0) ans = min(ans, abs(l - a[r]) + abs(r - a[r]));
        if (b[l] != 1000000) ans = min(ans, abs(l - b[l]) + abs(r - b[l]));

        cout << (ans == INT_MAX ? -1 : ans) << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
