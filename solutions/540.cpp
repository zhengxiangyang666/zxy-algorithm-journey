#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
void solve() {
    int n;
    i64 k;
    cin >> n >> k;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    vector<int> cnt;
    for (int i = 0; i < n; ) {
        int j = i;
        while (j < n && a[j] == a[i]) ++j;
        cnt.push_back(j - i);
        i = j;
    }
    sort(cnt.begin(), cnt.end(), greater<int>());
    vector<pair<int, int>> groups;
    for (int i = 0; i < (int)cnt.size(); ) {
        int j = i;
        while (j < (int)cnt.size() && cnt[j] == cnt[i]) ++j;
        groups.push_back({cnt[i], j - i});
        i = j;
    }
    i64 ans = 0, sum = 0, m = 0;
    for (int i = 0; i < (int)groups.size(); ++i) {
        int f = groups[i].first;
        int c = groups[i].second;
        sum += 1LL * f * c;
        m += c;
        i64 remain = k - sum;
        if (remain % m != 0) continue;
        i64 times = remain / m;
        if (times + f < 1) continue;
        ans++;
    }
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
