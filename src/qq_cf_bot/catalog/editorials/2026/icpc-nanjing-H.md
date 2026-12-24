# H · 收缩的树

本版 C++17 已编译通过，与原版核对了 1 组样例输出，通过 300 组样例或独立检查器校验。

## 题意

给定一棵有 $n$ 个节点的树，节点编号从 $1$ 到 $n$。初始时，节点 $i$ 的权值为 $a_i$。

恰好进行 $k$ 次以下操作：从当前树的所有边中等概率随机选择一条边，删除这条边，并将它的两个端点合并成一个新节点。如果两个端点的权值分别为 $x$ 和 $y$，新节点的权值为 $\max(x, y)$。原来与任一端点相连的其余边，均改为与新节点相连。

求操作结束后所有叶子的权值之和的期望，答案对 $998\, 244\, 353$ 取模输出。叶子指度数恰好为 $1$ 的节点。

有多组测试数据。第一行输入一个整数 $T$（$1 \le T \le 10^4$），表示测试数据组数。对于每组测试数据：

第一行输入两个整数 $n$ 和 $k$（$2 \le n \le 4 \times 10^5$，$0 \le k \le n - 2$），分别表示节点数和操作次数。

第二行输入 $n$ 个整数 $a_1, a_2, \ldots, a_n$（$1 \le a_i \le 10^9$），表示各节点的初始权值。

对于接下来的 $(n - 1)$ 行，第 $i$ 行输入两个整数 $u_i$ 和 $v_i$（$1 \le u_i, v_i \le n$，$u_i \ne v_i$），表示第 $i$ 条边连接节点 $u_i$ 和 $v_i$。

保证所有测试数据的 $n$ 之和不超过 $4 \times 10^5$。

每组测试数据输出一行，包含一个整数，表示所求期望对 $998\, 244\, 353$ 取模的结果。

形式化地，设期望的最简分数表示为 $\frac{p}{q}$。输出满足 $0 \le z < 998\, 244\, 353$ 且 $zq \equiv p \pmod{998\, 244\, 353}$ 的唯一整数 $z$。可以证明，$q$ 不会被 $998\, 244\, 353$ 整除。

## 题解

**收缩边集是均匀的**

收缩一条树边后，其余原始边仍一一对应当前树边，不会形成重边或自环。每一步在剩余边中均匀选取，所以最终收缩的 $k$ 条原始边是所有 $k$ 元子集中均匀的一份。

每个最终顶点对应由已选边连接的一个连通块，权值是块内初始权值的最大值。若它是叶子，它恰好有一条未收缩边通往外部。因此它一定是删除某条原树边后的一整侧；不能漏掉这一侧中的其他顶点，否则还会多出边界边。

**一条有向边的贡献**

对每条原树边考虑两个方向。某一侧有 $s$ 个顶点、最大权值为 $v$。它成为最终叶子的条件是：侧内的 $s-1$ 条边全部收缩，这条分界边不收缩；其他 $n-s-1$ 条边中任取 $k-s+1$ 条收缩。

因此这一侧对期望的贡献为

$$v\cdot\frac{\binom{n-s-1}{k-s+1}}{\binom{n-1}{k}}.$$

把全部 $2(n-1)$ 个方向的贡献相加即可。每个最终叶子有唯一边界边，所以恰好被计一次。即使只剩两个点，它们都应算作叶子，两个方向会分别计入。

**在线性时间得到两侧信息**

任选根，计算每棵子树的大小、最大权值。一条父子边的子树侧信息立即得到，另一侧大小为 $n-s$。另一侧的最大权值可用换根 DP，也可以把 DFS 子树表示为连续区间，利用 DFS 序权值的前缀最大值与后缀最大值求补集最大值。

预处理阶乘、逆阶乘，组合数参数不合法时返回零，最后统一乘 $\binom{n-1}{k}^{-1}$。题面 $k\le n-2$，不会出现只剩一个无叶顶点的情况。$n$ 小于模数，分母非零。

时间 $O(n)$，空间 $O(n)$；树可能是长链，使用迭代 DFS 避免递归栈溢出。验证枚举所有被收缩的边子集，通过并查集直接计算每个结果的叶权和。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int mod=998244353,N=400005;
ll fact[N],invfact[N];
ll power(ll a,ll b) {
    ll r=1;
    for(;b;b>>=1,a=a*a%mod) {
        if(b&1) {
            r=r*a%mod;
        }
    }
    return r;
}
ll choose(int n,int k) {
    return k<0 || k>n || n<0
               ?0
               :fact[n]*invfact[k]%mod*invfact[n-k]%mod;
}
int main() {

    fact[0]=1;
    for(int i=1;i<N;++i) {
        fact[i]=fact[i-1]*i%mod;
    }
    invfact[N-1]=power(fact[N-1],mod-2);
    for(int i=N-1;i;--i) {
        invfact[i-1]=invfact[i]*i%mod;
    }
    int T;
    scanf("%d",&T);
    while(T--) {
        int n,k;
        scanf("%d%d",&n,&k);
        vector<int>a(n);
        for(int&x:a) {
            scanf("%d",&x);
        }
        vector<vector<int>>g(n);
        for(int i=1,u,v;i<n;++i) {
            scanf("%d%d",&u,&v);
            --u;
            --v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        vector<int>fa(n,-1),order,stack{0},tin(n),sz(n,1),mx=a;
        fa[0]=0;
        while(!stack.empty()) {
            int u=stack.back();
            stack.pop_back();
            tin[u]=order.size();
            order.push_back(u);
            for(int v:g[u]) {
                if(v!=fa[u]) {
                    fa[v]=u;
                    stack.push_back(v);
                }
            }
        }
        for(int i=n-1;i>0;--i) {
            int u=order[i],p=fa[u];
            sz[p]+=sz[u];
            mx[p]=max(mx[p],mx[u]);
        }
        vector<int>pre(n+1),suf(n+1);
        for(int i=0;i<n;++i) {
            pre[i+1]=max(pre[i],a[order[i]]);
        }
        for(int i=n-1;i>=0;--i) {
            suf[i]=max(suf[i+1],a[order[i]]);
        }
        ll ans=0;
        for(int u=1;u<n;++u) {
            int s=sz[u],outside=max(pre[tin[u]],suf[tin[u]+s]);
            ans=(ans+ll(mx[u])*choose(n-s-1,k-s+1))%mod;
            ans=(ans+ll(outside)*choose(s-1,k-(n-s)+1))%mod;
        }
        printf("%lld\n",ans*power(choose(n-1,k),mod-2)%mod);
    }
}
```
