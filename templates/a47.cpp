#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 505;
const int MAXM = 2005;

int n = 500, m, k;
int edgeArr[MAXM << 1][3];
int head[MAXN], to[MAXM << 1], nxt[MAXM << 1], eid[MAXM << 1], cntg;
int cur[MAXN], deg[MAXN];
bool vis[MAXM];
int path[MAXM], cntp;

bool cmpEdge(const int a[], const int b[]) {
    if (a[0] != b[0]) return a[0] < b[0];
    return a[1] < b[1];
}

void addEdge(int u, int v, int id) {
    to[++cntg] = v;
    eid[cntg] = id;
    nxt[cntg] = head[u];
    head[u] = cntg;
}

void connect() {
    sort(edgeArr + 1, edgeArr + k + 1, cmpEdge);
    for (int l = 1, r = 1; l <= k; l = ++r) {
        while (r + 1 <= k && edgeArr[l][0] == edgeArr[r + 1][0]) {
            ++r;
        }
        for (int i = r; i >= l; --i) {
            int u = edgeArr[i][0];
            int v = edgeArr[i][1];
            int id = edgeArr[i][2];
            ++deg[u];
            addEdge(u, v, id);
        }
    }
    for (int i = 1; i <= n; ++i) {
        cur[i] = head[i];
    }
}

int undirectedStart() {
    int odd = 0;
    for (int i = 1; i <= n; ++i) {
        if ((deg[i] & 1) == 1) {
            ++odd;
        }
    }
    if (odd != 0 && odd != 2) {
        return -1;
    }
    for (int i = 1; i <= n; ++i) {
        if (odd == 0 && deg[i] > 0) {
            return i;
        }
        if (odd == 2 && (deg[i] & 1) == 1) {
            return i;
        }
    }
    return -1;
}

void euler(int u) {
    for (int e = cur[u]; e; e = cur[u]) {
        cur[u] = nxt[e];
        if (!vis[eid[e]]) {
            vis[eid[e]] = true;
            euler(to[e]);
        }
    }
    path[++cntp] = u;
}

