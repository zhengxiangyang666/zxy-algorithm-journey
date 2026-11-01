#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
const int MAX_BIT = 30;
const int MAX_NODE = MAXN * 31 + 5;

int ch[MAX_NODE][2], mxPos[MAX_NODE], tot;

void insert(int x, int pos) {
    int p = 0;
    mxPos[p] = max(mxPos[p], pos);
    for (int i = MAX_BIT; i >= 0; --i) {
        int bit = (x >> i) & 1;
        if (!ch[p][bit]) ch[p][bit] = ++tot;
        p = ch[p][bit];
        mxPos[p] = max(mxPos[p], pos);
    }
}

int query(int x, int k) {
    int p = 0, res = -1;
    for (int i = MAX_BIT; i >= 0; --i) {
        int xb = (x >> i) & 1;
        int kb = (k >> i) & 1;
        if (kb == 1) {
            int nxt = ch[p][xb ^ 1];
            if (!nxt) return res;
            p = nxt;
        } else {
            int other = ch[p][xb ^ 1];
            if (other) res = max(res, mxPos[other]);
            int same = ch[p][xb];
            if (!same) return res;
            p = same;
        }
    }
    res = max(res, mxPos[p]);
    return res;
}

void solve() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    if (k == 0) {
        cout << 1 << endl;
        return;
    }

    tot = 0;
    memset(ch, 0, sizeof(ch));
    memset(mxPos, -1, sizeof(mxPos));

    int ans = INT_MAX;
    insert(a[1], 1);
    for (int j = 2; j <= n; ++j) {
        int i = query(a[j], k);
        if (i != -1) {
            ans = min(ans, j - i + 1);
        }
        insert(a[j], j);
    }

    cout << (ans == INT_MAX ? -1 : ans) << endl;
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
