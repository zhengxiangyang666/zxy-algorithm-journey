#include <bits/stdc++.h>
using namespace std;

struct Node{
    double x,y;
    double operator*(const Node& o)const{return x*o.x+y*o.y;}
    double operator^(const Node& o)const{return x*o.y-y*o.x;}
    Node operator+(const Node& o)const{return {x+o.x,y+o.y};}
    Node operator-(const Node& o)const{return {x-o.x,y-o.y};}
};

int n;
vector<Node> p;

bool chk(double r){
    double r2=r*r;
    Node fl,fr;
    for(int i=0;i<n;i++){
        double u=p[i].x,v=p[i].y,A=u*u+v*v;
        if(r2>4*A) return 0;
        double x1,x2,y1,y2;
        if(u){
            double B=-v*r2,C=(0.25*r2-u*u)*r2,d=sqrt(B*B-4*A*C);
            y1=(-B+d)/(2*A); y2=(-B-d)/(2*A);
            x1=(r2/2-y1*v)/u; x2=(r2/2-y2*v)/u;
        }else{
            y1=y2=r2/(2*v);
            x1=sqrt(r2-y1*y1); x2=-x1;
        }
        Node l{x1,y1},rr{x2,y2};
        if((rr^l)>0) swap(l,rr);
        if(!i){ fl=l; fr=rr; continue; }
        if((fl^l)>0) fl=l;
        else if((rr^fl)>0) return 0;
        if((fr^fl)>0) return 0;
        if((rr^fr)>0) fr=rr;
    }
    return 1;
}

void solve(){
    int T; cin>>T;
    while(T--){
        cin>>n;
        p.resize(n);
        double hi=1e100;
        for(auto&q:p){
            cin>>q.x>>q.y;
            hi=min(hi,2*sqrt(q.x*q.x+q.y*q.y));
        }
        double lo=0;
        for(int t=0;t<80;t++){
            double mid=(lo+hi)/2;
            if(chk(mid)) lo=mid; else hi=mid;
        }
        cout<<fixed<<setprecision(9)<<lo<<"\n";
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
}
