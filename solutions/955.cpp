void solve() {
    int n, k, q;
    cin >> n >> k >> q;
    vector<int> a(n + 1), b(n + 1);
    vector<i64> s(n + 1), pre(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i] >> b[i];
    for (int i = 1; i <= n; i++) {
        s[i] = s[i - 1] + b[i];
        pre[i] = max(pre[i - 1] + b[i], (i64)a[i] + b[i] - 1);
    }
    i64 M = max<i64>(k, s[n]);
    while (q--) {
        i64 x, y;
        cin >> x >> y;
        i64 R = (x == 1) ? 0 : (x - 2) * M + pre[n];
        i64 d = max(s[y] + R, pre[y] + (x - 1) * k);
        cout << (d - 1) / k + 1 << ' ' << (d - 1) % k + 1 << '\n';
    }
}
