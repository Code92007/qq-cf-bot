# I · Min Max

本地验证采用枚举小图每条边的所有整数拆分并分别计算最短路。未在 QOJ 提交此版本。

## 题意

有 $n$ 个点、$m$ 条非负整数权有向边，允许重边和自环，保证从 1 能到 $n$。将每条边的权值拆为 $k$ 个非负整数，和为原权，分别放在 $k$ 张同拓扑的图里，零权边也保留。设第 $i$ 张图从 1 到 $n$ 的最短距离为 $d_i$，同点可走空路。最小化 $\max_i d_i$。

首行 $T\le10^4$。每组输入 $n,m,k$，再输入 $m$ 行 $u,v,w$ 表示从 $u$ 到 $v$、权为 $w$ 的边。$1\le n,m\le5\cdot10^5$，$2\le k\le10^9$，$0\le w\le10^9$。各组点数和、边数和分别不超过 $5\cdot10^5$。时间限制 2 秒，空间限制 1024 MB。

每组只输出最小可能的最大距离，不需要输出拆分。

## 题解

**答案只看必经边**

记每条从 1 到 $n$ 的路径都要经过的边的权值之和为 $S$。把各图的最短距离相加，必经边贡献恰为 $S$，其他贡献非负，所以答案至少是 $\lceil S/k\rceil$。当 $n=1$ 时直接为 0。

给必经边容量 2，其他边容量 1。若某个源汇割的容量小于 2，由可达性知只有一条容量为 1 的出边，它就成了必经边，矛盾。整数流定理保证可以找出两条路径，它们只共用必经边。前两张图各选一条，其余图任选其中一条。每条非必经边都能把权重全放到某张不用它的图里。必经边的权重视作 $S$ 个单位，轮流发给各图，每条选定路径费用至多 $\lceil S/k\rceil$，达到下界。

**线性找出必经边**

任选一条简单路径 $v_0,\ldots,v_s$，路径外的边显然不必经。按边编号屏蔽路径上的边，保留所有平行边。对第 $i$ 条边，从路径前缀 $v_0,\ldots,v_{i-1}$ 出发，在剩余图中搜索。若能到达下标至少为 $i$ 的路径点，就能沿原路前缀、绕路、原路后缀避开这条边。

反过来，任何避开它的路径第一次到达后半段路径点时，回看最后一次经过前半段路径点，这两次之间没有用到被屏蔽的路径边，必能被搜索发现。

前缀不断增大，全程只需维护一次访问标记和最远路径下标。每个点入队至多一次，时间和空间均为 $O(n+m)$。权值之和使用 64 位整数。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=5e5+5;
int n,m,k,u[N],v[N],w[N],pre[N],q[N],a[N],id[N];
bool ban[N],vis[N];
vector<int> g[N];

void sol(){
    scanf("%d%d%d",&n,&m,&k);
    for(int i=1;i<=n;++i){
        g[i].clear();
        pre[i]=id[i]=0;
        vis[i]=false;
    }
    for(int i=1;i<=m;++i){
        scanf("%d%d%d",&u[i],&v[i],&w[i]);
        ban[i]=false;
        g[u[i]].push_back(i);
    }
    pre[1]=-1;
    q[0]=1;
    int r=1;
    for(int l=0;l<r;++l){
        for(int &e:g[q[l]]){
            if(pre[v[e]])continue;
            pre[v[e]]=e;
            q[r++]=v[e];
        }
    }
    int len=0;
    for(int x=n;x!=1;x=u[pre[x]]){
        a[++len]=pre[x];
        ban[pre[x]]=true;
    }
    reverse(a+1,a+len+1);
    for(int i=1;i<=len;++i){
        id[v[a[i]]]=i;
    }
    int l=0,mx=0;
    r=0;
    ll sum=0;
    for(int i=1;i<=len;++i){
        int x=u[a[i]];
        if(!vis[x]){
            vis[x]=true;
            q[r++]=x;
        }
        while(l<r){
            int y=q[l++];
            mx=max(mx,id[y]);
            for(int &e:g[y]){
                if(ban[e] || vis[v[e]])continue;
                vis[v[e]]=true;
                q[r++]=v[e];
            }
        }
        if(mx<i)sum+=w[a[i]];
    }
    printf("%lld\n",(sum+k-1)/k);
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
