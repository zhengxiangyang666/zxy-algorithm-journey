#include <cstdio>

const int MAXN = 50001;

int father[MAXN];
int dist[MAXN];   // 0:同类, 1:吃根, 2:被根吃
int stack[MAXN];  // 用于迭代路径压缩

int n, k, ans;

void prepare() {
    ans = 0;
    for (int i = 1; i <= n; ++i) {
        father[i] = i;
        dist[i] = 0;
    }
}

// 迭代 find，路径压缩并更新 dist
int find(int x) {
    int top = 0;
    while (father[x] != x) {
        stack[top++] = x;
        x = father[x];
    }
    // x 现在是根
    int root = x;
    // 回溯路径，压缩并更新 dist
    while (top > 0) {
        int cur = stack[--top];
        int parent = father[cur];
        dist[cur] = (dist[cur] + dist[parent]) % 3;
        father[cur] = root;
    }
    return root;
}

void unionSet(int op, int l, int r) {
    int lf = find(l), rf = find(r);
    if (lf != rf) {
        int v = (op == 1 ? 0 : 1);
        father[lf] = rf;
        // dist[lf] = (dist[r] - dist[l] + v + 3) % 3
        dist[lf] = ((dist[r] - dist[l] + v) % 3 + 3) % 3;
    }
}

bool check(int op, int l, int r) {
    if (l > n || r > n || (op == 2 && l == r)) {
        return false;
    }
    if (find(l) == find(r)) {
        if (op == 1) {
            if (dist[l] != dist[r]) {
                return false;
            }
        } else { // op == 2
            if ((dist[l] - dist[r] + 3) % 3 != 1) {
                return false;
            }
        }
    }
    return true;
}

int main() {
    scanf("%d %d", &n, &k);
    prepare();
    for (int i = 1; i <= k; ++i) {
        int op, l, r;
        scanf("%d %d %d", &op, &l, &r);
        if (!check(op, l, r)) {
            ++ans;
        } else {
            unionSet(op, l, r);
        }
    }
    printf("%d\n", ans);
    return 0;
}
