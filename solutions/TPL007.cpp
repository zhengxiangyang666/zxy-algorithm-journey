#include <cstdio>

const int MAXN = 1005;

int father[MAXN];
int enemy[MAXN];
int n, m;

void prepare() {
    for (int i = 1; i <= n; ++i) {
        father[i] = i;
        enemy[i] = 0;
    }
}

int find(int x) {
    if (father[x] != x) {
        father[x] = find(father[x]);
    }
    return father[x];
}

void unionSet(int a, int b) {
    int fa = find(a), fb = find(b);
    if (fa != fb) {
        father[fa] = fb;
    }
}

int main() {
    scanf("%d %d", &n, &m);
    prepare();
    char op[2];
    int l, r;
    for (int i = 0; i < m; ++i) {
        scanf("%s %d %d", op, &l, &r);
        if (op[0] == 'F') {
            unionSet(l, r);
        } else { // 'E'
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
    int ans = 0;
    for (int i = 1; i <= n; ++i) {
        if (father[i] == i) ++ans;
    }
    printf("%d\n", ans);
    return 0;
}
