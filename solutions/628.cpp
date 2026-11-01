#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100001;

int n, m;
bool root[MAXN];
string nameStr[MAXN];         

int headg[MAXN], nxtg[MAXN], tog[MAXN], cntg;

vector<pair<int,int>> queries[MAXN];

int fa[MAXN], siz[MAXN], dep[MAXN], son[MAXN];
vector<unordered_set<string>> depSet; 
int ans[MAXN];

void addEdge(int u, int v) {
    tog[++cntg] = v;
    nxtg[cntg] = headg[u];
    headg[u] = cntg;
}

void addName(int deep, const string& name) {
    depSet[deep].insert(name);
}

void removeName(int deep, const string& name) {
    depSet[deep].erase(name);
}

int sizeOfDeep(int deep) {
    if (deep > n) return 0;
    return (int)depSet[deep].size();
}

void dfs1(int u, int f) {
    fa[u] = f;
    siz[u] = 1;
    dep[u] = dep[f] + 1;
    for (int e = headg[u]; e; e = nxtg[e]) {
        int v = tog[e];
        dfs1(v, u);
    }
    for (int e = headg[u]; e; e = nxtg[e]) {
        int v = tog[e];
        siz[u] += siz[v];
        if (son[u] == 0 || siz[son[u]] < siz[v]) {
            son[u] = v;
        }
    }
}

void effect(int u) {
    addName(dep[u], nameStr[u]);
    for (int e = headg[u]; e; e = nxtg[e]) {
        effect(tog[e]);
    }
}

void cancel(int u) {
    removeName(dep[u], nameStr[u]);
    for (int e = headg[u]; e; e = nxtg[e]) {
        cancel(tog[e]);
    }
}

