# C 完全图

本地验证通过。380 棵至多 9 个点的小树，枚举所有可保留点集对拍。 [QOJ #3644987 · AC](https://qoj.ac/submission/3644987)

## 题意

在带权树上删除顶点并补连其邻居，使剩下的点构成完全图，求最小删除代价。

## 题解

把所有顶点的代价相加，然后减去能保留的最大权值。删除任意若干顶点后，两个剩余顶点相邻，当且仅当它们在原树中的路径内部都已删除。这个性质对删除次数归纳即可：删除一个点时，恰好把通过它的两段已有通路接起来。

于是可保留的点集满足任意三点中没有一点在另外两点的路径上。等价地，连接它们的最小子树中，保留的点都是叶子。只有一个点时也合法。

任选 1 作根。若子树外另有保留点，记从父边进入子树 $u$ 后能保留的最大权值为 $f_u$。保留 $u$ 时其后代不能保留，否则 $u$ 会位于内外两个点之间。不保留 $u$ 时可以独立选择所有孩子分支。因而 $f_u=\max(w_u,\sum_v f_v)$。

枚举整个点集的最高公共祖先 $u$。若不保留它，可以取得所有孩子贡献之和。若保留它，它最多只能连接一个有保留点的孩子分支，可取得 $w_u+\max_v f_v$，叶子的最大值取零。上述两种构造都满足路径条件，且覆盖任何最优解。用一次遍历排好父子序，再逆序计算即可。时间和空间均为 $O(n)$，权值和用 64 位整数。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e6+5;
int n,w[N],head[N],to[N*2],nxt[N*2],cnt,fa[N],q[N];
ll dp[N],sum,ans;

void add(int u,int v){
    to[++cnt]=v;
    nxt[cnt]=head[u];
    head[u]=cnt;
}

int main(){
    scanf("%d",&n);
    for(int i=1;i<=n;++i){
        scanf("%d",&w[i]);
        sum+=w[i];
    }
    for(int i=1;i<n;++i){
        int u,v;
        scanf("%d%d",&u,&v);
        add(u,v);add(v,u);
    }
    q[1]=1;
    int tail=1;
    for(int i=1;i<=tail;++i){
        int u=q[i];
        for(int j=head[u];j;j=nxt[j]){
            int v=to[j];
            if(v==fa[u])continue;
            fa[v]=u;
            q[++tail]=v;
        }
    }
    for(int i=n;i>=1;--i){
        int u=q[i];
        ll s=0,mx=0;
        for(int j=head[u];j;j=nxt[j]){
            int v=to[j];
            if(v==fa[u])continue;
            s+=dp[v];
            mx=max(mx,dp[v]);
        }
        dp[u]=max(s,(ll)w[u]);
        ans=max(ans,max(s,mx+w[u]));
    }
    printf("%lld\n",sum-ans);
    return 0;
}
```
