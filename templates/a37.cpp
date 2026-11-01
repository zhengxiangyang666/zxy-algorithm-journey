#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 600005;
const int MAXT = MAXN * 22;
const int BIT = 25;

int n, m, eor;
int root[MAXN];
int tree[MAXT][2];
int pass[MAXT];
int cnt = 0;

int insert(int num, int i) {
    int rt = ++cnt;
    tree[rt][0] = tree[i][0];
    tree[rt][1] = tree[i][1];
    pass[rt] = pass[i] + 1;
    for (int b = BIT, path, pre = rt, cur; b >= 0; --b, pre = cur) {
        path = (num >> b) & 1;
        i = tree[i][path];
        cur = ++cnt;
        tree[cur][0] = tree[i][0];
        tree[cur][1] = tree[i][1];
        pass[cur] = pass[i] + 1;
        tree[pre][path] = cur;
    }
    return rt;
}

int query(int num, int u, int v) {
    int ans = 0;
    for (int b = BIT, path, best; b >= 0; --b) {
        path = (num >> b) & 1;
        best = path ^ 1;
        if (pass[tree[v][best]] > pass[tree[u][best]]) {
            ans += 1 << b;
            u = tree[u][best];
            v = tree[v][best];
        } else {
            u = tree[u][path];
            v = tree[v][path];
        }
    }
    return ans;
}

void solve() {
    cin >> n >> m;
    eor = 0;
    root[0] = insert(eor, 0);
    for (int i = 1; i <= n; ++i) {
        int num;
        cin >> num;
        eor ^= num;
        root[i] = insert(eor, root[i - 1]);
    }

    string op;
    int x, y, z;
    for (int i = 1; i <= m; ++i) {
        cin >> op;
        if (op == "A") {
            cin >> x;
            eor ^= x;
            ++n;
            root[n] = insert(eor, root[n - 1]);
        } else {
            cin >> x >> y >> z;
            if (x == 1) {
                cout << query(eor ^ z, 0, root[y - 1]) << endl;
            } else {
                cout << query(eor ^ z, root[x - 2], root[y - 1]) << endl;
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100005;
const int MAXT = 1000005;
const int MAXP = 20;

int n, m;

int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], cntg;
string wstr[MAXN << 1];

int root[MAXN];
int tree[MAXT][27];
int pass[MAXT];
int cntt = 0;

int dep[MAXN];
int stjump[MAXN][MAXP];

void addEdge(int u, int v, const string &w) {
    to[++cntg] = v;
    wstr[cntg] = w;
    nxt[cntg] = head[u];
    head[u] = cntg;
}

int num(char c) {
    return c - 'a' + 1;
}

int clone(int i) {
    int rt = ++cntt;
    for (int c = 1; c <= 26; ++c) {
        tree[rt][c] = tree[i][c];
    }
    pass[rt] = pass[i];
    return rt;
}

int insert(const string &str, int i) {
    int rt = clone(i);
    ++pass[rt];
    int pre = rt;
    for (int j = 0; j < (int)str.size(); ++j) {
        int path = num(str[j]);
        i = tree[i][path];
        int cur = clone(i);
        ++pass[cur];
        tree[pre][path] = cur;
        pre = cur;
    }
    return rt;
}

int query(const string &str, int i) {
    for (int j = 0; j < (int)str.size(); ++j) {
        int path = num(str[j]);
        i = tree[i][path];
        if (i == 0) return 0;
    }
    return pass[i];
}

void dfs(int u, int f, const string &path) {
    root[u] = insert(path, root[f]);
    dep[u] = dep[f] + 1;
    stjump[u][0] = f;
    for (int p = 1; p < MAXP; ++p) {
        stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
    }
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f) continue;
        dfs(v, u, wstr[e]);
    }
}

int lca(int a, int b) {
    if (dep[a] < dep[b]) swap(a, b);
    for (int p = MAXP - 1; p >= 0; --p) {
        if (dep[stjump[a][p]] >= dep[b]) {
            a = stjump[a][p];
        }
    }
    if (a == b) return a;
    for (int p = MAXP - 1; p >= 0; --p) {
        if (stjump[a][p] != stjump[b][p]) {
            a = stjump[a][p];
            b = stjump[b][p];
        }
    }
    return stjump[a][0];
}

int compute(int u, int v, const string &s) {
    return query(s, root[u]) + query(s, root[v]) - 2 * query(s, root[lca(u, v)]);
}

void solve() {
    cin >> n;
    for (int i = 1; i < n; ++i) {
        int u, v;
        string s;
        cin >> u >> v >> s;
        addEdge(u, v, s);
        addEdge(v, u, s);
    }
    dfs(1, 0, "");

    cin >> m;
    for (int i = 1; i <= m; ++i) {
        int u, v;
        string s;
        cin >> u >> v >> s;
        cout << compute(u, v, s) << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100005;
const int MAXT = MAXN * 62;
const int MAXP = 16;
const int BIT = 29;

int n, m;
int arr[MAXN];

int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], cntg;
int dep[MAXN], siz[MAXN], stjump[MAXN][MAXP];
int dfn[MAXN], cntd;

int root1[MAXN];
int root2[MAXN];
int tree[MAXT][2];
int pass[MAXT];
int cntt = 0;

void addEdge(int u, int v) {
    to[++cntg] = v;
    nxt[cntg] = head[u];
    head[u] = cntg;
}

int insert(int num, int i) {
    int rt = ++cntt;
    tree[rt][0] = tree[i][0];
    tree[rt][1] = tree[i][1];
    pass[rt] = pass[i] + 1;
    for (int b = BIT, path, pre = rt, cur; b >= 0; --b, pre = cur) {
        path = (num >> b) & 1;
        i = tree[i][path];
        cur = ++cntt;
        tree[cur][0] = tree[i][0];
        tree[cur][1] = tree[i][1];
        pass[cur] = pass[i] + 1;
        tree[pre][path] = cur;
    }
    return rt;
}

int query(int num, int u, int v) {
    int ans = 0;
    for (int b = BIT, path, best; b >= 0; --b) {
        path = (num >> b) & 1;
        best = path ^ 1;
        if (pass[tree[v][best]] > pass[tree[u][best]]) {
            ans += 1 << b;
            u = tree[u][best];
            v = tree[v][best];
        } else {
            u = tree[u][path];
            v = tree[v][path];
        }
    }
    return ans;
}

void dfs1(int u, int f) {
    dep[u] = dep[f] + 1;
    siz[u] = 1;
    stjump[u][0] = f;
    dfn[u] = ++cntd;
    for (int p = 1; p < MAXP; ++p) {
        stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
    }
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f) continue;
        dfs1(v, u);
        siz[u] += siz[v];
    }
}

