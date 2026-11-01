#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;

int n;
int l[MAXN], r[MAXN], lmx[MAXN], rmn[MAXN];
pair<int, int> z[MAXN], p[MAXN];
map<pair<int, int>, int> mp;

bool cmp1(const pair<int, int>& a, const pair<int, int>& b) {
    if (a.first != b.first) return a.first < b.first;
    return a.second > b.second;
}

bool cmp2(const pair<int, int>& a, const pair<int, int>& b) {
    if (a.first != b.first) return a.first > b.first;
    return a.second < b.second;
}

void solve() {
    cin >> n;
    mp.clear();
    for (int i = 1; i <= n; ++i) {
        cin >> z[i].first >> z[i].second;
        l[i] = z[i].first;
        r[i] = z[i].second;
        p[i] = {z[i].second, z[i].first};
        mp[z[i]] = i;
        mp[p[i]] = i;
        lmx[i] = rmn[i] = 0;
    }

    sort(z + 1, z + n + 1, cmp1);
    sort(p + 1, p + n + 1, cmp2);

    set<int> s;
    for (int i = 1; i <= n; ++i) {
        auto it = s.lower_bound(z[i].second);
        if (it != s.end()) rmn[mp[z[i]]] = *it;
        s.insert(z[i].second);
    }

    set<int, greater<int>> s1;
    for (int i = 1; i <= n; ++i) {
        auto it = s1.lower_bound(p[i].second);
        if (it != s1.end()) lmx[mp[p[i]]] = *it;
        s1.insert(p[i].second);
    }

    for (int i = 1; i <= n; ++i) {
        if (lmx[i] > l[i] || rmn[i] < r[i]) {
            cout << 0 << endl;
        } else {
            cout << rmn[i] - r[i] + l[i] - lmx[i] << endl;
        }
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
