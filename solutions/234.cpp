#include<bits/stdc++.h>
#define mk make_pair
#define pb push_back
#define mod 998244353
#define int long long
using namespace std;
int a[250005];
int sum[250005];
void solve(){
    int n,q;
    cin>>n>>q;
    vector<int>ve;
    for(int i=1;i<=n;i++){
        cin>>a[i],sum[i]=sum[i-1]+a[i];
        if(i>1&&a[i]==a[i-1])ve.push_back(i-1);
    }
    while(q--){
        int l,r;
        cin>>l>>r;
        if((r-l+1)%3)puts("-1");
        else if((sum[r]-sum[l-1])%3)puts("-1");
        else{
            int x=lower_bound(ve.begin(),ve.end(),l)-ve.begin();
            int y=lower_bound(ve.begin(),ve.end(),r)-ve.begin();
            cout<<(x==y)+(r-l+1)/3<<'\n';
        }
    }
}
signed main(){
    int t=1;
    cin>>t;
    while(t--)solve();
    return 0;
}
