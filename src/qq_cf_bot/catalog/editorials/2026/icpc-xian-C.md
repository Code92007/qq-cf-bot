# C · Cryptarithm

本版 C++17 已编译通过，通过 604 组样例或独立检查器校验。

## 题意

给定数组 $a,b$。可复制粘贴整个 $a$、删除元素并将保留元素增加或减少，三种操作有各自的费用，求得到 $b$ 的最小费用。

## 题解

**做法与正确性**

最终保留下来的元素一定按顺序来自若干份 $a$。每份 $a$ 付一次粘贴费 $x$，未保留的元素付删除费 $z$，保留的 $a_i$ 对齐到 $b_j$ 付 $y|a_i-b_j|$。不含任何保留元素的一整份副本可以删掉，费用非负，因此无须考虑。

处理完 $b$ 的前 $j$ 项后，用 `dp[i]` 表示当前最后一份副本已经处理了前 $i$ 项的最小费用。初始化 $j=0$ 时 `dp[i]=x+i*z`，即粘贴第一份并删掉前 $i$ 项。从上一层 `dp` 计算新的一层时，先算

$$B=\min_{0\le i\le n}\{dp[i]+(n-i)z+x\},$$

表示删掉上一份的剩余部分、再粘贴新的一份。然后按 $i=1,\ldots,n$ 计算

$$ndp[i]=\min\bigl(ndp[i-1]+z,\ dp[i-1]+y|a_i-b_j|,\ B+(i-1)z+y|a_i-b_j|\bigr).$$

三项分别为删除当前元素、在原副本中保留当前元素、在新副本中保留当前元素。令 `ndp[0]` 为无穷大，确保这一层已经匹配了 $b_j$。最后答案为 $\min_i dp[i]+(n-i)z$，不能漏掉末尾删除费用。每个合法对齐按最后一步都属于上述转移之一，转移也都对应合法操作，因此 DP 完备且正确。时间 $O(nm)$，额外空间 $O(n+m)$。费用使用 64 位整数。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        int n,m;
        ll x,y,z;
        scanf("%d%d%lld%lld%lld",&n,&m,&x,&y,&z);
        vector<ll>a(n+1),b(m+1);
        for(int i=1;i<=n;++i) {
            scanf("%lld",&a[i]);
        }
        for(int j=1;j<=m;++j) {
            scanf("%lld",&b[j]);
        }
        vector<ll>dp(n+1),ndp(n+1);
        for(int i=0;i<=n;++i) {
            dp[i]=x+i*z;
        }
        const ll INF=4000000000000000000LL;
        for(int j=1;j<=m;++j) {
            ll begin=INF;
            for(int i=0;i<=n;++i) {
                begin=min(begin,dp[i]+(n-i)*z+x);
            }
            ndp[0]=INF;
            for(int i=1;i<=n;++i) {
                ll cost=llabs(a[i]-b[j])*y;
                ndp[i]=min({ndp[i-1]+z,dp[i-1]+cost,
                             begin+(i-1)*z+cost});
            }
            dp.swap(ndp);
        }
        ll ans=INF;
        for(int i=0;i<=n;++i) {
            ans=min(ans,dp[i]+(n-i)*z);
        }
        printf("%lld\n",ans);
    }
}
```
