#include <bits/stdc++.h>
using namespace std;
const int MAXN = 300005;
const int INF = 1e9;

int segMax[MAXN << 2], posMax[MAXN << 2];
int segMin[MAXN << 2], posMin[MAXN << 2];

void upMax(int i) {
    if (segMax[i << 1] >= segMax[i << 1 | 1]) {
        segMax[i] = segMax[i << 1];
        posMax[i] = posMax[i << 1];
    }
    else {
        segMax[i] = segMax[i << 1 | 1];
        posMax[i] = posMax[i << 1 | 1];
    }
}
void upMin(int i) {
    if (segMin[i << 1] <= segMin[i << 1 | 1]) {
        segMin[i] = segMin[i << 1];
        posMin[i] = posMin[i << 1];
    }
    else {
        segMin[i] = segMin[i << 1 | 1];
        posMin[i] = posMin[i << 1 | 1];
    }
}

// 一个 build 同时构建最大值和最小值
void build(int l, int r, int i, vector<int>& a) {
    if (l == r) {
        segMax[i] = a[l]; posMax[i] = l;
        segMin[i] = a[l]; posMin[i] = l;
        return;
    }
    int mid = (l + r) >> 1;
    build(l, mid, i << 1, a);
    build(mid + 1, r, i << 1 | 1, a);
    upMax(i);
    upMin(i);
}

void updateMax(int p, int val, int l, int r, int i) {
    if (l == r) { segMax[i] = val; return; }
    int mid = (l + r) >> 1;
    if (p <= mid) updateMax(p, val, l, mid, i << 1);
    else updateMax(p, val, mid + 1, r, i << 1 | 1);
    upMax(i);
}
void updateMin(int p, int val, int l, int r, int i) {
    if (l == r) { segMin[i] = val; return; }
    int mid = (l + r) >> 1;
    if (p <= mid) updateMin(p, val, l, mid, i << 1);
    else updateMin(p, val, mid + 1, r, i << 1 | 1);
    upMin(i);
}

pair<int, int> queryMax(int ql, int qr, int l, int r, int i) {
    if (ql <= l && r <= qr) return { segMax[i], posMax[i] };
    int mid = (l + r) >> 1;
    pair<int, int> res = { -INF, 0 };
    if (ql <= mid) res = max(res, queryMax(ql, qr, l, mid, i << 1));
    if (qr > mid) res = max(res, queryMax(ql, qr, mid + 1, r, i << 1 | 1));
    return res;
}
pair<int, int> queryMin(int ql, int qr, int l, int r, int i) {
    if (ql <= l && r <= qr) return { segMin[i], posMin[i] };
    int mid = (l + r) >> 1;
    pair<int, int> res = { INF, 0 };
    if (ql <= mid) res = min(res, queryMin(ql, qr, l, mid, i << 1));
    if (qr > mid) res = min(res, queryMin(ql, qr, mid + 1, r, i << 1 | 1));
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n + 1);
        vector<vector<int>> pos(n + 1);
        vector<int> last(n + 1, 0);
        set<int> all;

        for (int i = 1; i <= n; i++) {
            cin >> a[i];
            all.insert(a[i]);
            pos[a[i]].push_back(i);
            last[a[i]] = i;
        }

        // 一次 build 构建两棵线段树
        build(1, n, 1, a);

        set<int> s;
        for (int x : all) s.insert(last[x]);

        int sz = all.size();
        vector<int> ans;
        int cur = 0;

        for (int step = 1; step <= sz; step++) {
            int r = *s.begin();
            auto qmax = queryMax(cur + 1, r, 1, n, 1);
            auto qmin = queryMin(cur + 1, r, 1, n, 1);

            int choose;
            if (step & 1) choose = qmax.second;
            else choose = qmin.second;

            int val = a[choose];
            ans.push_back(choose);
            cur = choose;

            s.erase(last[val]);
            for (int p : pos[val]) {
                updateMax(p, -INF, 1, n, 1);
                updateMin(p, INF, 1, n, 1);
            }
        }

        cout << sz << '\n';
        for (int p : ans) cout << a[p] << ' ';
        cout << '\n';
    }
    return 0;
}
