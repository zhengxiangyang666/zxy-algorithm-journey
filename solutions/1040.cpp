#include<bits/stdc++.h>
using namespace std;
typedef long long i64;

void solve(){
    i64 xl,yl,xr,yr,x1,y1,x2,y2;
    cin>>xl>>yl>>xr>>yr>>x1>>y1>>x2>>y2;
    bool hit=false;
    i64 xlo=min(x1,x2),xhi=max(x1,x2);
    i64 ylo=min(y1,y2),yhi=max(y1,y2);
    if(x1==x2){
        if(xl<=x1&&x1<=xr&&ylo<=yr&&yl<=yhi) hit=true;
    } else if(y1==y2){
        if(yl<=y1&&y1<=yr&&xlo<=xr&&xl<=xhi) hit=true;
    } else {
        if(xl<=x1&&x1<=xr&&yl<=y1&&y1<=yr) hit=true;
        long double k=(long double)(y2-y1)/(x2-x1);
        long double b=y1-k*x1;
        long double eps=1e-9;
        if(xlo<=xl&&xl<=xhi){
            long double ye=k*xl+b;
            if(yl-eps<=ye&&ye<=yr+eps) hit=true;
        }
        if(xlo<=xr&&xr<=xhi){
            long double ye=k*xr+b;
            if(yl-eps<=ye&&ye<=yr+eps) hit=true;
        }
        if(ylo<=yl&&yl<=yhi){
            long double xe=(yl-b)/k;
            if(xl-eps<=xe&&xe<=xr+eps) hit=true;
        }
        if(ylo<=yr&&yr<=yhi){
            long double xe=(yr-b)/k;
            if(xl-eps<=xe&&xe<=xr+eps) hit=true;
        }
    }
    cout<<(hit?"STOP":"OK")<<"\n";
}
int main(){ ios::sync_with_stdio(false);cin.tie(0); int T;cin>>T;while(T--)solve(); return 0; }