void solve() {
    cin >> m;
    k = 0;
    for (int i = 1; i <= m; ++i) {
        int u, v;
        cin >> u >> v;
        edgeArr[++k][0] = u;
        edgeArr[k][1] = v;
        edgeArr[k][2] = i;
        edgeArr[++k][0] = v;
        edgeArr[k][1] = u;
        edgeArr[k][2] = i;
    }
    connect();
    int start = undirectedStart();
    if (start == -1) {
        cout << "No" << endl;
        return;
    }
    euler(start);
    if (cntp != m + 1) {
        cout << "No" << endl;
        return;
    }
    for (int i = cntp; i >= 1; --i) {
        cout << path[i] << endl;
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
const int MAXM = 200005;

int n, m;
int edgeArr[MAXM][2];
int head[MAXN], to[MAXM], nxt[MAXM], cntg;
int cur[MAXN], outDeg[MAXN], inDeg[MAXN];
int path[MAXM], cntp;

bool cmpEdge(const int a[], const int b[]) {
    if (a[0] != b[0]) return a[0] < b[0];
    return a[1] < b[1];
}

void addEdge(int u, int v) {
    to[++cntg] = v;
    nxt[cntg] = head[u];
    head[u] = cntg;
}

void connect() {
    sort(edgeArr + 1, edgeArr + m + 1, cmpEdge);
    for (int l = 1, r = 1; l <= m; l = ++r) {
        while (r + 1 <= m && edgeArr[l][0] == edgeArr[r + 1][0]) {
            ++r;
        }
        for (int i = r; i >= l; --i) {
            int u = edgeArr[i][0];
            int v = edgeArr[i][1];
            ++outDeg[u];
            ++inDeg[v];
            addEdge(u, v);
        }
    }
    for (int i = 1; i <= n; ++i) {
        cur[i] = head[i];
    }
}

int directedStart() {
    int start = -1, end = -1;
    for (int i = 1; i <= n; ++i) {
        int v = outDeg[i] - inDeg[i];
        if (v < -1 || v > 1 || (v == 1 && start != -1) || (v == -1 && end != -1)) {
            return -1;
        }
        if (v == 1) {
            start = i;
        }
        if (v == -1) {
            end = i;
        }
    }
    if ((start == -1) ^ (end == -1)) {
        return -1;
    }
    if (start != -1) {
        return start;
    }
    for (int i = 1; i <= n; ++i) {
        if (outDeg[i] > 0) {
            return i;
        }
    }
    return -1;
}

void euler(int u) {
    for (int e = cur[u]; e; e = cur[u]) {
        cur[u] = nxt[e];
        euler(to[e]);
    }
    path[++cntp] = u;
}

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= m; ++i) {
        cin >> edgeArr[i][0] >> edgeArr[i][1];
    }
    connect();
    int start = directedStart();
    if (start == -1) {
        cout << "No" << endl;
        return;
    }
    euler(start);
    if (cntp != m + 1) {
        cout << "No" << endl;
        return;
    }
    for (int i = cntp; i >= 1; --i) {
        cout << path[i] << " ";
    }
    cout << endl;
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

const int MAXN = 27;
const int MAXM = 1005;

int n = 26, m;
string str_[MAXM];
int a[MAXM], b[MAXM];
int eidArr[MAXM];
int head[MAXN], to[MAXM], nxt[MAXM], cntg;
string weight[MAXM];
int cur[MAXN], outDeg[MAXN], inDeg[MAXN];
string path[MAXM];
int cntp;

void addEdge(int u, int v, const string &w) {
    to[++cntg] = v;
    weight[cntg] = w;
    nxt[cntg] = head[u];
    head[u] = cntg;
}

int startNode(const string &s) {
    return s[0] - 'a' + 1;
}

int endNode(const string &s) {
    return s.back() - 'a' + 1;
}

bool cmpEdge(int i, int j) {
    if (a[i] != a[j]) {
        return a[i] < a[j];
    }
    return str_[i] < str_[j];
}

void connect() {
    sort(eidArr + 1, eidArr + m + 1, cmpEdge);
    for (int l = 1, r = 1; l <= m; l = ++r) {
        while (r + 1 <= m && a[eidArr[l]] == a[eidArr[r + 1]]) {
            ++r;
        }
        for (int i = r; i >= l; --i) {
            int u = a[eidArr[i]];
            int v = b[eidArr[i]];
            ++outDeg[u];
            ++inDeg[v];
            addEdge(u, v, str_[eidArr[i]]);
        }
    }
    for (int i = 1; i <= n; ++i) {
        cur[i] = head[i];
    }
}

int directedStart() {
    int start = -1, end = -1;
    for (int i = 1; i <= n; ++i) {
        int v = outDeg[i] - inDeg[i];
        if (v < -1 || v > 1 || (v == 1 && start != -1) || (v == -1 && end != -1)) {
            return -1;
        }
        if (v == 1) {
            start = i;
        }
        if (v == -1) {
            end = i;
        }
    }
    if ((start == -1) ^ (end == -1)) {
        return -1;
    }
    if (start != -1) {
        return start;
    }
    for (int i = 1; i <= n; ++i) {
        if (outDeg[i] > 0) {
            return i;
        }
    }
    return -1;
}

void euler(int u, const string &w) {
    for (int e = cur[u]; e; e = cur[u]) {
        cur[u] = nxt[e];
        euler(to[e], weight[e]);
    }
    path[++cntp] = w;
}

void solve() {
    cin >> m;
    for (int i = 1; i <= m; ++i) {
        cin >> str_[i];
        a[i] = startNode(str_[i]);
        b[i] = endNode(str_[i]);
        eidArr[i] = i;
    }
    connect();
    int start = directedStart();
    if (start == -1) {
        cout << "***" << endl;
        return;
    }
    euler(start, "");
    if (cntp != m + 1) {
        cout << "***" << endl;
        return;
    }
    cout << path[cntp - 1];
    for (int i = cntp - 2; i >= 1; --i) {
        cout << "." << path[i];
    }
    cout << endl;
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

int n, k, m;
int cur[MAXN];
int path[MAXN];
int cntp;

void euler(int u, int e) {
    while (cur[u] < k) {
        int ne = cur[u]++;
        euler((u * k + ne) % m, ne);
    }
    path[++cntp] = e;
}

string crackSafe(int len, int num) {
    n = len;
    k = num;
    m = 1;
    for (int i = 1; i < n; ++i) {
        m *= k;
    }
    for (int i = 0; i < m; ++i) {
        cur[i] = 0;
    }
    cntp = 0;

    euler(0, -1);

    string res(n - 1, '0');
    for (int i = cntp - 1; i >= 1; --i) {
        res += to_string(path[i]);
    }
    return res;
}

void solve() {
    int len, num;
    cin >> len >> num;
    cout << crackSafe(len, num) << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;//这是一类题目
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
//题目要求每个点只走一次，所以需要改写一下
const int MAXN = 100005;
const int MAXM = 2000005;

int n, m;
int head[MAXN], to[MAXM], nxt[MAXM], eid[MAXM], cntg;
int deg[MAXN], cur[MAXN];
bool visNode[MAXN];
bool visEdge[MAXM];
bool inpath[MAXN];
int path[MAXM], cntp;
int ansArr[MAXM], ansl[MAXM], ansr[MAXM], idx, cnta;

void addEdge(int u, int v, int id) {
    to[++cntg] = v;
    eid[cntg] = id;
    nxt[cntg] = head[u];
    head[u] = cntg;
}

void popCircle(int u) {
    ++cnta;
    ansArr[++idx] = u;
    ansl[cnta] = idx;
    for (int pop = path[cntp--]; pop != u; pop = path[cntp--]) {
        inpath[pop] = false;
        ansArr[++idx] = pop;
    }
    inpath[u] = false;
    ansArr[++idx] = u;
    ansr[cnta] = idx;
}

void euler(int u) {
    visNode[u] = true;
    for (int e = cur[u]; e; e = cur[u]) {
        cur[u] = nxt[e];
        if (!visEdge[eid[e]]) {
            visEdge[eid[e]] = true;
            euler(to[e]);
        }
    }
    if (inpath[u]) {
        popCircle(u);
    }
    inpath[u] = true;
    path[++cntp] = u;
}

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= m; ++i) {
        int u, v, s, t;
        cin >> u >> v >> s >> t;
        if (s != t) {
            ++deg[u];
            ++deg[v];
            addEdge(u, v, i);
            addEdge(v, u, i);
        }
    }
    for (int i = 1; i <= n; ++i) {
        cur[i] = head[i];
    }

    bool check = true;
    for (int i = 1; i <= n; ++i) {
        if ((deg[i] & 1) == 1) {
            check = false;
            break;
        }
    }

    if (!check) {
        cout << "NIE" << endl;
        return;
    }

    for (int i = 1; i <= n; ++i) {
        if (!visNode[i]) {
            euler(i);
        }
    }

    cout << cnta << endl;
    for (int i = 1; i <= cnta; ++i) {
        cout << (ansr[i] - ansl[i]) << " ";
        for (int j = ansl[i]; j <= ansr[i]; ++j) {
            cout << ansArr[j] << " ";
        }
        cout << endl;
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

const int MAXN = 200005;

int n, m, k, K;
array<int, 3> edgeArr[MAXN];
int head[MAXN], to[MAXN], nxt[MAXN], eid[MAXN], cntg;
int cur[MAXN], deg[MAXN];
bool vis[MAXN];

int lenArr[MAXN];
int leftNode[MAXN], pairI[MAXN], pairJ[MAXN];
int sv[MAXN], S;
vector<vector<int>> a;
vector<vector<char>> ansv;

bool cmpEdge(const array<int, 3>& x, const array<int, 3>& y) {
    if (x[0] != y[0]) return x[0] < y[0];
    return x[1] < y[1];
}

void addEdge(int u, int v, int id) {
    to[++cntg] = v;
    eid[cntg] = id;
    nxt[cntg] = head[u];
    head[u] = cntg;
}

void connect() {
    sort(edgeArr + 1, edgeArr + k + 1, cmpEdge);
    for (int l = 1, r = 1; l <= k; l = ++r) {
        while (r + 1 <= k && edgeArr[l][0] == edgeArr[r + 1][0]) {
            ++r;
        }
        for (int i = r; i >= l; --i) {
            int u = edgeArr[i][0];
            int v = edgeArr[i][1];
            int id = edgeArr[i][2];
            ++deg[u];
            addEdge(u, v, id);
        }
    }
    for (int i = 1; i <= n; ++i) {
        cur[i] = head[i];
    }
}

void euler(int u) {
    for (int e = cur[u]; e; e = cur[u]) {
        cur[u] = nxt[e];
        int id = eid[e];
        if (!vis[id]) {
            vis[id] = true;
            int i = pairI[id];
            int j = pairJ[id];
            if (leftNode[id] == u) {
                ansv[i][j] = 'L';
                ansv[i][j + 1] = 'R';
            } else {
                ansv[i][j] = 'R';
                ansv[i][j + 1] = 'L';
            }
            euler(to[e]);
        }
    }
}
//注意偶数的性质
void solve() {
    cin >> m;
    a.resize(m + 1);
    ansv.resize(m + 1);
    for (int i = 1; i <= m; ++i) {
        cin >> lenArr[i];
        a[i].resize(lenArr[i]);
        ansv[i].resize(lenArr[i]);
        for (int j = 0; j < lenArr[i]; ++j) {
            cin >> a[i][j];
            sv[++S] = a[i][j];
        }
    }
    sort(sv + 1, sv + S + 1);
    K = int(unique(sv + 1, sv + S + 1) - sv) - 1;
    for (int i = 1; i <= m; ++i) {
        for (int j = 0; j < lenArr[i]; ++j) {
            a[i][j] = int(lower_bound(sv + 1, sv + K + 1, a[i][j]) - sv);
        }
    }
    k = 0;
    int P = 0;
    for (int i = 1; i <= m; ++i) {
        for (int j = 0; j < lenArr[i]; j += 2) {
            ++P;
            pairI[P] = i;
            pairJ[P] = j;
            leftNode[P] = a[i][j];
            int u = a[i][j];
            int v = a[i][j + 1];
            edgeArr[++k][0] = u;
            edgeArr[k][1] = v;
            edgeArr[k][2] = P;
            edgeArr[++k][0] = v;
            edgeArr[k][1] = u;
            edgeArr[k][2] = P;
        }
    }
    n = K;
    connect();
    for (int i = 1; i <= n; ++i) {
        if (deg[i] & 1) {
            cout << "NO" << '\n';
            return;
        }
    }
    for (int i = 1; i <= n; ++i) {
        if (cur[i]) {
            euler(i);
        }
    }
    cout << "YES" << '\n';
    for (int i = 1; i <= m; ++i) {
        for (int j = 0; j < lenArr[i]; ++j) {
            cout << ansv[i][j];
        }
        cout << '\n';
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

const int MAXN = 200005;

int n, m, K, P;
int head[MAXN], to[MAXN], nxt[MAXN], eid[MAXN], cntg;
int cur[MAXN], deg[MAXN];
bool vis[MAXN];

int lenArr[MAXN];
int leftNode[MAXN], pairI[MAXN], pairJ[MAXN];
int sv[MAXN], S;
vector<vector<int>> a;
vector<vector<char>> ansv;

void addEdge(int u, int v, int id) {
    to[++cntg] = v;
    eid[cntg] = id;
    nxt[cntg] = head[u];
    head[u] = cntg;
}

void euler(int u) {
    for (int e = cur[u]; e; e = cur[u]) {
        cur[u] = nxt[e];
        int id = eid[e];
        if (!vis[id]) {
            vis[id] = true;
            int i = pairI[id];
            int j = pairJ[id];
            if (leftNode[id] == u) {
                ansv[i][j] = 'L';
                ansv[i][j + 1] = 'R';
            } else {
                ansv[i][j] = 'R';
                ansv[i][j + 1] = 'L';
            }
            euler(to[e]);
        }
    }
}

void solve() {
    cin >> m;
    a.resize(m + 1);
    ansv.resize(m + 1);
    for (int i = 1; i <= m; ++i) {
        cin >> lenArr[i];
        a[i].resize(lenArr[i]);
        ansv[i].resize(lenArr[i]);
        for (int j = 0; j < lenArr[i]; ++j) {
            cin >> a[i][j];
            sv[++S] = a[i][j];
        }
    }
    sort(sv + 1, sv + S + 1);
    K = int(unique(sv + 1, sv + S + 1) - sv) - 1;
    for (int i = 1; i <= m; ++i) {
        for (int j = 0; j < lenArr[i]; ++j) {
            a[i][j] = int(lower_bound(sv + 1, sv + K + 1, a[i][j]) - sv);
        }
    }
    for (int i = 1; i <= m; ++i) {
        for (int j = 0; j < lenArr[i]; j += 2) {
            ++P;
            pairI[P] = i;
            pairJ[P] = j;
            leftNode[P] = a[i][j];
            int u = a[i][j];
            int v = a[i][j + 1];
            ++deg[u];
            ++deg[v];
            addEdge(u, v, P);
            addEdge(v, u, P);
        }
    }
    n = K;
    for (int i = 1; i <= n; ++i) {
        cur[i] = head[i];
    }
    for (int i = 1; i <= n; ++i) {
        if (deg[i] & 1) {
            cout << "NO" << '\n';
            return;
        }
    }
    for (int i = 1; i <= n; ++i) {
        if (cur[i]) {
            euler(i);
        }
    }
    cout << "YES" << '\n';
    for (int i = 1; i <= m; ++i) {
        for (int j = 0; j < lenArr[i]; ++j) {
            cout << ansv[i][j];
        }
        cout << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
