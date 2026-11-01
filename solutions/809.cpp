#include <bits/stdc++.h>
using namespace std;

struct Node {
    int mn, mx;
    int id;
};

bool cmp(const Node& a, const Node& b) {
    return a.mn < b.mn;
}

bool cmpMn(const Node& p, int val) {
    return p.mn < val;
}

void solve() {
    int n;
    cin >> n;
    vector<Node> a(n);

    for (int i = 0; i < n; ++i) {
        int h, w;
        cin >> h >> w;
        a[i].mn = min(h, w);
        a[i].mx = max(h, w);
        a[i].id = i;
    }

    sort(a.begin(), a.end(), cmp);

    vector<int> pref_min(n), pref_id(n);
    pref_min[0] = a[0].mx;
    pref_id[0] = a[0].id;
    for (int i = 1; i < n; ++i) {
        if (a[i].mx < pref_min[i - 1]) {
            pref_min[i] = a[i].mx;
            pref_id[i] = a[i].id;
        } else {
            pref_min[i] = pref_min[i - 1];
            pref_id[i] = pref_id[i - 1];
        }
    }

    vector<int> ans(n, -1);

    for (int i = 0; i < n; ++i) {
        int pos = lower_bound(a.begin(), a.end(), a[i].mn, cmpMn) - a.begin();

        if (pos > 0 && pref_min[pos - 1] < a[i].mx) {
            ans[a[i].id] = pref_id[pos - 1] + 1;
        }
    }

    for (int i = 0; i < n; ++i) {
        cout << ans[i] << (i + 1 == n ? '\n' : ' ');
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
