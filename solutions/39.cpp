#include<bits/stdc++.h>
using namespace std;
typedef pair<int,int> pii;
int T;
int n,m,d[105];
inline int get(int x,int y){
	cout<<"? "<<x<<" "<<y<<endl;
	int a;
	cin>>a;
	return a;
}
inline int get(pii a){
	return get(a.first,a.second);
}
void add(pii &a,int x,int y){
	a.first+=x;
	a.second+=y;
}
int main(){
	cin>>T;
	while(T--){
		cin>>n>>m;
		d[1]=get(1,1);
		pii a,b;
		if(d[1]<n)a={d[1]+1,1};
		else a={n,d[1]-n+2};
		if(d[1]<m)b={1,d[1]+1};
		else b={d[1]-m+2,m};
		d[2]=get(a);
		d[3]=get(b);
		d[2]/=2;d[3]/=2;
		add(a,-d[2],d[2]);
		add(b,d[3],-d[3]);
		int f=get(a);
		if(f==0){
			cout<<"! "<<a.first<<" "<<a.second<<endl;
		}
		else{
			cout<<"! "<<b.first<<" "<<b.second<<endl;
		}
		
	}
	return 0;
}

