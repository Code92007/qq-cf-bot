# I · 下一站，终点站

本版 C++17 已编译通过，与原版核对了 3 组样例输出。

## 题意

VegiCat 正在重新规划铁路网。共有 $n$ 座车站，编号为 $1,\ldots,n$，前 $r$ 座是终点站，其余为普通车站。从车站 $i$ 直达车站 $j$ 的行驶时间为 $d_{i,j}$。

每座普通车站每天运营 $p$ 班接驳列车，按发车顺序编号为 $1,\ldots,p$。VegiCat 为每座普通车站选择**另一座车站**作为它的下一站，从这座普通车站出发的所有列车都直达所选的下一站。终点站不运营接驳列车。

每天从时刻 $0$ 开始。普通车站 $i$ 的第 $t$ 班车不得早于 $A_{i,t}$ 发车。每座车站 $j$ 还规定了最晚到达时间：以 $j$ 为下一站的任何普通车站，其第 $t$ 班车都必须在 $B_{j,t}$ 或之前到达 $j$。

具体地，若车站 $i$ 选择 $j$ 为下一站，就要选择整数发车时刻 $T_{i,1},\ldots,T_{i,p}$，满足

$$T_{i,1}<T_{i,2}<\cdots<T_{i,p},$$

以及对每个 $1\le t\le p$，

$$A_{i,t}\le T_{i,t},\qquad T_{i,t}+d_{i,j}\le B_{j,t}.$$

一张时刻表指定每座普通车站的下一站和每班列车的整数发车时刻。若某座普通车站的下一站不同，或某班列车的发车时刻不同，两张时刻表就不同。

这张时刻表每天重复使用。乘客到达普通车站后，可以乘坐该站更晚发出的列车；当天没有剩余班次时，可以等到第二天，不要求在一天内完成旅程。到达终点站后，旅程结束。

必须保证从任意普通车站出发的乘客，经过有限次换乘后都能到达某座终点站。此外，还给定普通车站 $x$ 和终点站 $y$，要求从 $x$ 出发的乘客最终到达 $y$。

求合法时刻表数量，对 $998244353$ 取模。

**时间限制：**2 秒。**空间限制：**1024 MB。

第一行包含 $n,r,p$（$1\le r<n\le150$，$1\le p\le15$）。

接下来 $n$ 行，每行 $n$ 个整数，第 $i$ 行为 $d_{i,1},\ldots,d_{i,n}$（$0\le d_{i,j}\le86400$）。保证 $d_{i,i}=0$，且 $i\ne j$ 时 $d_{i,j}\ge1$。

接下来 $n-r$ 行按顺序描述普通车站 $r+1,\ldots,n$，对应车站 $i$ 的一行包含 $A_{i,1},\ldots,A_{i,p}$（$0\le A_{i,t}<86400$），保证严格递增。

接下来 $n$ 行按顺序描述所有车站，对应车站 $i$ 的一行包含 $B_{i,1},\ldots,B_{i,p}$（$0\le B_{i,t}<86400$），同样严格递增。

最后一行包含 $x,y$（$r<x\le n$，$1\le y\le r$）。

输出一个整数，表示合法时刻表数量对 $998244353$ 取模的结果。无合法时刻表时输出 $0$。

## 题解

**每条候选出边的权重**

令 $w_{ij}$ 表示普通车站 $i$ 选择车站 $j\ne i$ 后，合法发车时刻序列的数量。对这一条边，置 $U_t=B_{j,t}-d_{ij}$，要求

$$A_t\le T_t\le U_t,\qquad T_1<T_2<\cdots<T_p.$$

如果某个 $A_t>U_t$，边权为零。否则 $A$ 和 $U$ 各自严格递增。

将所有 $A_t$ 和 $U_t+1$ 排序去重，划分出至多 $2p-1$ 个整数时间块 $[l,r)$。在一个块内，每个班次对整个块要么都允许、要么都不允许。

用 $dp[k]$ 表示处理完此前时间块、已安排最前面 $k$ 班车的方案数。当前块长度为 $\ell=r-l$。若在该块安排接下来的 $h$ 班车，就有 $\binom{\ell}{h}$ 种选择，选中的时间按升序唯一分配给这些班次。可转移当且仅当

$$A_{k+h}\le l,\qquad U_{k+1}\ge r-1.$$

因上下界都递增，这恰好保证涉及的每个班次都允许整个块。转移为

$$ndp[k+h]\mathrel{+}=dp[k]\binom{\ell}{h}.$$

允许 $h=0$。每个时间块使用新数组，避免重复使用当前块。初值 $dp[0]=1$，最终 $dp[p]$ 为边权。小下标组合数用乘法公式和 $1,\ldots,p$ 的逆元计算；$\ell<p$ 时超出的组合数为零。

每条边有 $O(p)$ 个块，每块 $O(p^2)$ 转移，总计 $O(p^3)$。

**下一站构成有根森林**

每座普通车站恰好选一条出边，终点站无出边。由于可以等到第二天，只要每条边有合法班次，任意一段路程都能完成；能否最终到达终点仅取决于下一站关系。

因此合法关系恰好是不含普通车站有向环、所有路径最终进入某个终点站的有向森林。每条边的权重是 $w_{ij}$，森林权重为各边权之积。

只对 $n-r$ 座普通车站建立矩阵 $L$：

$$L_{ii}=\sum_{j\ne i}w_{ij},\qquad L_{ij}=-w_{ij}\ (i\ne j).$$

