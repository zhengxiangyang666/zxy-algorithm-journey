#include<bits/stdc++.h>	
using namespace std;
#define int long long
const int N=1e6;
int t;
int n;
int a[N],sump[N],summ[N];
signed main(){
	cin>>t;
	while(t--){
		cin>>n;
		for(int i=1;i<=2*n;i++){
			cin>>a[i];
		}
		for(int i=1;i<=2*n;i++){
			sump[i]=sump[i-1]+a[i];	//处理前k-1个人 
			summ[i]=summ[i-1]+a[i]*((i%2==0)?1:-1);	//处理第k个人 
		}
		for(int i=1;i<=n;i++){
			cout<<sump[2*n]-sump[2*n-i+1]-sump[i-1]+(summ[2*n-i+1]-summ[i-1])*((i%2==1)?1:-1)<<" ";
		}
		cout<<"\n";
	} 
	return 0;	//完结撒花 
}

