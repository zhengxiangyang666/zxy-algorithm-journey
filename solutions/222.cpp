#include<bits/stdc++.h>
#define int long long
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define endl '\n'
using namespace std;
int t,x,y,k,l,r,ans;
bool check(int a){
	rep(i,1,x)
		a-=a/y;
	return a<k;
}
void solve(){
	cin>>x>>y>>k;
	if(check(1e12)){
		cout<<"-1\n";
		return;
	}
	l=ans=0;
	r=1e12;
	while(l<=r){
		int mid=l+r>>1;
		if(check(mid)){
			l=mid+1;
			ans=mid;
		}
		else
			r=mid-1;
	}
	cout<<ans+1<<endl;
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>t;
	while(t--)
		solve(); 
	return 0;
}

