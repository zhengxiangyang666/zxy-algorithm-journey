#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

struct Edge {
    int w, id;
};

bool cmp(const Edge& a, const Edge& b) {
    return a.w < b.w;
}

int query(const string& s) {
    cout << "? " << s << endl;
    int x;
    cin >> x;
    return x;
}

void solve() {
    int n, m;
    cin >> n >> m;

    string s(m, '0');
    vector<Edge> e(m + 1);

    for (int i = 1; i <= m; ++i) {
        s[i - 1] = '1';
        e[i].w = query(s);
        e[i].id = i;
        s[i - 1] = '0';
    }

    sort(e.begin() + 1, e.end(), cmp);

    int ans = 0;
    int sum = 0;
    for (int i = 1; i <= m; ++i) {
        s[e[i].id - 1] = '1';
        int cur = query(s);
        if (cur == sum + e[i].w) {
            sum = cur;
            ans += e[i].w;
        } else {
            s[e[i].id - 1] = '0';
        }
    }

    cout << "! " << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
