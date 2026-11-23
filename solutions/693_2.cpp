i64 query1(int x, int y) {
    int z = log2(y - x + 1);
    return max(st1[x][z], st1[y - (1 << z) + 1][z]);
}
i64 query2(int x, int y) 
    int z = log2(y - x + 1);
    return min(st2[x][z], st2[y - (1 << z) + 1][z]);
}
void build_st() {
    for (int i = 0; i <= n; ++i) {
        st1[i][0] = st2[i][0] = sum[i];
    }
    for (int j = 1; j <= nn; ++j) {
        for (int i = 0; i + (1 << (j - 1)) <= n; ++i) {
            st1[i][j] = max(st1[i][j - 1], st1[i + (1 << (j - 1))][j - 1]);
            st2[i][j] = min(st2[i][j - 1], st2[i + (1 << (j - 1))][j - 1]);
        }
    }
}
bool check() {
    for (int i = 1; i <= n; ++i) {
        i64 mx = query1(i, R[i]);
        i64 mn = query2(L[i] - 1, i - 1);
        if (mx - mn > a[i]) return false;
    }
    return true;
}

int n， a[MAXN];
int Lmax[MAXN], Rmax[MAXN], Lmin[MAXN], Rmin[MAXN];
int stk[MAXN], top;
void getMaxBound() {
    // 左边第一个 >= a[i] 的位置（弹出严格小于的，保留相等的）
    top = 0;
    for (int i = 1; i <= n; ++i) {
        while (top && a[stk[top]] < a[i]) --top;
        Lmax[i] = (top ? stk[top] : 0) + 1;
        stk[++top] = i;
    }
    // 右边第一个 > a[i] 的位置（弹出小于等于的，保留大于的）
    top = 0;
    for (int i = n; i >= 1; --i) {
        while (top && a[stk[top]] <= a[i]) --top;
        int x = (top ? stk[top] : n + 1);
        Rmax[i] = x - 1;
        stk[++top] = i;
    }
}
void getMinBound() {
    // 左边第一个 <= a[i] 的位置（弹出严格大于的，保留相等的）
    top = 0;
    for (int i = 1; i <= n; ++i) {
        while (top && a[stk[top]] > a[i]) --top;
        Lmin[i] = (top ? stk[top] : 0) + 1;
        stk[++top] = i;
    }

    // 右边第一个 < a[i] 的位置（弹出大于等于的，保留小于的）
    top = 0;
    for (int i = n; i >= 1; --i) {
        while (top && a[stk[top]] >= a[i]) --top;
        int x = (top ? stk[top] : n + 1);
        Rmin[i] = x - 1;
        stk[++top] = i;
    }
}
void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    getMaxBound();
    getMinBound();
    i64 ans = 0;
    for (int i = 1; i <= n; ++i) {
        i64 cntMax = 1LL * (i - Lmax[i] + 1) * (Rmax[i] - i + 1);
        i64 cntMin = 1LL * (i - Lmin[i] + 1) * (Rmin[i] - i + 1);
        ans += a[i] * (cntMax - cntMin);
    }
    cout << ans << '\n';