这里对角线的求和包含所有终点站和普通车站，非对角线仅保留普通车站。矩阵树定理给出 $\det L$ 是全部有根森林的权重和。

**加上从 x 到达 y 的条件**

令列向量 $b_i=w_{iy}$。将 $L$ 中对应车站 $x$ 的整列替换为 $b$，得到 $L^{(x)}$，答案为

$$\boxed{\det L^{(x)}}.$$

可以用加权森林版本的矩阵树定理理解：该换列行列式只保留 $x$ 所在分支最终进入根 $y$ 的森林。

另一个推导是先取全部边权为正的情形。令 $q_i$ 为森林中车站 $i$ 连接到根 $y$ 的加权占比。矩阵树定理的余子式展开给出 $Lq=b$，克拉默法则便给出 $q_x\det L=\det L^{(x)}$。左右两侧都是边权的多项式，恒等式因此也适用于边权为零以及模数域中的情况。

**实现时直接计算换列后的行列式，不要计算 $L^{-1}$，也不要除以 $\det L$。**即使 $\det L$ 在模意义下为零，换列行列式仍然是正确的多项式计数方式。

**复杂度与边界**

边权计算 $O(n^2p^3)$，高斯消元 $O((n-r)^3)$。空间为 $O(n^2+p^2)$。按模 $998244353$ 运算；寻找非零主元，换行取反，找不到主元则行列式为零。禁止选择自身，故 $w_{ii}=0$。

边权 DP 直接使用原题的整数时间，不需要枚举一天的 86400 个时间点。允许跨日换乘，因此无需在不同普通车站的发车时刻之间增加额外衔接限制。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll mod=998244353;
ll power(ll a,ll b) {
    ll r=1;
    for(;b;b>>=1,a=a*a%mod) {
        if(b&1) {
            r=r*a%mod;
        }
    }
    return r;
}
ll ew(const vector<int>&a,const vector<int>&b,int dis,
      const vector<ll>&inv) {
    int p=int(a.size());
    vector<int>u(p),cuts;
    for(int i=0;i<p;++i) {
        u[i]=b[i]-dis;
        if(a[i]>u[i]) {
            return 0;
        }
        cuts.push_back(a[i]);
        cuts.push_back(u[i]+1);
    }
    sort(cuts.begin(),cuts.end());
    cuts.erase(unique(cuts.begin(),cuts.end()),cuts.end());
    vector<ll>dp(p+1);
    dp[0]=1;
    for(int t=0;t+1<int(cuts.size());++t) {
        int l=cuts[t],r=cuts[t+1],len=r-l;
        vector<ll>choose(p+1),next=dp;
        choose[0]=1;
        for(int h=1;h<=p && h<=len;++h) {
            choose[h]=choose[h-1]*(len-h+1)%mod*inv[h]%mod;
        }
        for(int k=0;k<p;++k) {
            if(dp[k] && u[k]>=r-1) {
                for(int h=1;k+h<=p && h<=len;++h) {
                    if(a[k+h-1]>l) {
                        break;
                    }
                    next[k+h]=(next[k+h]+dp[k]*choose[h])%mod;
                }
            }
        }
        dp.swap(next);
    }
    return dp[p];
}
ll det(vector<vector<ll>>a) {
    int n=int(a.size());
    ll ans=1;
    for(int c=0;c<n;++c) {
        int pivot=c;
        while(pivot<n && a[pivot][c]==0) {
            ++pivot;
        }
        if(pivot==n) {
            return 0;
        }
        if(pivot!=c) {
            swap(a[pivot],a[c]);
            ans=(mod-ans)%mod;
        }
        ans=ans*a[c][c]%mod;
        ll inv=power(a[c][c],mod-2);
        for(int i=c+1;i<n;++i) {
            if(a[i][c]) {
                ll factor=a[i][c]*inv%mod;
                for(int j=c;j<n;++j) {
                    a[i][j]=(a[i][j]-factor*a[c][j]%mod+mod)%mod;
                }
            }
        }
    }
    return ans;
}
int main() {

    int n,r,p;
    scanf("%d%d%d",&n,&r,&p);
    vector<vector<int>>d(n,vector<int>(n)),a(n,vector<int>(p)),
        b(n,vector<int>(p));
    for(auto&row:d) {
        for(int&v:row) {
            scanf("%d",&v);
        }
    }
    for(int i=r;i<n;++i) {
        for(int&v:a[i]) {
            scanf("%d",&v);
        }
    }
    for(auto&row:b) {
        for(int&v:row) {
            scanf("%d",&v);
        }
    }
    int x,y;
    scanf("%d%d",&x,&y);
    --x;
    --y;
    vector<ll>inv(p+1);
    for(int i=1;i<=p;++i) {
        inv[i]=power(i,mod-2);
    }
    vector<vector<ll>>w(n,vector<ll>(n));
    for(int i=r;i<n;++i) {
        for(int j=0;j<n;++j) {
            if(i!=j) {
                w[i][j]=ew(a[i],b[j],d[i][j],inv);
            }
        }
    }
    vector<vector<ll>>L(n-r,vector<ll>(n-r));
    for(int i=r;i<n;++i) {
        ll sum=accumulate(w[i].begin(),w[i].end(),0LL)%mod;
        for(int j=r;j<n;++j) {
            L[i-r][j-r]=i==j?sum:(mod-w[i][j])%mod;
        }
        L[i-r][x-r]=w[i][y];
    }
    printf("%lld\n",det(L));
}
```
