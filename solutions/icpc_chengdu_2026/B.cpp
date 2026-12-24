#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<ll,ll> P;
const int N=40,M=10;
ll n,x,y,L,W,A,B,C,t,H,cut[M];
P pt[N],seg[N];
int pc,sc,cc;
ll fold(ll x){
    x%=W;
    if(x<0)x+=W;
    return (x<=L?x:W-x)+1;
}
ll divfloor(ll x,ll y){
    ll q=x/y;
    if(x%y<0)--q;
    return q;
}
void split(ll a,int d){
    ll b=a+d*H;
    for(ll k=divfloor(min(a,b),L);k<=divfloor(max(a,b),L);++k){
        ll h=(k*L-a)*d;
        if(h>0 && h<H)cut[cc++]=h;
    }
}
void add(P a,P b,ll len){
    ll v=A*a.first+B*a.second+C;
    if(!len){
        if(!v)pt[pc++]=a;
        return;
    }
    ll dx=(b.first-a.first)/len,dy=(b.second-a.second)/len;
    ll d=A*dx+B*dy;
    if(!d){
        if(!v)seg[sc++]={min(a.first,b.first),max(a.first,b.first)};
        return;
    }
    if((-v)%d)return;
    ll h=(-v)/d;
    if(h>=0 && h<=len)pt[pc++]={a.first+h*dx,a.second+h*dy};
}
ll query(){
    pc=sc=0;
    H=min(t,W-1);
    for(int dx=-1;dx<=1;dx+=2){
        for(int dy=-1;dy<=1;dy+=2){
            ll a=x-1,b=y-1+dy*t;
            cc=0;cut[cc++]=0;cut[cc++]=H;
            split(a,dx);
            split(b,-dy);
            sort(cut,cut+cc);
            cc=unique(cut,cut+cc)-cut;
            if(cc==1)add({fold(a),fold(b)},{fold(a),fold(b)},0);
            for(int i=0;i+1<cc;++i){
                ll l=cut[i],r=cut[i+1];
                add({fold(a+dx*l),fold(b-dy*l)},
                    {fold(a+dx*r),fold(b-dy*r)},r-l);
            }
        }
    }
    sort(seg,seg+sc);
    int m=0;
    for(int i=0;i<sc;++i){
        if(m && seg[i].first<=seg[m-1].second+1){
            seg[m-1].second=max(seg[m-1].second,seg[i].second);
        }
        else seg[m++]=seg[i];
    }
    ll ans=0;
    for(int i=0;i<m;++i){
        ans+=seg[i].second-seg[i].first+1;
    }
    sort(pt,pt+pc);
    pc=unique(pt,pt+pc)-pt;
    for(int i=0;i<pc;++i){
        bool ok=true;
        for(int j=0;j<m;++j){
            if(seg[j].first<=pt[i].first && pt[i].first<=seg[j].second)ok=false;
        }
        if(ok)++ans;
    }
    return ans;
}
int main(){
    int T;
    scanf("%d",&T);
    while(T--){
        int q;
        scanf("%lld%lld%lld%d",&n,&x,&y,&q);
        L=n-1;W=2*L;
        while(q--){
            scanf("%lld%lld%lld%lld",&A,&B,&C,&t);
            printf("%lld\n",query());
        }
    }
    return 0;
}
