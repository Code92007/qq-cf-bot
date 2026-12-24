# D · 砝码

本版 C++17 已编译通过，与原版核对了 1 组样例输出，通过 300 组样例或独立检查器校验。

## 题意

给定若干可买的砝码及其价格。要求在任意一枚购买的砝码遗失后，仍可用剩余砝码凑出指定范围内所有整数质量，求最少花费。

有多组测试数据。第一行输入一个整数 $T$（$1 \le T \le 500$），表示测试数据组数。对于每组测试数据：

第一行输入两个整数 $n$ 和 $m$（$1 \le n, m \le 5000$），表示可购买的砝码数量与您的预算。

对于接下来的 $n$ 行，第 $i$ 行输入两个整数 $w_i$ 和 $c_i$（$1 \le w_i \le 10^9$，$1 \le c_i \le 5000$），表示第 $i$ 枚砝码的质量与价格。

保证所有测试数据中 $n$ 的总和与 $m$ 的总和均不超过 $5000$。

每组测试数据输出一行，包含一个整数，表示所购砝码的最大总质量。

## 题解

**抗一次遗失的判定**

选出的质量按 $w_1\le\cdots\le w_t$ 排列。条件等价于

$$w_1\le1,\qquad w_i\le1+\sum_{j=1}^{i-2}w_j\quad(i\ge2).$$

对于 $w_i$，最坏情况是前面的最大砝码 $w_{i-1}$ 丢失；剩余前缀必须能接上它。这个条件也充分：无论丢掉哪一枚，保留下来的排序序列都满足普通完备性判定。单枚质量一和空集也合法。

若已有合法集合总重为 $S$、最大质量为 $L$，按质量递增加入 $w$ 的条件就是

$$w\le E=S-L+1.$$

加入后新状态为 $(S+w,S+1)$，这里第二项是新集合下一次允许接入的最大质量。

**每个花费维护一条前沿**

将所有商品按质量排序。对每个精确花费，维护状态 $(S,E)$ 的栈，使得从栈底到栈顶 $S$ 严格递增、$E$ 严格递减。当前质量为 $w$ 时，所有 $E<w$ 的状态永久失效，恰好位于栈顶，直接弹出。

剩余状态中，总重最大的栈顶是本次转移的最优前驱：它生成的新状态在总重和有效上限两方面都支配其他前驱。

处理商品 $(w,c)$ 时，花费从 $m$ 递减到 $c$。设前驱栈顶总重为 $S$，候选为 $(S+w,S+1)$。对目标花费的栈：

1. 删除已经失效的栈顶。
2. 若旧栈顶总重不小于新总重，丢弃候选。
3. 否则，弹出所有有效上限不大于新上限的栈顶，再压入候选。

第二步为何安全？旧状态的最大质量 $L'\le w$，若旧总重 $S'\ge S+w$，则 $E'=S'-L'+1\ge S+1$，旧状态同时支配候选。第三步删除的状态则被候选同时支配。由此保持前沿的两种单调性。

**初始状态和答案**

花费零的栈只有 $(0,1)$，其余为空。每次生成合法候选时更新全局最大总重。已经过期的状态不能继续加入更重砝码，但它仍然是合法的最终购买方案，因此不能只在最后扫描存活状态求答案。

花费倒序保证同一商品最多使用一次。所有生成的状态最多入栈、出栈各一次，时间 $O(nm)$，最坏空间 $O(nm)$。使用两个 64 位整数存一状态；最大约 $nm$ 个状态，注意紧凑存储与容量管理，避免对象或指针造成过大内存开销。总重可能超过 32 位。

验证枚举购买子集，并对每次遗失后剩余集合枚举全部子集和，与上述前沿背包对拍。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
struct State {
    ll sum,expiry;
};
int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        int n,m;
        scanf("%d%d",&n,&m);
        vector<pair<ll,int>>items(n);
        for(auto&p:items) {
            scanf("%lld%d",&p.first,&p.second);
        }
        sort(items.begin(),items.end());
        vector<vector<State>>dp(m+1);
        dp[0].push_back({0,1});
        ll ans=0;
        for(auto [w,c]:items) {
            for(int cost=m;cost>=c;--cost) {
                auto&src=dp[cost-c];
                while(!src.empty() && src.back().expiry<w) {
                    src.pop_back();
                }
                if(src.empty()) {
                    continue;
                }
                State next{src.back().sum+w,src.back().sum+1};
                ans=max(ans,next.sum);
                auto&dst=dp[cost];
                while(!dst.empty() && dst.back().expiry<w) {
                    dst.pop_back();
                }
                if(!dst.empty() && dst.back().sum>=next.sum) {
                    continue;
                }
                while(!dst.empty() && dst.back().expiry<=next.expiry) {
                    dst.pop_back();
                }
                dst.push_back(next);
            }
        }
        printf("%lld\n",ans);
    }
}
```
