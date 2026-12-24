# K · 队伍排序

本地验证通过。5 组官方样例，并用允许任意相邻交换的状态最短路对照 193 个实例，逐步重放支付记录。 [QOJ #3645011 · AC](https://qoj.ac/submission/3645011)

## 题意

相邻两人可以交换，其中一人花掉自己唯一的券并支付对应代价。求将排列排好序的最小代价和一组实际交换操作。

## 题解

把每个人当作一个顶点，每对逆序的两人之间连一条边。他们最终必须交叉，至少要直接交换一次。从任何排序方案中，为每条逆序边选出它第一次交换所用的券。这些券互不重复，各自属于边的一个端点。反过来，如果能给每条逆序边指派一张互不重复的端点券，就可以通过插入排序仅交换这些逆序对，按照指派支付。小票价格非负，因此只需优化这一指派。

一个有 $v$ 个顶点的连通分量最多能支付 $v$ 条边，且至少有 $v-1$ 条边。于是可行分量只有两种。

- 树有 $v-1$ 条边，能省下一张券。让代价最大者为根，每条边由子节点支付，正好省下最贵的券。
- 单环分量有 $v$ 条边，每个人都必须支付。取一棵生成树，剩余那条边由它的一个端点 $u$ 支付，以 $u$ 为树根，树边仍由子节点支付。

运行插入排序，记录每一步交换的位置，同时用并查集处理新遇到的逆序边。不同连通分量之间的边加入生成树。一个分量内新增第二条非树边，或者两个各自带环的分量合并时，直接判无解。树根和非树边的付款人均已确定后，用显式栈遍历生成树，再按原来的交换顺序输出。

设记录的交换数为 $s$。超过 $n$ 次即可直接判无解，因此时间 $O(n\alpha(n))$，空间 $O(n)$。总代价可能达到 $10^{15}$，用 64 位整数保存。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

const int N=1e6+5;
int n,p[N],c[N],pos[N],who[N],head[N],nxt[2*N],to[2*N],num[2*N],edges;
int fa[N],sz[N],best[N],extra[N],stk[N];
bool vis[N];

int find(int x){
    while(x!=fa[x]){
        fa[x]=fa[fa[x]];
        x=fa[x];
    }
    return x;
}

void add(int u,int v,int id){
    to[++edges]=v;
    num[edges]=id;
    nxt[edges]=head[u];
    head[u]=edges;
}

int main(){
    scanf("%d",&n);
    for(int i=1;i<=n;i++){
        scanf("%d",&p[i]);
    }
    for(int i=1;i<=n;i++){
        scanf("%d",&c[i]);
        fa[i]=best[i]=i;
        sz[i]=1;
    }
    int cnt=0;
    for(int i=2;i<=n;i++){
        for(int j=i;j>1&&p[j-1]>p[j];j--){
            int u=p[j-1],v=p[j],a=find(u),b=find(v);
            if(++cnt>n || (a==b && extra[a]) || (a!=b && extra[a] && extra[b])){
                puts("-1");
                return 0;
            }
            pos[cnt]=j-1;
            swap(p[j-1],p[j]);
            if(a==b){
                extra[a]=u;
                who[cnt]=u;
            }
            else{
                add(u,v,cnt);
                add(v,u,cnt);
                if(sz[a]<sz[b]) swap(a,b);
                sz[a]+=sz[b];
                fa[b]=a;
                if(c[best[a]]<c[best[b]]) best[a]=best[b];
                if(extra[b]) extra[a]=extra[b];
            }
        }
    }
    for(int i=1;i<=n;i++){
        if(i!=fa[i]) continue;
        int root=extra[i]?extra[i]:best[i];
        int top=0;
        vis[root]=true;
        stk[++top]=root;
        while(top){
            int u=stk[top--];
            for(int e=head[u];e;e=nxt[e]){
                int v=to[e];
                if(vis[v]) continue;
                vis[v]=true;
                who[num[e]]=v;
                stk[++top]=v;
            }
        }
    }
    ll ans=0;
    for(int i=1;i<=cnt;i++){
        ans+=c[who[i]];
    }
    printf("%lld\n%d\n",ans,cnt);
    for(int i=1;i<=cnt;i++){
        printf("%d %d\n",pos[i],who[i]);
    }
    return 0;
}
```
