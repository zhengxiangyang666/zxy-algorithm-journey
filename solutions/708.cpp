#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;

int n, m;
vector<int> a, stk, cnt;
int arr[MAXN];

int lowbit(int x) {
    return x & -x;
}

void change(int x, int d) {
    while (x < MAXN) {
        arr[x] = max(arr[x], d);
        x += lowbit(x);
    }
}

int query(int x) {
    int ret = 0;
    while (x > 0) {
        ret = max(ret, arr[x]);
        x -= lowbit(x);
    }
    return ret;
}

void clearAll() {
    for (int i = 0; i < MAXN; ++i) arr[i] = 0;
}

struct Node {
    int l, r, w;
};

bool cmp(const Node& a, const Node& b) {
    if (a.l != b.l) return a.l < b.l;
    return a.r < b.r;
}

void solve() {
    cin >> n;
    vector<Node> b;
    b.reserve(MAXN);

    clearAll();

    for (int i = 1; i <= n; ++i) {
        cin >> m;
        a.assign(m + 1, 0);
        stk.assign(m + 1, 0);
        cnt.assign(m + 1, 0);

        int maxn = 0;
        for (int j = 1; j <= m; ++j) {
            cin >> a[j];
            maxn = max(maxn, a[j]);
        }

        int top = 0;
        for (int j = m; j >= 1; --j) {
            while (top && a[stk[top]] <= a[j]) --top;
            if (top) cnt[j] = cnt[stk[top]] + 1;
            else cnt[j] = 1;
            stk[++top] = j;
        }

        int mx = 0;
        for (int j = 1; j <= m; ++j) {
            if (a[j] > mx) {
                b.push_back({a[j], maxn, cnt[j]});
                mx = a[j];
            }
        }
    }

    sort(b.begin(), b.end(), cmp);

    int ans = 0;
    for (auto& p : b) {
        int v = query(p.l - 1) + p.w;
        ans = max(ans, v);
        change(p.r, v);
    }

    cout << ans << '\n';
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
