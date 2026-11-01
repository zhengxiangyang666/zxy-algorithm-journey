#include <iostream>
#include<unordered_map>
#include<vector>
#include<climits>
#include<algorithm>
using namespace std;
using ll = long long;
void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    unordered_map<ll, pair<int, ll>> mp;
    for (int x : a) {
        ll cur = x;
        int steps = 0;
        while (cur != 1) {
            mp[cur].first++;
            mp[cur].second += steps;
            if (cur % 2 == 1) cur = cur + 1;
            else cur = cur / 2;
            steps++;
        }
        mp[1].first++;
        mp[1].second += steps;
        if (x == 1) {
            mp[2].first++;
            mp[2].second += 1;
        }
    };
    ll ans = 1e9;
    for (auto& [val, p] : mp) {
        if (p.first == n) {
            ans = min(ans, p.second);
        }
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
