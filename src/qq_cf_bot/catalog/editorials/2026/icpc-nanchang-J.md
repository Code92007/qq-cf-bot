# J · Max Min

本地验证采用枚举小图的整数拆分求最优值，并逐边检查构造、重算各图最短路。未在 QOJ 提交此版本。

## 题意

给定非负整数权有向图，允许自环、平行边，保证从 1 到 $n$ 有路。将各边权拆成 $k$ 个和为原权的非负整数，分给 $k$ 张点边相同的图，零权边保留。同点可走空路。设第 $i$ 张图中从 1 到 $n$ 的最短距离为 $d_i$。最大化 $\min_i d_i$，并构造一组最优拆分。

首行 $T\le10^4$。每组输入 $n,m,k$，再输入 $m$ 行有向边 $u,v,w$。$1\le n,m\le10^5$，$2\le k\le10^5$，$0\le w\le10^9$。各组点数和、边数和分别不超过 $10^5$，$\sum mk\le3\cdot10^5$。时间限制 2 秒，空间限制 1024 MB。

每组先输出最大值，再按输入边序输出 $m$ 行，每行 $k$ 个非负整数，依次为分给各图的权值。

## 题解

设原图从 1 到各点的最短距离为 $D_u$。固定原图一条最短路，在各图沿同一路线行走的代价之和为 $D_n$，各图最短路只可能更短。故最小距离至多为 $\lfloor D_n/k\rfloor$。

不能把每条边都独立地把余数给前几张图。例如连续两条权为 1 的边分给两张图，若都给第一张，第二张路径费用就是 0。应让分配的起点随距离变化。

把非负整数轴的第 $x$ 个单位格染成 $x\bmod k$。边 $(u,v,w)$ 按半开区间 $[D_u,D_u+w)$ 内各颜色出现次数拆分。每种颜色先得 $\lfloor w/k\rfloor$，再从 $D_u\bmod k$ 起给连续 $w\bmod k$ 种颜色各加一。不可达点发出的边任意拆，代码也用一个固定起点。

对颜色 $j$，令 $F_j(x)$ 为 $[0,x)$ 中该颜色的格数。最短路不等式给出 $D_v\le D_u+w$。这条边分给第 $j$ 张图的权值至少为 $F_j(D_v)-F_j(D_u)$。沿任意源汇路径求和，中间项抵消，总费用至少为 $F_j(D_n)\ge\lfloor D_n/k\rfloor$。这证明换路也无法突破构造的下界。

用堆优化 Dijkstra 求距离，之后按边输出。时间 $O((n+m)\log(m+1)+mk)$，空间 $O(n+m)$。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<ll,int> P;
const int N=1e5+5;
const ll INF=0x3f3f3f3f3f3f3f3fll;
int n,m,k,u[N],v[N],w[N];
ll dis[N];
vector<int> g[N];
priority_queue<P,vector<P>,greater<P>> q;

void sol(){
    scanf("%d%d%d",&n,&m,&k);
    for(int i=1;i<=n;++i){
        g[i].clear();
        dis[i]=INF;
    }
    for(int i=1;i<=m;++i){
        scanf("%d%d%d",&u[i],&v[i],&w[i]);
        g[u[i]].push_back(i);
    }
    dis[1]=0;
    q.push({0,1});
    while(!q.empty()){
        auto [d,x]=q.top();
        q.pop();
        if(d!=dis[x])continue;
        for(int &e:g[x]){
            int y=v[e];
            if(dis[y]<=d+w[e])continue;
            dis[y]=d+w[e];
            q.push({dis[y],y});
        }
    }
    printf("%lld\n",dis[n]/k);
    for(int i=1;i<=m;++i){
        int b=dis[u[i]]%k;
        for(int j=0;j<k;++j){
            int z=w[i]/k+((j-b+k)%k<w[i]%k);
            printf("%d%c",z,j==k-1?'\n':' ');
        }
    }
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
