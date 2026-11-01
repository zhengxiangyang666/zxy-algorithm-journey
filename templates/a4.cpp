维护区间和，支持范围重置，范围查询
const int MAXN = 100001;
i64 arr[MAXN];
i64 sum[MAXN << 2];
i64 add[MAXN << 2];
void up(int i) {
    sum[i] = sum[i << 1] + sum[i << 1 | 1];
}
void down(int i, int ln, int rn) {
    if (add[i] != 0) {
        lazy(i << 1, add[i], ln);
        lazy(i << 1 | 1, add[i], rn);
        add[i] = 0;
    }
}
void lazy(int i, i64 v, int n) {
    sum[i] += v * n;
    add[i] += v;
}
void build(int l, int r, int i) {
    if (l == r) {
        sum[i] = arr[l];
    } else {
        int mid = (l + r) >> 1;
        build(l, mid, i << 1);
        build(mid + 1, r, i << 1 | 1);
        up(i);
    }
    add[i] = 0;
}
void addRange(int jobl, int jobr, i64 jobv, int l, int r, int i) {
    if (jobl <= l && r <= jobr) {
        lazy(i, jobv, r - l + 1);
    } else {
        int mid = (l + r) >> 1;
        down(i, mid - l + 1, r - mid);
        if (jobl <= mid) {
            addRange(jobl, jobr, jobv, l, mid, i << 1);
        }
        if (jobr > mid) {
            addRange(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
        }
        up(i);
    }
}
i64 querySum(int jobl, int jobr, int l, int r, int i) {
    if (jobl <= l && r <= jobr) {
        return sum[i];
    }
    int mid = (l + r) >> 1;
    down(i, mid - l + 1, r - mid);
    i64 ans = 0;
    if (jobl <= mid) {
        ans += querySum(jobl, jobr, l, mid, i << 1);
    }
    if (jobr > mid) {
        ans += querySum(jobl, jobr, mid + 1, r, i << 1 | 1);
    }
    return ans;
}
