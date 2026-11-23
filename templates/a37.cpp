//非负序列arr的初始长度为n，一共有m条操作，每条操作是如下两种类型中的一种
// A x     : arr的末尾增加数字x，arr的长度n也增加1
// Q l r x : l~r这些位置中，选一个位置p，现在希望
//           arr[p] ^ arr[p+1] ^ .. ^ arr[n] ^ x 这个值最大
//           打印这个最大值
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

// 一共有n个节点，n-1条边，组成一棵树，每条边的边权为字符串
// 一共有m条查询，每条查询的格式为
// u v s : 查询节点u到节点v的路径中，有多少边的字符串以字符串s作为前缀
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

// 一共有n个节点，n-1条边，组成一棵树，1号节点为树头，每个节点给定点权
// 一共有m条查询，每条查询是如下两种类型中的一种
// 1 x y   : 以x为头的子树中任选一个值，希望异或y之后的值最大，打印最大值
// 2 x y z : 节点x到节点y的路径中任选一个值，希望异或z之后的值最大，打印最大值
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

// 你可以随意选择一个子数组，长度要求大于等于2，因为这样一来，子数组必存在次大值
// 子数组的次大值 ^ 子数组中除了次大值之外随意选一个数字
// 所能得到的最大结果，叫做子数组的能量密度
// 那么必有某个子数组，拥有最大的能量密度，打印这个最大的能量密度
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
双向链表

// 给定一个长度n的数组x，还有一个长度为m的数组y
// 想象一个二维矩阵mat，数组x作为行，数组y作为列，mat[i][j] = x[i] ^ y[j]
// 一共有p条查询，每条查询格式如下
// xl xr yl yr k : 划定mat的范围是，行从xl~xr，列从yl~yr，打印其中第k大的值
// 1 <= n <= 1000
// 1 <= m <= 3 * 10^5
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
