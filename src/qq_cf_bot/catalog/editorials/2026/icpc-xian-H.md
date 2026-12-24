# H · Hydra

本版 C++17 已编译通过，通过 3000 组样例或独立检查器校验。

## 题意

面对指定轮次的攻击，可购买永久护甲和每轮衰减的临时护甲。求挡住每次攻击的最小花费。

## 题解

**做法与正确性**

所有永久护甲的升级都能无害地提前到第一轮。因此只需选择最终等级 $M$，费用中永久部分为 $Mx$。固定 $M$，临时护甲只在攻击轮不足时补到 $\max(0,b_i-M)$ 即可；提前买临时护甲只会增加衰减，不会更好。

设 $R=\max_{j<i}(a_j+b_j)$，$c_i=\max(0,R-a_i)$，初始 $R=0$。由前面攻击留下、在第 $i$ 次攻击前仍存在的临时护甲恰为 $\max(0,c_i-M)$。所以，当 $b_i>c_i$ 时，本次购买量为

$$\max(0,b_i-M)-\max(0,c_i-M);$$

否则购买量为零。随后更新 $R\gets\max(R,a_i+b_i)$。这个式子在 $M<c_i$ 时是常数 $b_i-c_i$，在 $c_i<M<b_i$ 时斜率为 -1，在 $M>b_i$ 时为零。因此总费用在断点 $c_i$ 处斜率减 $y$，在 $b_i$ 处斜率加 $y$，永久护甲贡献恒定斜率 $x$。

直接算 $M=0$ 时的费用，排序全部断点，按斜率积分扫描并维护最小值即可。总费用未必是凸函数，不能无证明地用三分。所有断点均为整数，各段线性，故最小值一定在零或某个断点处取得；最后一段斜率为正，不会漏掉更右边的解。时间 $O(n\log n)$，空间 $O(n)$。中间费用可能很大，用 `__int128`；最优解至多为全部购买永久护甲的费用，能放入 64 位。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
using i128=__int128_t;
int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        ll x,y;
        scanf("%d%lld%lld",&n,&x,&y);
        vector<pair<ll,ll>>events;
        ll envelope=0;
        i128 cost=0;
        for(int i=0;i<n;++i) {
            ll a,b;
            scanf("%lld%lld",&a,&b);
            ll c=max(0LL,envelope-a);
            if(b>c) {
                cost+=(i128)(b-c)*y;
                events.push_back({c,-y});
                events.push_back({b,y});
            }
            envelope=max(envelope,a+b);
        }
        sort(events.begin(),events.end());
        i128 best=cost,slope=x;
        ll last=0;
        for(auto [at,delta]:events) {
            cost+=slope*(at-last);
            best=min(best,cost);
            slope+=delta;
            last=at;
        }
        printf("%lld\n",(ll)best);
    }
}
```
