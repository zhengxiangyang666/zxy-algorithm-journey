#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXM = 200005;
const int MAXT = 8000005;

int n, m;
int rootfa[MAXM], rootsiz[MAXM];
int ls[MAXT], rs[MAXT], val[MAXT];
int cnt = 0;

int buildfa(int l, int r) {
    int rt = ++cnt;
    if (l == r) {
        val[rt] = l;
    } else {
        int mid = (l + r) >> 1;
        ls[rt] = buildfa(l, mid);
        rs[rt] = buildfa(mid + 1, r);
    }
    return rt;
}

int buildsiz(int l, int r) {
    int rt = ++cnt;
    if (l == r) {
        val[rt] = 1;
    } else {
        int mid = (l + r) >> 1;
        ls[rt] = buildsiz(l, mid);
        rs[rt] = buildsiz(mid + 1, r);
    }
    return rt;
}

int update(int jobi, int jobv, int l, int r, int i) {
    int rt = ++cnt;
    ls[rt] = ls[i];
    rs[rt] = rs[i];
    if (l == r) {
        val[rt] = jobv;
    } else {
        int mid = (l + r) >> 1;
        if (jobi <= mid) {
            ls[rt] = update(jobi, jobv, l, mid, ls[rt]);
        } else {
            rs[rt] = update(jobi, jobv, mid + 1, r, rs[rt]);
        }
    }
    return rt;
}

int query(int jobi, int l, int r, int i) {
    if (l == r) {
        return val[i];
    }
    int mid = (l + r) >> 1;
    if (jobi <= mid) {
        return query(jobi, l, mid, ls[i]);
    } else {
        return query(jobi, mid + 1, r, rs[i]);
    }
}

int find(int x, int v) {
    int fa = query(x, 1, n, rootfa[v]);
    while (x != fa) {
        x = fa;
        fa = query(x, 1, n, rootfa[v]);
    }
    return x;
}

void unite(int x, int y, int v) {
    int fx = find(x, v);
    int fy = find(y, v);
    if (fx != fy) {
        int xsiz = query(fx, 1, n, rootsiz[v]);
        int ysiz = query(fy, 1, n, rootsiz[v]);
        if (xsiz >= ysiz) {
            rootfa[v] = update(fy, fx, 1, n, rootfa[v]);
            rootsiz[v] = update(fx, xsiz + ysiz, 1, n, rootsiz[v]);
        } else {
            rootfa[v] = update(fx, fy, 1, n, rootfa[v]);
            rootsiz[v] = update(fy, xsiz + ysiz, 1, n, rootsiz[v]);
        }
    }
}

