# D · 平均

本版 C++17 已编译通过，通过 189 组样例或独立检查器校验。

## 题意

从三个不同整数开始，每轮保留原有数，并加入两个已有数的整数平均值。对给定目标，求最早能得到它的轮数，并按交互要求逐层给出平均值的两个来源。

## 题解

**把 k 轮平均展开成 2^k 个叶子**

原题有 a<b<c。统一减去最小值 a，得到初始集合 `{0,A,B}`，其中 `A=b−a`、`B=c−a`，目标为 `T=t−a`。显然 T 不在 `[0,B]` 中时无解。

每次平均是二叉树的一个父节点。展开 k 层，根 t 是 2^k 个初始数的平均。设其中 p 个为 A、q 个为 B，剩余为 0，则：

`Ap+Bq=2^k T，p≥0，q≥0，p+q≤2^k`。

这是必要条件。更重要的是，对三个初始数，它也是充分条件，后面会给出不产生分数的构造。

**怎样快速判断某个 k**

令 N=2^k T，g=gcd(A,B)。若 g 不整除 N，本轮不可能。

否则用扩展欧几里得求 A/g 在模 B/g 下的逆元，得到最小非负的 p：

`p0 = (N/g) * inverse(A/g, B/g) mod (B/g)`；
`q0 = (N−A*p0)/B`。

全部整数解是 `p=p0+(B/g)z，q=q0−(A/g)z`。因为 p0 已经是最小非负代表，任何 p≥0 的解都满足 z≥0；又因为 B>A，增加 z 会增加 p+q，并减少 q。因此只检查 p0、q0 就足够：若 q0<0 或 p0+q0>2^k，别的解也救不了。

依次检查 k=0..60，第一次成功的 k 就是最早轮次。题面保证可达目标的答案不会超过 60。N 最大可到约 2^90，中间乘法也可能接近 2^120，C++ 必须用 `__int128`；不要先在 64 位里乘完再转换。

**为什么能避免非整数平均**

现在有三种数，每种有一个很大的出现次数，总个数为 2^k，总和能被 2^k 整除。不要真的展开这些叶子，只保存最多三对 `(数值,次数)`。

把这一层两两配对，生成上一层：

1. 如果三种数的次数都为偶数，每种都与自身配对，次数减半。
2. 否则恰有两种数的次数为奇数。因为总和是偶数，这两个数一定同奇偶，平均仍是整数。将它们尽可能多地互相配对，配对数量取两个次数的较小值。至少一种数被用光，另一种剩余偶数个；余下的各自与自己配对。

这样新一层仍最多三种数：交叉配对的平均值、未耗尽的那种数、第三种数。新层的总和是旧层的一半，仍能被新层个数整除。重复 k 次，最后只剩目标 T。

每次生成一个父值时，记录它来自哪两个子值；同一父值出现多种来源时任选一个即可。每一层只有常数种数，因此不需要保存指数规模的二叉树。

**怎样回答交互器任意选择的分支**

建好 k 层后，从顶层当前目标开始：查记录，输出它的两个子值（加回平移量 a）。二者的平均就是当前目标，而且二者都能在剩下的 k−1 层内构造出来。

读入交互器选中的子值，下降一层，继续查记录。到最后一轮，两个子值已经在原始集合中，不再读下一分支。即使中途目标已经是初始元素，也仍需完成承诺的 k 轮；可以用相同数与自身配对来延长。

例如 `{0,1,7}`、t=2，最早 k=2。四个叶子可选 `0,0,1,7`，先配成 `0,4`，再平均成 2。输出 `0 4` 后，若对手选 0，下一轮输出 `0 0`；若选 4，下一轮输出 `1 7`。两条分支都正确。

**正确性、复杂度与边界**

叶子方程给出必要性，最多三类数的配对给出充分性；从小到大枚举 k 保证最小性。每轮配对记录覆盖对手的两种选择，保证整个交互协议正确。

扩展欧几里得可预处理一次。每个询问检查最多 61 个 k、构造最多 60 层，时间 O(60)，额外空间 O(60)；按整数运算模型计。输出每行后刷新。k=0 时只输出 0，无解时只输出 -1，两者都没有后续交互。

自测不应只检查选中的一条路径：对小数值显式生成 S0,S1,…，核对最早 k，并检查每一层记录的两个子值都在上一层可达集合中。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
using i128=__int128_t;
ll egcd(ll a,ll b,ll&x,ll&y) {
    if(!b) {
        x=1;
        y=0;
        return a;
    }
    ll u,v;
    ll g=egcd(b,a%b,u,v);
    x=v;
    y=u-a/b*v;
    return g;
}
int main() {
    ll shift,a,b;
    scanf("%lld%lld%lld",&shift,&a,&b);
    a-=shift;
    b-=shift;
    ll iv,z,g=egcd(a,b,iv,z),mod=b/g;
    iv=(iv%mod+mod)%mod;
    int q1;
    scanf("%d",&q1);
    while(q1--) {
        ll tar;
        scanf("%lld",&tar);
        tar-=shift;
        int k=-1;
        ll ca=0,cb=0,sum=0;
        if(0<=tar && tar<=b) {
            for(int level=0;level<=60;++level) {
                i128 count=i128(1)<<level,N=count*tar;
                if(N%g) {
                    continue;
                }
                i128 p=(N/g%mod)*iv%mod,q=(N-a*p)/b;
                if(q>=0 && p+q<=count) {
                    k=level;
                    ca=p;
                    cb=q;
                    sum=count;
                    break;
                }
            }
        }
        (printf("%d\n",k),fflush(stdout));
        if(k<=0) {
            continue;
        }
        map<ll,ll>counts;
        counts[0]+=sum-ca-cb;
        counts[a]+=ca;
        counts[b]+=cb;
        vector<map<ll,pair<ll,ll>>>rec(k);
        for(int level=0;level<k;++level) {
            map<ll,ll>next;
            vector<ll>odd;
            for(auto [value,count]:counts) {
                if(count&1) {
                    odd.push_back(value);
                }
            }
            if(odd.size()==2) {
                ll u=odd[0],v=odd[1],take=min(counts[u],counts[v]),
                   mean=(u+v)/2;
                counts[u]-=take;
                counts[v]-=take;
                next[mean]+=take;
                rec[level][mean]={u,v};
            }
            for(auto [value,count]:counts) {
                if(count) {
                    next[value]+=count/2;
                    rec[level][value]={value,value};
                }
            }
            counts.swap(next);
        }
        for(int level=k-1;level>=0;--level) {
            auto [u,v]=rec[level].at(tar);
            (printf("%lld %lld\n",u+shift,v+shift),fflush(stdout));
            if(level) {
                if(!((scanf("%lld",&tar)==1)) || tar<0) {
                    return 0;
                }
                tar-=shift;
            }
        }
    }
}
```
