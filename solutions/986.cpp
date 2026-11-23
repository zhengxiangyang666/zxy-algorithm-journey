#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

int par(int x)
{
    int c = 0;
    while (x) {
        c ^= 1;
        x &= x - 1;
    }
    return c;
}

int ask(string t)
{
    cout << "? " << t << endl;
    int x;
    cin >> x;
    return x;
}

void solve()
{
    int n;
    cin >> n;
    int N = 1 << n;
    i64 sum = 0;
    for (int a = 1; a < N; a++) {
        string t(N, '0');
        for (int j = 0; j < N; j++) {
            if (par(a & j)) t[j] = '1';
        }
        sum += ask(t);
        for (int j = 0; j < N; j++) t[j] ^= 1;
        sum += ask(t);
    }
    cout << "! " << sum / ((3 << (n - 1)) - 1) << endl;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
