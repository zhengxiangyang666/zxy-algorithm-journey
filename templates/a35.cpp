
int n;
i64 dd[MAXN]; // 二阶差分数组
void add(int l, int r, i64 A, i64 D) {
    if (l > r) return;
    int len = r - l + 1;
    if (len == 1) {
        dd[l] += A;
        dd[l + 1] -= A + D;   
        dd[l + 2] += A;      
    } else {
        dd[l] += A;
        dd[l + 1] += D - A;
        dd[r + 1] -= A + len * D;
        dd[r + 2] += A + (len - 1) * D;
    }
}
void build(vector<i64>& res) {
    res.assign(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        dd[i] += dd[i - 1];
    }
    for (int i = 1; i <= n; ++i) {
        dd[i] += dd[i - 1];
        res[i] = dd[i];
void solve() {
    cin >> n;
    for (int i = 0; i <= n + 2; ++i) dd[i] = 0;
    add(2, 5, 1, 2);
    add(4, 8, 10, 10);
    vector<i64> res;
    build(res);
    for (int i = 1; i <= n; ++i) {
        cout << res[i] << (i == n ? '\n' : ' ');
