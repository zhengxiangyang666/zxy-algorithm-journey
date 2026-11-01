01trie能在O(31n)的时间复杂度的清空下求出异或的最大值
字典树解决的是两两配对的关系
const int N = 100000;
int n, a[N];
int ch[N * 31][2], idx;
void insert(int x) {
    int p = 0;
    for (int i = 30; i >= 0; i--) {
        int j = (x >> i) & 1;
        if (!ch[p][j]) ch[p][j] = ++idx;
        p = ch[p][j];
    }
}
int query(int x) {
    int p = 0, res = 0;
    for (int i = 30; i >= 0; i--) {
        int j = (x >> i) & 1;
        if (ch[p][j ^ 1]) {
            res |= (1 << i);
            p = ch[p][j ^ 1];
        } else {
            p = ch[p][j];
        }
    }
    return res;
}
int main() {
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        insert(a[i]);
    }
    int ans = 0;
    for (int i = 1; i <= n; i++) {
        ans = max(ans, query(a[i]));
    }
    cout << ans << '\n';
    return 0;
}
