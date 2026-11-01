#include<bits/stdc++.h>
using namespace std;
int T;
int n,k;
const int N=1e5+10;
int a[N];
void work(){
	cin>>n>>k;
	for(int i=1;i<=n;i++) cin>>a[i];
	sort(a+1,a+n+1);
	int m=n-k;
	if(m%2==0) printf("%d\n",a[m/2+k+1]-a[m/2]+1);
	else printf("%d\n",a[(m+1)/2+k]-a[(m+1)/2]+1);
}
int main(){
	cin>>T;
	while(T--) work();
	return 0;
}

