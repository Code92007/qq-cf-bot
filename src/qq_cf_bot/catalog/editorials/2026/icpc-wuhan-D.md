# D · 旅行计划

本版 C++17 已编译通过，与原版核对了 2 组样例输出，通过 4104 组样例或独立检查器校验。

## 题意

给定连通无向图和每个顶点要求达到的 DFS 深度。选择根和邻接点的访问顺序，使 DFS 深度与给定值一致。

第一行包含两个整数n, m (2 ≤n ≤2 × $10^{5}$, 1 ≤m ≤2 × $10^{5}$)，表示景点数量和道路数量。

第二行包含n 个整数a1, a2, · · · , an (0 ≤ai < n)，表示每个景点在DFS 树上的深度。

接下来n 行，其中第i 行首先包含一个整数di (1 ≤di < n)，表示从节点i 出发的道路数量，随后包含di 个整数adj′(i, 1), adj′(i, 2), · · · , adj′(i, di) (1 ≤adj′(i, j) ≤n)，表示从节点i 出发的每一条道路通向的节点。

保证 $\sum_{i=1}^{n}d_i=2m$，且所有景点和道路构成一张简单无向连通图。

若无解，输出一行，包含一个整数−1。

若有解，第一行输出一个整数s，表示选择的起点；接下来n 行，其中第i 行输出di 个整数adj(i, 1), adj(i, 2), · · · , adj(i, di)，相邻两个整数之间用一个空格分隔，表示节点i 对应的有序列表。adj(i) 必须是adj′(i) 的一个重排列。

## 题解

**做法与正确性**

根必须是唯一一个 $a_u=0$ 的点。把每个邻接表按目标深度 $a_v$ 从小到大排序，再从根实际执行 DFS。若任何新访问点的实际深度不等于目标，输出 -1；否则输出这些邻接表。

为什么固定这个顺序不会漏解？在任意合法的无向图 DFS 中，不存在横跨两个子树的边。删除当前递归栈上的祖先后，每个剩余连通块必须对应当前点的一个儿子子树，其中恰好有一个深度为 $a_u+1$ 的点，即这个儿子。因此，当前点通向某个尚未搜索连通块的邻居中，目标深度最小的必为该儿子。先访问不同连通块的顺序无关；进入任意一个连通块后，递归适用同一论证。所以，存在合法 DFS 时，排序后的 DFS 也合法。实际运行再逐点检查，排除了所有无解输入。

输出每行只有重排后的邻居，不能额外输出度数。用显式栈避免 $2\times10^5$ 深度爆栈。时间 $O(n+m\log n)$，空间 $O(n+m)$。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
int main() {

    int n,m;
    scanf("%d%d",&n,&m);
    vector<int>a(n);
    int root=-1,zeros=0;
    for(int i=0;i<n;++i) {
        scanf("%d",&a[i]);
        if(!a[i]) {
            root=i,++zeros;
        }
    }
    vector<vector<int>>g(n);
    for(auto&v:g) {
        int d;
        scanf("%d",&d);
        v.resize(d);
        for(int&x:v) {
            scanf("%d",&x);
            --x;
        }
        sort(v.begin(),v.end(),[&](int x,int y) { return a[x]<a[y];});
    }
    if(zeros!=1) {
        printf("%d\n",-1);
        return 0;
    }
    vector<int>dep(n,-1),ptr(n),st{root};
    dep[root]=0;
    bool ok=true;
    while(!st.empty() && ok) {
        int u=st.back();
        if(ptr[u]==(int)g[u].size()) {
            st.pop_back();
            continue;
        }
        int v=g[u][ptr[u]++];
        if(dep[v]>=0) {
            continue;
        }
        dep[v]=dep[u]+1;
        if(dep[v]!=a[v]) {
            ok=false;
        }
        else {
            st.push_back(v);
        }
    }
    if(!ok || dep!=a) {
        printf("%d\n",-1);
        return 0;
    }
    printf("%d\n",root+1);
    for(auto&v:g) {
        for(int x:v) {
            printf("%d ",x+1);
        }
        printf("\n");
    }
}
```
