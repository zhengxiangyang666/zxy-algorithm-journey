#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N=1e7;
vector<bool> isp(N+1,true);
void f()
{
    isp[0]=isp[1]=false;
    for(int i=2;1LL*i*i<=N;i++)
	{
        if(isp[i])
		{
            for(int j=i*i;j<=N;j+=i)isp[j]=false;
        }
    }
}
vector<int> getp(int n) {
    vector<int> p;
    for (int i = 2; i * i <= n; ++i) {
        if (n % i == 0) {
            p.push_back(i);
            while (n % i == 0) n /= i;
        }
    }
    if (n > 1) p.push_back(n);
    return p;
}
void solve()
{
    int l, r, n;
    cin >> l >> r >> n;
    int sumcnt = r - l + 1;
    vector<int> p = getp(n);
    int sz = p.size();
    ll cnt_bad = 0;
    int q=n-1;
    while(!isp[q]) q--;
    int rr=min(r,q-1);
    if(l<=rr)
	{
    	sumcnt=rr-l+1;
	}
    else{
    	sumcnt=0;
	}
    if(l<=rr)
	{
        for(int mask = 1; mask < (1 << sz); ++mask)
		{
            ll cur = 1;
            int bits = 0;   
            for (int i = 0;  i < sz; ++i)
			{
                if (mask & (1 << i))
				{
                    cur *= p[i];
                    ++bits;
                }
            }
            ll cnt = rr / cur - (l - 1) / cur;
            if(bits&1) cnt_bad+=cnt;
            else cnt_bad-=cnt;
        }
    }
    ll ans=sumcnt+cnt_bad;
    vector<int> dp(n-q+1,1e9);
    dp[n-q]=0;
    for(int i=n-1;i>=q;i--)
	{
        for(int j=i+1;j<=n;j++)
		{
            dp[i-q]=min(dp[i-q],gcd(i,j)+dp[j-q]);
        }
    }
    for(int i=max(l,q);i<=r;i++)
	{
		ans+=dp[i-q];
	}
    cout<<ans<<"\n";
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    f();
    int T;
    cin >> T;
    while(T--)
	{
        solve();
    }
    return 0;
}
