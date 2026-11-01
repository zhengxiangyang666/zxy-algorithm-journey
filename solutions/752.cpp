#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

int A[4][4], B[4][4];

int judge(int x, int y) {
    if (x == y) return 0;
    if (x == 1 && y == 3) return 1;
    if (x == 3 && y == 1) return 2;
    return (x > y) ? 1 : 2;
}

void solve() {
    i64 k;
    int a, b;
    cin >> k >> a >> b;

    for (int i = 1; i <= 3; ++i)
        for (int j = 1; j <= 3; ++j)
            cin >> A[i][j];
    for (int i = 1; i <= 3; ++i)
        for (int j = 1; j <= 3; ++j)
            cin >> B[i][j];

    int vis[4][4] = {};
    i64 preA[4][4] = {}, preB[4][4] = {};

    int x = a, y = b;
    i64 step = 0;
    i64 totalA = 0, totalB = 0;

    while (!vis[x][y]) {
        vis[x][y] = 1;
        preA[x][y] = totalA;
        preB[x][y] = totalB;

        int win = judge(x, y);
        if (win == 1) ++totalA;
        else if (win == 2) ++totalB;

        ++step;
        if (step == k) {
            cout << totalA << ' ' << totalB << endl;
            return;
        }

        int nx = A[x][y], ny = B[x][y];
        x = nx;
        y = ny;
    }

    int cx = a, cy = b;
    i64 beforeLen = 0, beforeA = 0, beforeB = 0;
    while (!(cx == x && cy == y)) {
        int win = judge(cx, cy);
        if (win == 1) ++beforeA;
        else if (win == 2) ++beforeB;
        ++beforeLen;
        int nx = A[cx][cy], ny = B[cx][cy];
        cx = nx;
        cy = ny;
    }

    i64 cycleLen = 0, cycleA = 0, cycleB = 0;
    cx = x;
    cy = y;
    do {
        int win = judge(cx, cy);
        if (win == 1) ++cycleA;
        else if (win == 2) ++cycleB;
        ++cycleLen;
        int nx = A[cx][cy], ny = B[cx][cy];
        cx = nx;
        cy = ny;
    } while (!(cx == x && cy == y));

    i64 remain = k - beforeLen;
    i64 cycles = remain / cycleLen;
    i64 rem = remain % cycleLen;

    i64 ansA = beforeA + cycles * cycleA;
    i64 ansB = beforeB + cycles * cycleB;

    cx = x;
    cy = y;
    for (i64 i = 0; i < rem; ++i) {
        int win = judge(cx, cy);
        if (win == 1) ++ansA;
        else if (win == 2) ++ansB;
        int nx = A[cx][cy], ny = B[cx][cy];
        cx = nx;
        cy = ny;
    }

    cout << ansA << ' ' << ansB << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
