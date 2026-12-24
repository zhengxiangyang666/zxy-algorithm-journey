#include <bits/stdc++.h>
using namespace std;

const int P = 31;

int a[605], b[605];
int id[32][32];

int pw(int x, int e) {
    int r = 1;
    while (e) {
        if (e & 1) r = r * x % P;
        x = x * x % P;
        e >>= 1;
    }
    return r;
}

void init() {
    for (int k = 1; k <= 600; k++) {
        a[k] = (k - 1) / 30 + 1;
        b[k] = (k - 1) % 30 + 1;
        id[a[k]][b[k]] = k;
    }
}

void solve() {
    init();
    string op;
    cin >> op;
    if (op == "send") {
        int k;
        cin >> k;
        for (int x = 0; x < 30; x++) {
            int y = (a[k] * x + b[k]) % P;
            cout << x * P + y + 1;
            cout << (x == 29 ? '\n' : ' ');
        }
    } else {
        int n1, n2;
        cin >> n1 >> n2;
        int x1 = (n1 - 1) / P, y1 = (n1 - 1) % P;
        int x2 = (n2 - 1) / P, y2 = (n2 - 1) % P;
        int u = (y1 - y2 + P) % P * pw((x1 - x2 + P) % P, P - 2) % P;
        int v = (y1 - u * x1 % P + P) % P;
        cout << id[u][v] << "\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
