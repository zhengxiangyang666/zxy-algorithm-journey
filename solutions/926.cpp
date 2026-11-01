
#include <bits/stdc++.h>
#define ll long long
using namespace std;
void solve()
{
    ll n, sum = 0,up=0,down=0;
    cin >> n;
    vector<ll> a(n);
    for (auto &i : a)
    {
        cin >> i;
        i *= 1000000;
        sum += i;
        up++, down++;
        if(i==0)
            down--;
        if (i == 100 * 1000000)
            up--;
    }
    ll maxup = 499999, maxdown = 500000;
    ll tar = 100 * 1000000;
    ll now = sum - tar;
    for (auto &i : a)
    {
        if(now==0)
        continue;
        if(now>0)
        {
            if(i!=0)
            {
                i -= min(now, maxdown);
                now -= min(now, maxdown);
            }
        }
        else
        {
            if (i != 100 * 1000000)
            {
                i += min(-now, maxup);
                now += min(-now, maxup);
            }
        }
    }
    if(now!=0)
    {
        cout << "No\n";
        return;
    }
    cout << "Yes\n";
    for (auto &i : a)
    {
        cout << i << ' ';
    }
    cout << '\n';
    return;
}

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T=1;
    cin >> T;
    while (T--)
    {
        solve();
    }
    return 0;
}

