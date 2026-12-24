#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2e5+5;
int n,q,a[N];

struct info{
    ll sum;
    int h,x;
};

info merge(info a,info b){
    if(!a.sum)return b;
    if(!b.sum)return a;
    int h=max(a.h,b.h),x=-1;
    if(a.x>=0 && b.x>=0){
        int y=(b.x-a.sum)&((1ll<<b.h)-1);
        if(!((a.x^y)&((1<<min(a.h,b.h))-1)))x=a.h>=b.h?a.x:y;
    }
    return {a.sum+b.sum,h,x};
}

void shift(info &s,int d){
    s.h+=d;
    if(d>=0){
        s.sum<<=d;
        if(s.x>=0)s.x<<=d;
    }
    else{
        s.sum>>=-d;
        if(s.x>=0)s.x>>=-d;
    }
}

struct segtree{
    struct node{
        int l,r,sg,d;
        info v[2];
    }e[N*4];
    #define ls(p) ((p)*2)
    #define rs(p) ((p)*2+1)

    void pushup(int p){
        for(int j=0;j<2;++j){
            e[p].v[j]=merge(e[ls(p)].v[j],e[rs(p)].v[j]);
        }
    }

    void apply(int p,int sg,int d){
        node &z=e[p];
        if(sg<0)swap(z.v[0],z.v[1]);
        int k=sg==1?d:d-30;
        shift(z.v[0],k);shift(z.v[1],-k);
        z.sg*=sg;
        z.d=sg*z.d+d;
    }

    void pushdown(int p){
        node &z=e[p];
        if(z.sg==1 && !z.d)return;
        apply(ls(p),z.sg,z.d);apply(rs(p),z.sg,z.d);
        z.sg=1,z.d=0;
    }

    void build(int p,int l,int r){
        node &z=e[p];
        z.l=l,z.r=r,z.sg=1;
        if(l==r){
            z.v[0]={1ll<<a[l],a[l],0};
            z.v[1]={1ll<<(30-a[l]),30-a[l],0};
            return;
        }
        int mid=(l+r)/2;
        build(ls(p),l,mid);build(rs(p),mid+1,r);
        pushup(p);
    }

    void update(int p,int l,int r,int sg,int d){
        node &z=e[p];
        if(l<=z.l && z.r<=r){
            apply(p,sg,d);
            return;
        }
        pushdown(p);
        int mid=(z.l+z.r)/2;
        if(l<=mid)update(ls(p),l,r,sg,d);
        if(mid<r)update(rs(p),l,r,sg,d);
        pushup(p);
    }

    info query(int p,int l,int r,int j){
        node &z=e[p];
        if(l<=z.l && z.r<=r)return z.v[j];
        pushdown(p);
        int mid=(z.l+z.r)/2;
        if(r<=mid)return query(ls(p),l,r,j);
        if(l>mid)return query(rs(p),l,r,j);
        return merge(query(ls(p),l,r,j),query(rs(p),l,r,j));
    }
}tr;

int main(){
    scanf("%d%d",&n,&q);
    for(int i=1;i<=n;++i){
        scanf("%d",&a[i]);
    }
    tr.build(1,1,n);
    while(q--){
        int op,l,r,d;
        scanf("%d%d%d",&op,&l,&r);
        if(op==1){
            scanf("%d",&d);
            tr.update(1,l,r,1,d);
        }
        else if(op==2){
            int mx=tr.query(1,l,r,0).h,mn=30-tr.query(1,l,r,1).h;
            tr.update(1,l,r,-1,mn+mx);
        }
        else{
            info s=tr.query(1,l,r,0);
            if(s.x<0)puts("-1");
            else{
                ll end=s.sum+s.x;
                ll cap=1;
                while(cap<end){
                    cap*=2;
                }
                printf("%d\n",__builtin_popcount(s.x)+__builtin_popcountll(cap-end));
            }
        }
    }
    return 0;
}
