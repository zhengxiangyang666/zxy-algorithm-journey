#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>

const int MAXN = 30001;

int father[MAXN];
int dist[MAXN];     // 到根节点的距离（前面的战舰数量）
int size[MAXN];     // 集合大小
int stack[MAXN];    // 用于路径压缩的栈

void prepare() {
    for (int i = 1; i <= 30000; i++) {
        father[i] = i;
        dist[i] = 0;
        size[i] = 1;
    }
}

// 迭代 find，路径压缩并更新 dist
int find(int i) {
    int top = 0;
    while (i != father[i]) {
        stack[top++] = i;
        i = father[i];
    }
    // i 现在是根节点
    // 路径压缩，从栈顶到栈底依次处理
    while (top > 0) {
        int x = stack[--top];
        int parent = father[x];
        father[x] = i;
        dist[x] += dist[parent];
    }
    return i;
}

void unionSet(int l, int r) {
    int lf = find(l);
    int rf = find(r);
    if (lf != rf) {
        father[lf] = rf;
        dist[lf] = size[rf];     // lf 的根接到 rf 的末尾，距离增加 size[rf]
        size[rf] += size[lf];
    }
}

int query(int l, int r) {
    if (find(l) != find(r)) {
        return -1;
    }
    return abs(dist[l] - dist[r]) - 1;
}

int main() {
    prepare();
    int t;
    scanf("%d", &t);
    char op[2];
    int l, r;
    while (t--) {
        scanf("%s %d %d", op, &l, &r);
        if (op[0] == 'M') {
            unionSet(l, r);
        } else {
            printf("%d\n", query(l, r));
        }
    }
    return 0;
}
