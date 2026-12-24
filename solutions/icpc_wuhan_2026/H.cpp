#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef long double ld;
const int N=1e5+10;
const ld eps=1e-8L;
struct P{
    ld x,y;
    P operator +(P b){
        return {x+b.x,y+b.y};
    }
    P operator -(P b){
        return {x-b.x,y-b.y};
    }
    P operator *(ld t){
        return {x*t,y*t};
    }
};
struct line{
    ll a,b,c;
};
int n,tot,head,tail;
ll x[N],y[N],r[N];
line e[N],q[N];
P p[N];
ld cross(P a,P b){
    return a.x*b.y-a.y*b.x;
}
ld dot(P a,P b){
    return a.x*b.x+a.y*b.y;
}
ll det(line a,line b){
    return a.a*b.b-a.b*b.a;
}
int half(line a){
    return a.a>0 || (a.a==0 && a.b<=0);
}
bool cmp(line a,line b){
    if(half(a)!=half(b))return half(a)<half(b);
    ll d=det(a,b);
    if(d)return d>0;
    ll u=a.a?abs(a.a):abs(a.b),v=b.a?abs(b.a):abs(b.b);
    return (__int128)a.c*v<(__int128)b.c*u;
}
P meet(line a,line b){
    ld d=det(a,b);
    return {(ld)((__int128)a.c*b.b-(__int128)a.b*b.c)/d,
            (ld)((__int128)a.a*b.c-(__int128)a.c*b.a)/d};
}
bool out(line a,P b){
    return a.a*b.x+a.b*b.y-a.c>eps*hypotl(a.a,a.b);
}
int hpi(){
    sort(e,e+tot,cmp);
    int m=0;
    for(int i=0;i<tot;++i){
        if(m && det(e[m-1],e[i])==0 && half(e[m-1])==half(e[i]))continue;
        e[m++]=e[i];
    }
    head=0;tail=-1;
    for(int i=0;i<m;++i){
        while(tail-head>=1 && out(e[i],meet(q[tail-1],q[tail]))){
            --tail;
        }
        while(tail-head>=1 && out(e[i],meet(q[head],q[head+1]))){
            ++head;
        }
        if(tail>=head && det(q[tail],e[i])==0)return 0;
        q[++tail]=e[i];
    }
    while(tail-head>=2 && out(q[head],meet(q[tail-1],q[tail]))){
        --tail;
    }
    while(tail-head>=2 && out(q[tail],meet(q[head],q[head+1]))){
        ++head;
    }
    if(tail-head<2)return 0;
    m=0;
    for(int i=head;i<=tail;++i){
        int j=(i==tail?head:i+1);
        if(det(q[i],q[j])==0)return 0;
        p[m++]=meet(q[i],q[j]);
    }
    return m;
}
ld area(P a,P b,ld R){
    P v=b-a;
    ld A=dot(v,v);
    if(A<eps*eps)return 0;
    ld t[4]={0,1},mid=-dot(a,v)/A;
    P foot=a+v*mid;
    ld D=R*R-dot(foot,foot);
    int m=2;
    if(D>=0){
        ld z=sqrtl(D/A);
        ld u=mid-z,w=mid+z;
        if(u>0 && u<1)t[m++]=u;
        if(w>0 && w<1)t[m++]=w;
    }
    sort(t,t+m);
    ld ans=0;
    for(int i=0;i+1<m;++i){
        P u=a+v*t[i],w=a+v*t[i+1];
        P mid=a+v*((t[i]+t[i+1])/2);
        if(dot(mid,mid)<=R*R)ans+=cross(u,w)/2;
        else ans+=R*R*atan2l(cross(u,w),dot(u,w))/2;
    }
    return ans;
}
int main(){
    scanf("%d",&n);
    for(int i=0;i<n;++i){
        ld a,b,c;
        scanf("%Lf%Lf%Lf",&a,&b,&c);
        x[i]=llroundl(a*1000);
        y[i]=llroundl(b*1000);
        r[i]=llroundl(c*1000);
    }
    for(int i=1;i<n;++i){
        ll a=x[i]-x[0],b=y[i]-y[0];
        ll c=a*a+b*b+r[0]*r[0]-r[i]*r[i];
        e[tot++]={2*a,2*b,c};
    }
    e[tot++]={1,0,10000000-x[0]};
    e[tot++]={-1,0,10000000+x[0]};
    e[tot++]={0,1,10000000-y[0]};
    e[tot++]={0,-1,10000000+y[0]};
    int m=hpi();
    ld ans=0;
    for(int i=0;i<m;++i){
        P a=p[i],b=p[(i+1)%m];
        ans+=cross(a,b)/2-area(a,b,r[0]);
    }
    printf("%.12Lf\n",max((ld)0,ans)/1000000);
    return 0;
}
