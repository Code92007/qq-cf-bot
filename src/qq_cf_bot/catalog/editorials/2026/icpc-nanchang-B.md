# B · Berserker Frenzy

本地验证采用枚举每一步攻击、牺牲、施法及停止的完整决策树。未在 QOJ 提交此版本。

## 题意

你有 $n$ 个狂战士，初始攻击、生命为 $a_i,b_i$，各能攻击一次。打英雄造成当前攻击力的伤害且不受反击。打敌方随从则双方受伤，攻击者死亡，敌方随从永远存活。你还能施放至多 $k$ 次旋风斩，每次对双方所有活随从同时造成 1 点伤害。每个受伤随从使所有存活狂战士的攻击各增加 1，包括致死伤害，英雄受伤不触发。先结算死亡再加攻。已攻击英雄的随从仍留场。操作可任意穿插，求最大英雄伤害。

首行 $T\le10^5$。每组先输入 $n,k$，再输入 $n$ 行 $a_i,b_i$。$1\le n\le2\cdot10^5$，$1\le k,a_i,b_i\le10^8$，各组 $n$ 之和不超过 $2\cdot10^5$。时间限制 3 秒，空间限制 1024 MB。

每组输出最大总伤害。

## 题解

**谁值得牺牲**

称攻击敌方随从为牺牲。把施法次数补到 $k$，已确定打英雄的人都等到第 $t_i=\min(k,b_i-1)$ 次施法后、下次施法前才出手。同一阶段先牺牲再打英雄，收益只会增加。

若 $t_i\ge2$ 且在第一发之后才牺牲，改成打英雄不会更差。原来因该次牺牲获益的每个打手都至少活到了第一发之后，即使第一发后立即打英雄，他仍会吃到第二发伤害。所以两发的加攻就足以补偿这些人各少的 2 点。

开局牺牲则不同。设有 $i$ 人在第一发前出手，$z$ 人在之后出手，均指打英雄的人。把一个能活过第一发的牺牲者从开局推迟至第一发之后，前者各损失 2，后者各多得到第一发的 1，净增 $z-2i$。这与被推迟的是谁无关。因此总有最优解属于下列两类。

- 所有牺牲都在开局，此时连高生命者也可能被牺牲。
- 所有 $t\ge1$ 的牺牲都在第一发后，此时 $t\ge2$ 的随从全部打英雄。

**开局统一牺牲的计分**

选出 $H$ 人打英雄，其余人牺牲，先得到 $2H(n-H)$ 的公共加成。每个打手自身和敌方随从给他贡献 $2t$。一对打手 $s,t$ 彼此贡献 $\min(s,t+1)+\min(t,s+1)=2\min(s,t)+[s\ne t]$，因为对方死去的那一发也有效。把 $2nH$ 单独留下，将 $-2H^2$ 拆到点和点对上，得到点权和边权

$$
a+2t-2,\qquad 2\min(s,t)+[s\ne t]-4.
$$

先按 $t$ 从大到小处理 $t\ge2$ 的组。设 $G(j)$ 为当前恰选 $j$ 人能得到的最大点边权和，记 $C(x)=x(x-1)/2$。同一组内按攻击降序选择，前 $x$ 人的点权和为 $S(x)$。令 $c=2t-3>0$，他们与旧人之间每对贡献 $c$，彼此之间每对贡献 $c-1$。新人数 $m=j+x$，转移就是

$$
G'(m)=cC(m)+\max_{j+x=m}\{G(j)-cC(j)+S(x)-C(x)\}.
$$

**为什么只维护上凸壳**

固定以后所有组的选择，当前人数只会再乘上某个常数加入收益，故只需要能让 $G(j)+\lambda j$ 最大的点。相邻壳顶点之间可以直接用线段代替，线段上的点不会优于两个端点。

对旧壳的每个顶点减去 $cC(j)$，再把相邻顶点连成线段。这仍是凹折线。另一侧 $S(x)-C(x)$ 的单位斜率也递减。两条凹折线在横坐标之和固定时，把斜率由大到小归并即可，交换任意一段低斜率与未取的高斜率都不会变差。归并后再加回 $cC(m)$，每段内部是凸的，最大值只需看两端。归并的每个拐点都来自两个真实端点，所以即使中途允许取一段的分数部分，也不会制造更优的虚假答案。最后合并相邻斜率逆序的段，恢复上凸壳。

用隐式 Treap 存每段横向长度和纵向增量。段起点为 $i$、长度为 $d$ 时，减去二次项相当于从增量中扣除 $c(C(i+d)-C(i))$。按这个临时斜率定位新段，插入后右侧所有段的原斜率统一增加 $c$，可打懒标记。同组全部插入后再从插入点向两侧合并，每次合并永久减少一段。比较斜率用 128 位整数交叉相乘。

**补上前两类人**

令 $i,j,w$ 分别为选中的 $t=0,1,\ge2$ 的人数，$A,B$ 为前两类降序攻击前缀和。设 $z=j+w$，先求

$$
D(z)=2nz-C(z)+\max_{j+w=z}\{G(w)+C(w)+B(j)-C(j)\}.
$$

这里可以对 $G$ 的壳段线性插值后向下取整，因为固定 $i,j$ 后关于 $w$ 的额外项是线性的，最优值仍在真实端点。$B(j)-C(j)$ 的差分递减，增大 $z$ 时，较大的 $w$ 相对较小的 $w$ 只会变优，故最小最优 $w$ 单调不减。用分治求出所有 $D$。最后最大化 $A(i)+2i(n-i)+D(z)-3iz$，最优 $z$ 随 $i$ 单调不增，再做一次分治。

第二类方案固定 $w$ 为全部高生命者人数，设 $t=1$ 的总人数为 $v$。在开局方案的原式上加 $(v-j)(j+w-2i)$。固定 $i$ 时关于 $j$ 是凹的，且交叉项变成 $-ij$。从小到大枚举 $i$，用只向左移动的指针维护最优 $j$ 即可。两类取最大值。

期望时间 $O(n\log n)$，空间 $O(n)$。例如九个 $(100,1)$ 和一个 $(1,3)$、两张旋风斩时，开局牺牲最后一人能打出 $918$，全部打英雄只能得到 $914$。

## 代码

```cpp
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
```
