#include <bits/stdc++.h>
using namespace std;
using ld = long double;
ld x,y,vx,vy;
ld Y1,Y2,vy1,vy2;
ld x1,x2,vx1,vx2;
void solve() {
  cin>>x>>y>>vx>>vy>>Y1>>Y2>>vy1>>vy2>>x1>>x2>>vx1>>vx2;
  bool right=vx>0;
  vx=fabs(vx);
  ld t=(Y2-Y1)/(vy1+vy2);
  ld ansx=x,ansy=Y1+vy1*t;
    if(vx==0){
        cout<<setprecision(12)<<ansx<<' '<<ansy<<endl;
        return ;
    }
    if(vx1==0&&vx2==0){
        ld base=0;
        if(right){
            base=(x2-x)/vx;
            ld now=t;
            if(base>=t){
                ansx=t*vx+x;
              cout<<setprecision(12)<<ansx<<' '<<ansy<<endl;
            }
            else{
                now-=base;
                ld len=(x2-x1)/vx;
                int times=now/len;
                ld rem=fmodl(now,len);
                if(times%2==0){
                    ansx=x2-rem*vx;
                }
                else ansx=x1+rem*vx;
                 cout<<setprecision(12)<<ansx<<' '<<ansy<<endl;
                 return ;
                }
        }
        else{
            base=(x-x1)/vx;
            ld now=t;
            if(base>=t){
                ansx=x-t*vx;
              cout<<setprecision(12)<<ansx<<' '<<ansy<<endl;
            }
            else{
                now-=base;
                ld len=(x2-x1)/vx;
                int times=now/len;
                ld rem=fmodl(now,len);
                if(times%2==0){
                    ansx=x1+rem*vx;
                }
                else ansx=x2-rem*vx;
                 cout<<setprecision(12)<<ansx<<' '<<ansy<<endl;
                 return ;
                }
        }
    }
    else {
        ld nt=0;
        ld nowx=x;
        while(true){
            ld tt;
            if(right){
                if(vx<=vx2) tt=1e18;
                else tt=(x2+vx2*nt-nowx)/(vx-vx2);
            }
            else {
                if(vx<=vx1) tt=1e18;
                else tt=(nowx-(x1-vx1*nt))/(vx-vx1);
            }
            if(nt+tt>t) break;
            nt+=tt;
            nowx=right?x2+vx2*nt:x1-vx1*nt;
            right=!right;
        }
        ansx=nowx+(right?1.0:-1.0)*vx*(t-nt);
        cout<<setprecision(12)<<ansx<<' '<<ansy<<endl;
                 return ;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
