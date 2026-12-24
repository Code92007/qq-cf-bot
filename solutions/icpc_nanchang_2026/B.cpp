#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 i128;
typedef pair<int,int> P;
const int N=2e5+5;
int n,k,u,v,w,rt,at[N];
ll a[N],b[N],g[N],h[N],ans;
P p[N];
mt19937 rng(5616);

ll bin(int x){
    return 1ll*x*(x-1)/2;
}

struct node{
    int l,r,sz,len;
    unsigned pri;
    ll sum,tag;
} e[N];

void add(int x,ll d){
    if(!x)return;
    e[x].sum+=e[x].len*d;
    e[x].tag+=d;
}

void down(int x){
    if(!e[x].tag)return;
    add(e[x].l,e[x].tag);
    add(e[x].r,e[x].tag);
    e[x].tag=0;
}

void up(int x){
    e[x].sz=e[e[x].l].sz+e[e[x].r].sz+e[x].len;
}

int merge(int x,int y){
    if(!x || !y)return x+y;
    if(e[x].pri<e[y].pri){
        down(x);
        e[x].r=merge(e[x].r,y);
        up(x);
        return x;
    }
    down(y);
    e[y].l=merge(x,e[y].l);
    up(y);
    return y;
}

void split(int x,int k,int &l,int &r){
    if(!x){
        l=r=0;
        return;
    }
    down(x);
    int t=e[e[x].l].sz;
    if(k<=t){
        r=x;
        split(e[x].l,k,l,e[x].l);
    }
    else{
        l=x;
        split(e[x].r,k-t-e[x].len,e[x].r,r);
    }
    up(x);
}

int rankof(ll val,ll c){
    int t=0;
    for(int x=rt;x;){
        down(x);
        int i=t+e[e[x].l].sz,d=e[x].len;
        ll z=e[x].sum-c*(bin(i+d)-bin(i));
        if(z<val*d)x=e[x].l;
        else t=i+d,x=e[x].r;
    }
    return t;
}

int get(int i,int &l){
    l=0;
    int x=rt;
    while(true){
        down(x);
        int t=l+e[e[x].l].sz;
        if(i<t)x=e[x].l;
        else if(i>=t+e[x].len)l=t+e[x].len,x=e[x].r;
        else{
            l=t;
            return x;
        }
    }
}

void pool(int i){
    int l,z;
    int x=get(i,l),r=l+e[x].len;
    ll sum=e[x].sum;
    while(true){
        if(l){
            int y=get(l-1,z);
            if((i128)e[y].sum*(r-l)<=(i128)sum*e[y].len){
                sum+=e[y].sum;
                l=z;
                continue;
            }
        }
        if(r<e[rt].sz){
            int y=get(r,z);
            if((i128)e[y].sum*(r-l)>=(i128)sum*e[y].len){
                sum+=e[y].sum;
                r+=e[y].len;
                continue;
            }
        }
        break;
    }
    if(r-l==e[x].len)return;
    int left,mid,right;
    split(rt,l,left,mid);
    split(mid,r-l,mid,right);
    e[x]={0,0,r-l,r-l,(unsigned)rng(),sum,0};
    rt=merge(merge(left,x),right);
}

void build(){
    rt=0;
    for(int i=1,j;i<=w;i=j){
        ll t=p[i].first,c=2*t-3;
        j=i;
        while(j<=w && p[j].first==t){
            ll y=p[j].second+2*t-2-(j-i);
            int l,r,d=rankof(y,c);
            split(rt,d,l,r);
            add(r,c);
            e[j]={0,0,1,1,(unsigned)rng(),y+c*d,0};
            rt=merge(merge(l,j),r);
            at[j]=d;
            ++j;
        }
        for(int k=i;k<j;++k){
            pool(at[k]);
        }
    }
    for(int l=0;l<w;){
        int z,x=get(l,z),d=e[x].len;
        for(int i=1;i<=d;++i){
            g[l+i]=g[l]+(i128)e[x].sum*i/d;
        }
        l+=d;
    }
    for(int i=1;i<=w;++i){
        g[i]+=bin(i);
    }
}

void combine(int l,int r,int x,int y){
    if(l>r)return;
    int m=(l+r)/2,t=max(x,m-v);
    ll res=LLONG_MIN;
    for(int i=t;i<=min(y,m);++i){
        int j=m-i;
        ll cur=g[i]+b[j]-bin(j);
        if(cur>res)res=cur,t=i;
    }
    h[m]=res-bin(m)+2ll*n*m;
    combine(l,m-1,x,t);
    combine(m+1,r,t,y);
}

void calc(int l,int r,int x,int y){
    if(l>r)return;
    int m=(l+r)/2,t=x;
    ll res=0;
    for(int i=x;i<=y;++i){
        ll cur=h[i]-3ll*m*i;
        if(i==x || cur>res)res=cur,t=i;
    }
    ans=max(ans,res+a[m]+2ll*m*(n-m));
    calc(l,m-1,t,y);
    calc(m+1,r,x,t);
}

void sol(){
    scanf("%d%d",&n,&k);
    u=v=w=0;
    for(int i=1;i<=n;++i){
        int x,y;
        scanf("%d%d",&x,&y);
        int t=min(k,y-1);
        if(!t)a[++u]=x;
        else if(t==1)b[++v]=x;
        else p[++w]={t,x};
    }
    sort(a+1,a+u+1,greater<ll>());
    sort(b+1,b+v+1,greater<ll>());
    sort(p+1,p+w+1,greater<P>());
    for(int i=1;i<=u;++i){
        a[i]+=a[i-1];
    }
    for(int i=1;i<=v;++i){
        b[i]+=b[i-1];
    }
    build();
    combine(0,v+w,0,w);
    ans=0;
    calc(0,u,0,v+w);
    int j=v;
    for(int i=0;i<=u;++i){
        auto f=[&](int j){
            return a[i]+2ll*i*(n-i)+g[w]-bin(w)+b[j]-2*bin(j)
                -1ll*j*w+2ll*n*(j+w)-3ll*i*(j+w)
                +1ll*(v-j)*(j+w-2*i);
        };
        while(j && f(j-1)>=f(j)){
            --j;
        }
        ans=max(ans,f(j));
    }
    printf("%lld\n",ans);
}

int main(){
    int T;
    scanf("%d",&T);
    while(T--){
        sol();
    }
    return 0;
}