void dfs2(int u, int f) {
    root1[dfn[u]] = insert(arr[u], root1[dfn[u] - 1]);
    root2[u] = insert(arr[u], root2[f]);
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f) continue;
        dfs2(v, u);
    }
}

int lca(int a, int b) {
    if (dep[a] < dep[b]) swap(a, b);
    for (int p = MAXP - 1; p >= 0; --p) {
        if (dep[stjump[a][p]] >= dep[b]) {
            a = stjump[a][p];
        }
    }
    if (a == b) return a;
    for (int p = MAXP - 1; p >= 0; --p) {
        if (stjump[a][p] != stjump[b][p]) {
            a = stjump[a][p];
            b = stjump[b][p];
        }
    }
    return stjump[a][0];
}

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) {
        cin >> arr[i];
    }
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }
    dfs1(1, 0);
    dfs2(1, 0);

    int op, x, y, z;
    for (int i = 1; i <= m; ++i) {
        cin >> op >> x >> y;
        if (op == 1) {
            cout << query(y, root1[dfn[x] - 1], root1[dfn[x] + siz[x] - 1]) << endl;
        } else {
            cin >> z;
            int lcafa = stjump[lca(x, y)][0];
            int ans = max(query(z, root2[lcafa], root2[x]), query(z, root2[lcafa], root2[y]));
            cout << ans << endl;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 50005;
const int MAXT = MAXN * 32;
const int BIT = 30;

int n;
int arr[MAXN][2];
int root[MAXN];
int tree[MAXT][2];
int pass[MAXT];
int cnt;
int last[MAXN], nxt[MAXN];

bool cmp(const int a[], const int b[]) {
    return a[1] < b[1];
}

int insert(int num, int i) {
    int rt = ++cnt;
    tree[rt][0] = tree[i][0];
    tree[rt][1] = tree[i][1];
    pass[rt] = pass[i] + 1;
    for (int b = BIT, path, pre = rt, cur; b >= 0; --b, pre = cur) {
        path = (num >> b) & 1;
        i = tree[i][path];
        cur = ++cnt;
        tree[cur][0] = tree[i][0];
        tree[cur][1] = tree[i][1];
        pass[cur] = pass[i] + 1;
        tree[pre][path] = cur;
    }
    return rt;
}

int query(int num, int u, int v) {
    int ans = 0;
    for (int b = BIT, path, best; b >= 0; --b) {
        path = (num >> b) & 1;
        best = path ^ 1;
        if (pass[tree[v][best]] > pass[tree[u][best]]) {
            ans += 1 << b;
            u = tree[u][best];
            v = tree[v][best];
        } else {
            u = tree[u][path];
            v = tree[v][path];
        }
    }
    return ans;
}

void prepare() {
    last[0] = 0;
    nxt[0] = 1;
    last[n + 1] = n;
    nxt[n + 1] = n + 1;
    for (int i = 1; i <= n; ++i) {
        root[i] = insert(arr[i][1], root[i - 1]);
        last[i] = i - 1;
        nxt[i] = i + 1;
    }
    sort(arr + 1, arr + n + 1, cmp);
}

int compute() {
    int ans = 0;
    for (int i = 1; i <= n; ++i) {
        int index = arr[i][0];
        int value = arr[i][1];
        int l1 = last[index];
        int l2 = last[l1];
        int r1 = nxt[index];
        int r2 = nxt[r1];
        if (l1 != 0) {
            ans = max(ans, query(value, root[l2], root[r1 - 1]));
        }
        if (r1 != n + 1) {
            ans = max(ans, query(value, root[l1], root[r2 - 1]));
        }
        nxt[l1] = r1;
        last[r1] = l1;
    }
    return ans;
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        arr[i][0] = i;
        cin >> arr[i][1];
    }
    prepare();
    cout << compute() << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}双向链表

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
很容易的

const int MAXN = 300005;
const int MAXT = MAXN * 32;
const int BIT = 30;
int n, m, p;
int x[MAXN];
int root[MAXN];
int tree[MAXT][2];
int pass[MAXT];
int cnt = 0;
int xroad[MAXN][2];

int insert(int num, int i) {
    int rt = ++cnt;
    tree[rt][0] = tree[i][0];
    tree[rt][1] = tree[i][1];
    pass[rt] = pass[i] + 1;
    for (int b = BIT, path, pre = rt, cur; b >= 0; --b, pre = cur) {
        path = (num >> b) & 1;
        i = tree[i][path];
        cur = ++cnt;
        tree[cur][0] = tree[i][0];
        tree[cur][1] = tree[i][1];
        pass[cur] = pass[i] + 1;
        tree[pre][path] = cur;
    }
    return rt;
}

int maxKth(int xl, int xr, int yl, int yr, int k) {
    for (int i = xl; i <= xr; ++i) {
        xroad[i][0] = root[yl - 1];
        xroad[i][1] = root[yr];
    }
    int ans = 0;
    for (int b = BIT, path, best, sum; b >= 0; --b) {
        sum = 0;
        for (int i = xl; i <= xr; ++i) {
            path = (x[i] >> b) & 1;
            best = path ^ 1;
            sum += pass[tree[xroad[i][1]][best]] - pass[tree[xroad[i][0]][best]];
        }
        for (int i = xl; i <= xr; ++i) {
            path = (x[i] >> b) & 1;
            best = path ^ 1;
            if (sum >= k) {
                xroad[i][0] = tree[xroad[i][0]][best];
                xroad[i][1] = tree[xroad[i][1]][best];
            } else {
                xroad[i][0] = tree[xroad[i][0]][path];
                xroad[i][1] = tree[xroad[i][1]][path];
            }
        }
        if (sum >= k) {
            ans += 1 << b;
        } else {
            k -= sum;
        }
    }
    return ans;
}

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) {
        cin >> x[i];
    }
    for (int i = 1; i <= m; ++i) {
        int yi;
        cin >> yi;
        root[i] = insert(yi, root[i - 1]);
    }
    cin >> p;
    for (int i = 1; i <= p; ++i) {
        int xl, xr, yl, yr, k;
        cin >> xl >> xr >> yl >> yr >> k;
        cout << maxKth(xl, xr, yl, yr, k) << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 50005;
const int MAXT = MAXN * 20;
const int BIT = 30;
const int MOD = 1000000007;
const int INV2 = 500000004;

int n, k;
int arr[MAXN];
int tree[MAXT][2];
int pass[MAXT];
int cnt = 1;
int sum[MAXT][BIT + 1];

void insert(int num) {
    int cur = 1;
    pass[1]++;
    for (int b = BIT, path; b >= 0; --b) {
        path = (num >> b) & 1;
        if (tree[cur][path] == 0) {
            tree[cur][path] = ++cnt;
        }
        cur = tree[cur][path];
        pass[cur]++;
    }
}

void dfs(int i, int h, int s) {
    if (i == 0) {
        return;
    }
    if (h == 0) {
        for (int j = 0; j <= BIT; ++j) {
            if (((s >> j) & 1) == 1) {
                sum[i][j] = pass[i];
            }
        }
    } else {
        dfs(tree[i][0], h - 1, s);
        dfs(tree[i][1], h - 1, s | (1 << (h - 1)));
        for (int j = 0; j <= BIT; ++j) {
            sum[i][j] = sum[tree[i][0]][j] + sum[tree[i][1]][j];
        }
    }
}

i64 moreEqual(int x) {
    i64 ans = 0;
    for (int i = 1, num, cur; i <= n; ++i) {
        num = arr[i];
        cur = 1;
        for (int b = BIT, path, best, xpath; b >= 0; --b) {
            path = (num >> b) & 1;
            best = path ^ 1;
            xpath = (x >> b) & 1;
            if (xpath == 0) {
                ans += pass[tree[cur][best]];
                cur = tree[cur][path];
            } else {
                cur = tree[cur][best];
            }
            if (cur == 0) {
                break;
            }
        }
        ans += pass[cur];
    }
    if (x == 0) {
        ans -= n;
    }
    return ans / 2;
}

int maxKth() {
    int l = 0, r = 1 << BIT, m;
    int ans = 0;
    while (l <= r) {
        m = (l + r) >> 1;
        if (moreEqual(m) >= k) {
            ans = m;
            l = m + 1;
        } else {
            r = m - 1;
        }
    }
    return ans;
}

i64 compute() {
    int kth = maxKth();
    i64 ans = 0;
    for (int i = 1, cur; i <= n; ++i) {
        cur = 1;
        for (int b = BIT, path, best, kpath; b >= 0; --b) {
            path = (arr[i] >> b) & 1;
            best = path ^ 1;
            kpath = (kth >> b) & 1;
            if (kpath == 0) {
                for (int j = 0; j <= BIT; ++j) {
                    if (((arr[i] >> j) & 1) == 1) {
                        ans = (ans + ((i64)pass[tree[cur][best]] - sum[tree[cur][best]][j]) * (1LL << j)) % MOD;
                    } else {
                        ans = (ans + (i64)sum[tree[cur][best]][j] * (1LL << j)) % MOD;
                    }
                }
                cur = tree[cur][path];
            } else {
                cur = tree[cur][best];
            }
            if (cur == 0) {
                break;
            }
        }
        ans = (ans + (i64)pass[cur] * kth) % MOD;
    }
    ans = ans * INV2 % MOD;
    ans = ((ans - (moreEqual(kth) - k) * kth % MOD) % MOD + MOD) % MOD;
    return ans;
}

void prepare() {
    for (int i = 1; i <= n; ++i) {
        insert(arr[i]);
    }
    dfs(tree[1][0], BIT, 0);
    dfs(tree[1][1], BIT, 1 << BIT);
}

void solve() {
    cin >> n >> k;
    for (int i = 1; i <= n; ++i) {
        cin >> arr[i];
    }
    if (k == 0) {
        cout << 0 << endl;
    } else {
        prepare();
        cout << compute() << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
