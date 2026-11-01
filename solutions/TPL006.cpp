#include <cstdio>
#include <algorithm>
#include <vector>

const int MAXN = 20005;
const int MAXM = 100005;

int father[MAXN];
int enemy[MAXN];

int n, m;

struct Edge {
    int l, r, v;
};

std::vector<Edge> edges;

void prepare() {
    for (int i = 1; i <= n; ++i) {
        father[i] = i;
        enemy[i] = 0;
    }
}

int find(int x) {
    if (father[x] != x) {
        father[x] = find(father[x]); // 路径压缩
    }
    return father[x];
}

void unionSet(int a, int b) {
    int fa = find(a), fb = find(b);
    if (fa != fb) {
        father[fa] = fb;
    }
}

bool same(int a, int b) {
    return find(a) == find(b);
}

int compute() {
    // 按仇恨值降序排序
    std::sort(edges.begin(), edges.end(), [](const Edge &a, const Edge &b) {
        return a.v > b.v;
    });
    
    int ans = 0;
    for (const auto &e : edges) {
        int l = e.l, r = e.r, v = e.v;
        if (same(l, r)) {
            ans = v;
            break;
        } else {
            if (enemy[l] == 0) {
                enemy[l] = r;
            } else {
                unionSet(enemy[l], r);
            }
            if (enemy[r] == 0) {
                enemy[r] = l;
            } else {
                unionSet(l, enemy[r]);
            }
        }
    }
    return ans;
}

int main() {
    scanf("%d %d", &n, &m);
    prepare();
    edges.resize(m);
    for (int i = 0; i < m; ++i) {
        scanf("%d %d %d", &edges[i].l, &edges[i].r, &edges[i].v);
    }
    printf("%d\n", compute());
    return 0;
}
