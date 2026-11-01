#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 20005;
const int MAXT = MAXN * 20;
const int INF = 10000001;

int n, m;
int arrPosVal[MAXN][2];

int root[MAXN];
int lc[MAXT], rc[MAXT];
int pre[MAXT], suf[MAXT], sum[MAXT];
int cnt;

int ques[4];

bool cmpPosVal(const int a[], const int b[]) {
    return a[1] < b[1];
}

void up(int i) {
    int L = lc[i], R = rc[i];
    pre[i] = max(pre[L], sum[L] + pre[R]);
    suf[i] = max(suf[R], suf[L] + sum[R]);
    sum[i] = sum[L] + sum[R];
}

int build(int L, int R) {
    int rt = ++cnt;
    if (L == R) {
        pre[rt] = suf[rt] = sum[rt] = 1;
    } else {
        int mid = (L + R) >> 1;
        lc[rt] = build(L, mid);
        rc[rt] = build(mid + 1, R);
        up(rt);
    }
    return rt;
}

int update(int pos, int l, int r, int rt) {
    int cur = ++cnt;
    lc[cur] = lc[rt];
    rc[cur] = rc[rt];
    pre[cur] = pre[rt];
    suf[cur] = suf[rt];
    sum[cur] = sum[rt];
    if (l == r) {
        pre[cur] = suf[cur] = sum[cur] = -1;
    } else {
        int mid = (l + r) >> 1;
        if (pos <= mid) {
            lc[cur] = update(pos, l, mid, lc[rt]);
        } else {
            rc[cur] = update(pos, mid + 1, r, rc[rt]);
        }
        up(cur);
    }
    return cur;
}

int querySum(int ql, int qr, int l, int r, int rt) {
    if (ql <= l && r <= qr) return sum[rt];
    int mid = (l + r) >> 1;
    int res = 0;
    if (ql <= mid) res += querySum(ql, qr, l, mid, lc[rt]);
    if (qr > mid) res += querySum(ql, qr, mid + 1, r, rc[rt]);
    return res;
}

int queryPre(int ql, int qr, int l, int r, int rt) {
    if (ql <= l && r <= qr) return pre[rt];
    int mid = (l + r) >> 1;
    if (qr <= mid) return queryPre(ql, qr, l, mid, lc[rt]);
    if (ql > mid) return queryPre(ql, qr, mid + 1, r, rc[rt]);
    int leftPre = queryPre(ql, qr, l, mid, lc[rt]);
    int leftSum = querySum(ql, qr, l, mid, lc[rt]);
    int rightPre = queryPre(ql, qr, mid + 1, r, rc[rt]);
    return max(leftPre, leftSum + rightPre);
}

int querySuf(int ql, int qr, int l, int r, int rt) {
    if (ql <= l && r <= qr) return suf[rt];
    int mid = (l + r) >> 1;
    if (qr <= mid) return querySuf(ql, qr, l, mid, lc[rt]);
    if (ql > mid) return querySuf(ql, qr, mid + 1, r, rc[rt]);
    int rightSuf = querySuf(ql, qr, mid + 1, r, rc[rt]);
    int rightSum = querySum(ql, qr, mid + 1, r, rc[rt]);
    int leftSuf = querySuf(ql, qr, l, mid, lc[rt]);
    return max(rightSuf, leftSuf + rightSum);
}

void prepare() {
    sort(arrPosVal + 1, arrPosVal + n + 1, cmpPosVal);
    cnt = 0;
    root[1] = build(1, n);
    for (int i = 2; i <= n; i++) {
        root[i] = update(arrPosVal[i - 1][0], 1, n, root[i - 1]);
    }
}

bool check(int a, int b, int c, int d, int v) {
    int leftSuf = querySuf(a, b, 1, n, root[v]);
    int midSum = 0;
    if (b + 1 <= c - 1) {
        midSum = querySum(b + 1, c - 1, 1, n, root[v]);
    }
    int rightPre = queryPre(c, d, 1, n, root[v]);
    return leftSuf + midSum + rightPre >= 0;
}

int compute(int a, int b, int c, int d) {
    int l = 1, r = n, mid, ans = 0;
    while (l <= r) {
        mid = (l + r) >> 1;
        if (check(a, b, c, d, mid)) {
            ans = arrPosVal[mid][1];
            l = mid + 1;
        } else {
            r = mid - 1;
        }
    }
    return ans;
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++) {
        arrPosVal[i][0] = i;
        cin >> arrPosVal[i][1];
    }
    prepare();
    cin >> m;
    int lastAns = 0;
    while (m--) {
        for (int i = 0; i < 4; i++) {
            cin >> ques[i];
            ques[i] = (ques[i] + lastAns) % n + 1;
        }
        sort(ques, ques + 4);
        lastAns = compute(ques[0], ques[1], ques[2], ques[3]);
        cout << lastAns << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
