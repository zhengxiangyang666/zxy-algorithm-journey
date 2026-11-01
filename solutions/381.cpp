#include<bits/stdc++.h>
#define int long long
const int mod = 1e9 + 7;
using namespace std;
int t,k,n;
int f[300005];
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    f[0] = f[1] = 1;
    for(int i=2;i<=3e5;i++)
    {
        f[i] = (f[i-1] + f[i-2] * (i-1) % mod * 2 % mod) % mod;
    }
    cin >> t;
    while(t--)
    {
        cin >> n >> k;
        while(k--)
        {
            int a,b;
            cin >> a >> b;
            n--;
            if(a != b)n--;
        }
        cout<<f[n]<<'\n';
    }
    return 0;
}

