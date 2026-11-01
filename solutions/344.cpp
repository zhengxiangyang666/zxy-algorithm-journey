#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=1014514;
int x[N],y[N];
struct node{
    int x,i;
}dx[N],dy[N];
bool cmp(node a,node b){
    return a.x<b.x;
}
bool xsmall[N],ysmall[N];

signed main(){
    int t;
    cin>>t;
    while(t--){
        int n;
        cin>>n;
        for(int i=1;i<=n;i++){
            cin>>x[i]>>y[i];
            dx[i].x=x[i];
            dy[i].x=y[i];
            dx[i].i=dy[i].i=i;
        }
        sort(dx+1,dx+n+1,cmp);
        sort(dy+1,dy+n+1,cmp);
        for(int i=1;i<=n/2;i++){
            xsmall[dx[i].i]=true;
            ysmall[dy[i].i]=true;
        }
        for(int i=n/2+1;i<=n;i++){
            xsmall[dx[i].i]=false;
            ysmall[dy[i].i]=false;
        }

        vector<int> xsys, xbys, xsyb, xbyb;
        for(int i=1;i<=n;i++){
            if(xsmall[i] && ysmall[i]) xsys.push_back(i);
            if(!xsmall[i] && ysmall[i]) xbys.push_back(i);
            if(xsmall[i] && !ysmall[i]) xsyb.push_back(i);
            if(!xsmall[i] && !ysmall[i]) xbyb.push_back(i);
        }

        for(int i=0;i<xsys.size();i++){
            cout<<xsys[i]<<" "<<xbyb[i]<<endl;
        }
        for(int i=0;i<xsyb.size();i++){
            cout<<xsyb[i]<<" "<<xbys[i]<<endl;
        }
    }
    return 0;
}
