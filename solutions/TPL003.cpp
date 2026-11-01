#include <cstdio>

const int MAXN = 102;

int father[MAXN];
int dist[MAXN];
int n, m;

void prepare() {
    for (int i = 1; i <= n; i++) {
        father[i] = i;
        dist[i] = 0;
    }
}

int find(int i) {
    if (i != father[i]) {
        int tmp = father[i];
        father[i] = find(tmp);
        dist[i] += dist[tmp];
    }
    return father[i];
}

void unionSet(int l, int r, int v) {
    int lf = find(l), rf = find(r);
    if (lf != rf) {
        father[lf] = rf;
        dist[lf] = v + dist[r] - dist[l];
    }
}

bool check(int l, int r, int v) {
    if (find(l) == find(r)) {
        if ((dist[l] - dist[r]) != v) {
            return false;
        }
    }
    return true;
}

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        scanf("%d %d", &n, &m);
        n = n + 1;               // 扩展右端点，用于前缀和
        prepare();
        bool ans = true;
        for (int i = 1; i <= m; i++) {
            int l, r, v;
            scanf("%d %d %d", &l, &r, &v);
            r = r + 1;           // 闭区间 [l, r] 转为前缀和差值
            if (!check(l, r, v)) {
                ans = false;
            } else {
                unionSet(l, r, v);
            }
        }
        printf("%s\n", ans ? "true" : "false");
    }
    return 0;
}
