#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int MASK = (1 << 6) - 1;
const int MAXS = MASK + 1;
const ll NEG = -(1LL << 60);

struct node
{
    ll v[MAXS][MAXS];
    node()
    {
        for (int i = 0; i < MAXS; i++)
            for (int j = 0; j < MAXS; j++)
                v[i][j] = NEG;
    }
    node operator*(const node& B) const
    {
        node C;
        for (int mm = 0; mm < MAXS; mm++)
            for (int kk = 0; kk < MAXS; kk++)
            {
                if (v[mm][kk] == NEG)
                    continue;
                for (int nn = 0; nn < MAXS; nn++)
                {
                    if (B.v[kk][nn] == NEG)
                        continue;
                    C.v[mm][nn] = max(C.v[mm][nn], v[mm][kk] + B.v[kk][nn]);
                }
            }
        return C;
    }
};

node matpow(node res, node base, ll e)
{
    while (e)
    {
        if (e & 1)
            res = res * base;
        base = base * base;
        e >>= 1;
    }
    return res;
}

void solve()
{
    int n;
    ll m, k, r;
    cin >> n >> m >> k >> r;
    vector<ll> a(n), c(n);
    for (int i = 0; i < n; i++)
        cin >> a[i] >> c[i];
    int full = (1 << n) - 1;

    node w;
    for (int mm = 0; mm <= full; mm++)
        for (int nn = 0; nn <= full; nn++)
        {
            ll damage = 0, sumc = 0;
            for (int kk = 0; kk < n; kk++)
            {
                int aa = (nn >> kk) & 1, b = (mm >> kk) & 1;
                damage += a[kk] * aa;
                if (aa)
                    sumc += aa * c[kk] + k * b;
            }
            if (sumc <= m)
                w.v[mm][nn] = damage;
        }

    node vec;
    for (int i = 0; i < MAXS; i++)
        vec.v[i][i] = 0;
    vec = matpow(vec, w, r);

    ll ans = 0;
    for (int i = 0; i <= full; i++)
        ans = max(ans, vec.v[0][i]);
    cout << ans << '\n';
}

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T;
    cin >> T;
    while (T--)
    {
        solve();
    }
    return 0;
}
