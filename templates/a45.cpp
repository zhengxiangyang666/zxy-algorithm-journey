i64 f(i64 x) {
    // 目标函数，返回 i64
}

void solve() {
    i64 lo = 左边界, hi = 右边界;
    while (hi - lo > 2) {
        i64 m1 = lo + (hi - lo) / 3;
        i64 m2 = hi - (hi - lo) / 3;
        if (f(m1) < f(m2)) hi = m2;
        else lo = m1;
    }
    i64 ans = f(lo);
    for (i64 x = lo + 1; x <= hi; ++x) ans = min(ans, f(x));
}
