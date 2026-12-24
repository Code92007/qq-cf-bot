# A 2048 游戏

本地验证通过。1496 次随机操作，与完整合并树对拍。 [QOJ #3645070 · AC](https://qoj.ac/submission/3645070)

## 题意

对区间指数作平移或翻转后，求仅从两端补入方块、使目标区间能合成一个方块的最小补块数。

## 题解

把指数为 $a$ 的方块看成长度为 $2^a$ 的区间。一次成功合并对应把两个等长的半区间拼成父区间。最终形如 $[0,2^H)$ 的区间可以用原方块和补入的方块组成，当且仅当所有原方块的位置都是相应长度的整数倍。必要性来自合并树固定的中点，充分性来自沿二进制区间树把两端的空白分成若干个最大完整子树，再自底向上合并。

设在原序列左端留了长度 $X$ 的空白。第 $i$ 个原方块要求 $X+\sum_{j<i}2^{a_j}\equiv 0\pmod{2^{a_i}}$。所有模数是二的幂，因此这些条件的交集要么为空，要么只剩一个模 $K=2^{\max a_i}$ 的余数 $x$。线段树维护总长度 $S$、最大指数和这个余数。接起左右儿子时，右儿子的要求平移左儿子的总长度。比较两个余数对应的低位，相容时保留模数较大的要求。

一段从父区间左端开始的空白长度 $X$ 至少需要 $\operatorname{popcount}(X)$ 个二进制方块，依次按从大到小排列即可达到。右端同理。选最小的非负起点 $x$，再取最小能容纳 $x+S$ 的二次幂 $P$，答案就是两端空白的 popcount 之和。证明其最优性：令 $y=(-x-S)\bmod K$，$B=(x+S+y)/K$。在任何可行容器 $2^H$ 中，左右空白分别为 $x+tK$ 和 $y+uK$，且 $t+u=2^H/K-B$。高位至少共需 $\operatorname{popcount}(t+u)$ 块，取 $t=0$ 即可达到。容器每次翻倍只会在该差上多出一个原来为零的高位，故最小容器已最优。

整个区间的指数增加 $d$ 时，长度和余数都按 $2^d$ 缩放。平行维护指数序列 $a$ 和 $30-a$ 的两份信息，翻转时交换两份，再作统一平移。两种修改的懒标记都可写成 $a\mapsto sa+d$，其中 $s=\pm1$。每次更新或询问用时 $O(\log n+\log P)$，空间 $O(n)$；$P$ 在本题范围内可用 64 位整数存储。

## 代码

```cpp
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
```
