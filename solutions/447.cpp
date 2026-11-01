#include <bits/stdc++.h>
using namespace std;
int t,x,y,k,l,minn;
string s;
int main(){
	cin>>t;
	while(t--){
		x=0,y=0,k=0,minn=INT_MAX;
		cin>>s;
		l=s.length();
		for(int i=0;i<l;i++){
			if(s[i]=='B'){
				y++;
				k+=x;
				minn=min(minn,x);
				x=0;
			}
			else x++;
		}
		k+=x;
		minn=min(minn,x);
		if(!y)cout<<0<<endl;
		else cout<<k-minn<<endl;
	}
	return 0;
}