void solve() {
    cin >> n >> m;
    rootfa[0] = buildfa(1, n);
    rootsiz[0] = buildsiz(1, n);

    int op, x, y;
    for (int v = 1; v <= m; ++v) {
        cin >> op;
        rootfa[v] = rootfa[v - 1];
        rootsiz[v] = rootsiz[v - 1];
        if (op == 1) {
            cin >> x >> y;
            unite(x, y, v);
        } else if (op == 2) {
            cin >> x;
            rootfa[v] = rootfa[x];
            rootsiz[v] = rootsiz[x];
        } else {
            cin >> x >> y;
            cout << (find(x, v) == find(y, v) ? 1 : 0) << endl;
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

const int MAXN = 500005;

int n, m, q, k;
int edge[MAXN][3];
int queries[MAXN][4];
int father[MAXN], siz[MAXN];
int rollback[MAXN << 1][2];
int opsize;
bool ans[MAXN];

int find(int i) {
    while (i != father[i]) {
        i = father[i];
    }
    return i;
}

void unite(int x, int y) {
    int fx = find(x);
    int fy = find(y);
    if (siz[fx] < siz[fy]) {
        swap(fx, fy);
    }
    father[fy] = fx;
    siz[fx] += siz[fy];
    rollback[++opsize][0] = fx;
    rollback[opsize][1] = fy;
}

void undo() {
    int fx = rollback[opsize][0];
    int fy = rollback[opsize--][1];
    father[fy] = fy;
    siz[fx] -= siz[fy];
}

bool cmpEdge(const int a[], const int b[]) {
    return a[2] < b[2];
}

bool cmpQuery(const int a[], const int b[]) {
    if (a[2] != b[2]) return a[2] < b[2];
    return a[3] < b[3];
}

void prepare() {
    for (int i = 1; i <= n; ++i) {
        father[i] = i;
        siz[i] = 1;
    }
    sort(edge + 1, edge + m + 1, cmpEdge);
    sort(queries + 1, queries + k + 1, cmpQuery);
    for (int i = 1; i <= q; ++i) {
        ans[i] = true;
    }
}

void compute() {
    int ei = 1;
    for (int l = 1, r = 1; l <= k; l = ++r) {
        while (r + 1 <= k && queries[l][2] == queries[r + 1][2] && queries[l][3] == queries[r + 1][3]) {
            ++r;
        }
        for (; ei <= m && edge[ei][2] < queries[l][2]; ++ei) {
            if (find(edge[ei][0]) != find(edge[ei][1])) {
                unite(edge[ei][0], edge[ei][1]);
            }
        }
        int queryId = queries[l][3];
        if (!ans[queryId]) {
            continue;
        }
        int unionCnt = 0;
        for (int i = l; i <= r; ++i) {
            if (find(queries[i][0]) == find(queries[i][1])) {
                ans[queryId] = false;
                break;
            } else {
                unite(queries[i][0], queries[i][1]);
                ++unionCnt;
            }
        }
        for (int i = 1; i <= unionCnt; ++i) {
            undo();
        }
    }
}
void solve() {
    cin >> n >> m;
    for (int i = 1; i <= m; ++i) {
        cin >> edge[i][0] >> edge[i][1] >> edge[i][2];
    }
    cin >> q;
    k = 0;
    for (int i = 1; i <= q; ++i) {
        int s;
        cin >> s;
        for (int j = 1; j <= s; ++j) {
            int ei;
            cin >> ei;
            ++k;
            queries[k][0] = edge[ei][0];
            queries[k][1] = edge[ei][1];
            queries[k][2] = edge[ei][2];
            queries[k][3] = i;
        }
    }
    prepare();
    compute();
    for (int i = 1; i <= q; ++i) {
        cout << (ans[i] ? "YES" : "NO") << endl;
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

const int MAXN = 500005;

int n, m, k;
int team[MAXN];
int edge[MAXN][2];
int crossEdge[MAXN][4];
int cnt = 0;
bool conflict[MAXN];
int father[MAXN << 1], siz[MAXN << 1];
int rollback[MAXN << 1][2];
int opsize;

int find(int i) {
    while (i != father[i]) {
        i = father[i];
    }
    return i;
}

void unite(int x, int y) {
    int fx = find(x);
    int fy = find(y);
    if (siz[fx] < siz[fy]) {
        swap(fx, fy);
    }
    father[fy] = fx;
    siz[fx] += siz[fy];
    rollback[++opsize][0] = fx;
    rollback[opsize][1] = fy;
}

void undo() {
    int fx = rollback[opsize][0];
    int fy = rollback[opsize--][1];
    father[fy] = fy;
    siz[fx] -= siz[fy];
}

void filter() {
    for (int i = 1; i <= 2 * n; ++i) {
        father[i] = i;
        siz[i] = 1;
    }
    for (int i = 1; i <= m; ++i) {
        int u = edge[i][0];
        int v = edge[i][1];
        if (team[u] == team[v]) {
            if (conflict[team[u]]) {
                continue;
            }
            if (find(u) == find(v)) {
                --k;
                conflict[team[u]] = true;
            } else {
                unite(u, v + n);
                unite(v, u + n);
            }
        } else {
            if (team[u] > team[v]) {
                swap(u, v);
            }
            ++cnt;
            crossEdge[cnt][0] = u;
            crossEdge[cnt][1] = team[u];
            crossEdge[cnt][2] = v;
            crossEdge[cnt][3] = team[v];
        }
    }
}

bool cmpCross(const int a[], const int b[]) {
    if (a[1] != b[1]) return a[1] < b[1];
    return a[3] < b[3];
}

i64 compute() {
    sort(crossEdge + 1, crossEdge + cnt + 1, cmpCross);
    i64 ans = (i64)k * (k - 1) / 2;
    for (int l = 1, r = 1; l <= cnt; l = ++r) {
        int uteam = crossEdge[l][1];
        int vteam = crossEdge[l][3];
        while (r + 1 <= cnt && crossEdge[r + 1][1] == uteam && crossEdge[r + 1][3] == vteam) {
            ++r;
        }
        if (conflict[uteam] || conflict[vteam]) {
            continue;
        }
        int unionCnt = 0;
        for (int i = l; i <= r; ++i) {
            int u = crossEdge[i][0];
            int v = crossEdge[i][2];
            if (find(u) == find(v)) {
                --ans;
                break;
            } else {
                unite(u, v + n);
                unite(v, u + n);
                unionCnt += 2;
            }
        }
        for (int i = 1; i <= unionCnt; ++i) {
            undo();
        }
    }
    return ans;
}

void solve() {
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i) {
        cin >> team[i];
    }
    for (int i = 1; i <= m; ++i) {
        cin >> edge[i][0] >> edge[i][1];
    }
    filter();
    cout << compute() << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
} 
