#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
using i64 = long long;
int l,w,h,n,p,q,r;
const int MOD=1e9+7;
struct point{ int x,y,z; };
bool cmpx(point a,point b){ return a.x<b.x; }
bool cmpy(point a,point b){ return a.y<b.y; }
bool cmpz(point a,point b){ return a.z<b.z; }
void solve() {
    cin>>l>>w>>h>>p>>q>>r;
    cin>>n;
    vector<point> a(n);
    for(int i=0;i<n;i++) cin>>a[i].x>>a[i].y>>a[i].z;
    i64 tot=(i64)(p+1)*(q+1)*(r+1);
    if(tot>n||n%tot!=0){ cout<<0<<endl; return; }
    i64 ans=1;
    int sz,len,cur;
    len=n/(p+1);
    sort(a.begin(),a.end(),cmpx);
    for(int i=0;i<p;i++){
        cur=(i+1)*len;
        int gap=a[cur].x-a[cur-1].x;
        ans=ans*gap%MOD;
    }
    sz=n/(p+1); len=n/((p+1)*(q+1));
    vector<int> loy(q,1), hiy(q,w-1);
    for(int b=0;b<p+1;b++){
        int lb=b*sz;
        sort(a.begin()+lb,a.begin()+lb+sz,cmpy);
        for(int i=0;i<q;i++){
            cur=lb+(i+1)*len-1;
            loy[i]=max(loy[i],a[cur].y);
            hiy[i]=min(hiy[i],a[cur+1].y-1);
        }
    }
    for(int i=0;i<q;i++){
        int width=hiy[i]-loy[i]+1;
        if(width<=0){ cout<<0<<endl; return; }
        ans=ans*width%MOD;
    }

    sz=n/((p+1)*(q+1)); len=n/((p+1)*(q+1)*(r+1));
    vector<int> loz(r,1), hiz(r,h-1);
    for(int b=0;b<(p+1)*(q+1);b++){
        int lb=b*sz;
        sort(a.begin()+lb,a.begin()+lb+sz,cmpz);
        for(int i=0;i<r;i++){
            cur=lb+(i+1)*len-1;
            loz[i]=max(loz[i],a[cur].z);
            hiz[i]=min(hiz[i],a[cur+1].z-1);
        }
    }
    for(int i=0;i<r;i++){
        int width=hiz[i]-loz[i]+1;
        if(width<=0){ cout<<0<<endl; return; }
        ans=ans*width%MOD;
    }

    cout<<ans<<endl;
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int t; cin >> t;
    while (t--) solve();
    return 0;
}