void dfs2(int u, int keep) {
    for (int e = headg[u]; e; e = nxtg[e]) {
        int v = tog[e];
        if (v != son[u]) {
            dfs2(v, 0);
        }
    }
    if (son[u]) {
        dfs2(son[u], 1);
    }
    addName(dep[u], nameStr[u]);
    for (int e = headg[u]; e; e = nxtg[e]) {
        int v = tog[e];
        if (v != son[u]) {
            effect(v);
        }
    }
    for (auto &q : queries[u]) {
        int id = q.first, k = q.second;
        ans[id] = sizeOfDeep(dep[u] + k);
    }
    if (keep == 0) {
        cancel(u);
    }
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        string name;
        int father;
        cin >> name >> father;
        nameStr[i] = name;
        if (father == 0) {
            root[i] = true;
        } else {
            addEdge(father, i);
        }
    }

    for (int i = 1; i <= n; ++i) {
        if (root[i]) {
            dfs1(i, 0);
        }
    }

    depSet.assign(n + 1, {});

    cin >> m;
    for (int i = 1; i <= m; ++i) {
        int node, k;
        cin >> node >> k;
        queries[node].push_back({i, k});
    }

    for (int i = 1; i <= n; ++i) {
        if (root[i]) {
            dfs2(i, 0);
        }
    }

    for (int i = 1; i <= m; ++i) {
        cout << ans[i] << '\n';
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

const int MAXN = 100001;

int n, m;
unordered_map<string, int> nameId;
bool root[MAXN];
int color[MAXN];

// 树边：链式前向星（保持不变）
int headg[MAXN], nxtg[MAXN], tog[MAXN], cntg;

// 查询：改用 vector（替代 headq/nxtq/ansiq/kq）
vector<pair<int,int>> queries[MAXN]; // queries[u] 存储 (查询编号, k)

int fa[MAXN], siz[MAXN], dep[MAXN], son[MAXN];

vector<unordered_set<int>> depSet;
int ans[MAXN];

int getNameId(const string& name) {
    auto it = nameId.find(name);
    if (it != nameId.end()) return it->second;
    int newId = nameId.size() + 1;
    nameId[name] = newId;
    return newId;
}

void addEdge(int u, int v) {
    tog[++cntg] = v;
    nxtg[cntg] = headg[u];
    headg[u] = cntg;
}

void addId(int deep, int val) {
    depSet[deep].insert(val);
}

void removeId(int deep, int val) {
    depSet[deep].erase(val);
}

int sizeOfDeep(int deep) {
    if (deep > n) return 0;
    return (int)depSet[deep].size();
}

void dfs1(int u, int f) {
    fa[u] = f;
    siz[u] = 1;
    dep[u] = dep[f] + 1;
    for (int e = headg[u]; e; e = nxtg[e]) {
        int v = tog[e];
        dfs1(v, u);
    }
    for (int e = headg[u]; e; e = nxtg[e]) {
        int v = tog[e];
        siz[u] += siz[v];
        if (son[u] == 0 || siz[son[u]] < siz[v]) {
            son[u] = v;
        }
    }
}

void effect(int u) {
    addId(dep[u], color[u]);
    for (int e = headg[u]; e; e = nxtg[e]) {
        effect(tog[e]);
    }
}

void cancel(int u) {
    removeId(dep[u], color[u]);
    for (int e = headg[u]; e; e = nxtg[e]) {
        cancel(tog[e]);
    }
}

void dfs2(int u, int keep) {
    for (int e = headg[u]; e; e = nxtg[e]) {
        int v = tog[e];
        if (v != son[u]) {
            dfs2(v, 0);
        }
    }
    if (son[u]) {
        dfs2(son[u], 1);
    }
    addId(dep[u], color[u]);
    for (int e = headg[u]; e; e = nxtg[e]) {
        int v = tog[e];
        if (v != son[u]) {
            effect(v);
        }
    }
    // 遍历 vector 查询
    for (auto &q : queries[u]) {
        int id = q.first, k = q.second;
        ans[id] = sizeOfDeep(dep[u] + k);
    }
    if (keep == 0) {
        cancel(u);
    }
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        string name;
        int father;
        cin >> name >> father;
        color[i] = getNameId(name);
        if (father == 0) {
            root[i] = true;
        } else {
            addEdge(father, i);
        }
    }

    for (int i = 1; i <= n; ++i) {
        if (root[i]) {
            dfs1(i, 0);
        }
    }

    depSet.assign(n + 1, {});

    cin >> m;
    for (int i = 1; i <= m; ++i) {
        int node, k;
        cin >> node >> k;
        queries[node].push_back({i, k});
    }

    for (int i = 1; i <= n; ++i) {
        if (root[i]) {
            dfs2(i, 0);
        }
    }

    for (int i = 1; i <= m; ++i) {
        cout << ans[i] << '\n';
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

const int MAXN = 100001;
const int MAXP = 20;

int n, m;
bool root[MAXN];

vector<int> g[MAXN];                     // 树边（父亲 -> 儿子）
vector<pair<int,int>> queries[MAXN];     // queries[u] 存 (查询编号, k)

int siz[MAXN], dep[MAXN], son[MAXN];
int stjump[MAXN][MAXP];

int depCnt[MAXN];
int ans[MAXN];

void dfs1(int u, int fa) {
    siz[u] = 1;
    dep[u] = dep[fa] + 1;
    stjump[u][0] = fa;
    for (int p = 1; p < MAXP; ++p) {
        stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
    }
    for (int v : g[u]) {
        dfs1(v, u);
    }
    for (int v : g[u]) {
        siz[u] += siz[v];
        if (son[u] == 0 || siz[son[u]] < siz[v]) {
            son[u] = v;
        }
    }
}

int kAncestor(int u, int k) {
    for (int p = MAXP - 1; p >= 0; --p) {
        if (k >= (1 << p)) {
            k -= 1 << p;
            u = stjump[u][p];
        }
    }
    return u;
}

void effect(int u) {
    depCnt[dep[u]]++;
    for (int v : g[u]) {
        effect(v);
    }
}

void cancel(int u) {
    depCnt[dep[u]]--;
    for (int v : g[u]) {
        cancel(v);
    }
}

void dfs2(int u, int keep) {
    for (int v : g[u]) {
        if (v != son[u]) {
            dfs2(v, 0);
        }
    }
    if (son[u]) {
        dfs2(son[u], 1);
    }
    depCnt[dep[u]]++;
    for (int v : g[u]) {
        if (v != son[u]) {
            effect(v);
        }
    }
    for (auto &q : queries[u]) {
        int id = q.first, k = q.second;
        ans[id] = depCnt[dep[u] + k];
    }
    if (keep == 0) {
        cancel(u);
    }
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        int father;
        cin >> father;
        if (father == 0) {
            root[i] = true;
        } else {
            g[father].push_back(i);
        }
    }

    for (int i = 1; i <= n; ++i) {
        if (root[i]) {
            dfs1(i, 0);
        }
    }

    cin >> m;
    for (int i = 1; i <= m; ++i) {
        int u, k;
        cin >> u >> k;
        int kfather = kAncestor(u, k);
        if (kfather != 0) {
            queries[kfather].push_back({i, k});
        }
    }

    for (int i = 1; i <= n; ++i) {
        if (root[i]) {
            dfs2(i, 0);
        }
    }

    for (int i = 1; i <= m; ++i) {
        if (ans[i] == 0) {
            cout << "0 ";
        } else {
            cout << ans[i] - 1 << ' ';
        }
    }
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
