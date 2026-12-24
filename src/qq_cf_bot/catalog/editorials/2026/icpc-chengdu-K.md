# K · 保持距离

本版 C++17 已编译通过，与原版核对了 1 组样例输出，通过 800 组样例或独立检查器校验。

## 题意

VegiCat 正在执行一项扫雷任务。数轴上有 $n$ 颗地雷，第 $i$ 颗地雷位于整数坐标 $a_i$。地雷按坐标顺序编号，因此 $a_1\le a_2\le\cdots\le a_n$。地雷的坐标可以重复。

VegiCat 按照 $1,2,\ldots,n$ 的顺序，对每颗地雷各测试一次。对于第 $i$ 颗地雷，他选择一个整数坐标 $b_i$ 作为测试位置，该坐标可以为负数或零。这次测试的误差为 $|a_i-b_i|$。

对于每个 $2\le i\le n$，给定一个整数 $l_i$，表示第 $i-1$ 颗与第 $i$ 颗地雷的测试位置之间所需的最小距离。这些位置必须满足

$$|b_i-b_{i-1}|\ge l_i.$$

请帮助 VegiCat 最小化所有测试中的最大误差，即求

$$\min_{\substack{b_1,\ldots,b_n\in\mathbb{Z}\\|b_i-b_{i-1}|\ge l_i\quad(2\le i\le n)}}\left(\max_{1\le i\le n}|a_i-b_i|\right).$$

**时间限制：**1 秒。

第一行包含一个整数 $T$（$1\le T\le 10^4$），表示测试用例的数量。接下来是各个测试用例的描述。

每个测试用例的第一行包含一个整数 $n$（$2\le n\le 10^5$），表示地雷的数量。

第二行包含 $n$ 个整数 $a_1,a_2,\ldots,a_n$（$1\le a_i\le 10^9$），其中 $a_i$ 为第 $i$ 颗地雷的坐标。保证 $a_1\le a_2\le\cdots\le a_n$。

第三行包含 $n-1$ 个整数 $l_2,l_3,\ldots,l_n$（$1\le l_i\le 10^9$），其中 $l_i$ 为第 $i-1$ 颗与第 $i$ 颗地雷的测试位置之间所需的最小距离。

保证所有测试用例的 $n$ 之和不超过 $10^5$。

对于每个测试用例，输出一个整数，表示最大测试误差的最小可能值。

## 题解

**做法与正确性**

二分最大误差 $E$，第 $i$ 个位置只能取区间 $[L,R]=[a_i-E,a_i+E]$ 中的整数。设前一个位置的所有可达取值的最小、最大值分别为 $p,q$。一个候选 $b$ 能接在某个可达值后，当且仅当

$$b\le q-l_i\quad\text{或}\quad b\ge p+l_i.$$

必要性来自距离条件；充分性直接取达到的最大值 $q$ 或最小值 $p$。因此新的可达集合为 $[L,R]\cap(({-\infty},q-l_i]\cup[p+l_i,{+\infty}))$。检查它是否为空，并更新最小、最大值即可。集合内部即使有空洞，也不会影响下一步的存在性判定，因为极值确实可达。

误差越大越容易可行，故可以二分。上界 $10^9$ 一定足够：坐标交替选择 $a_i-10^9,a_i+10^9$，相邻距离至少 $10^9$。时间 $O(n\log 10^9)$，空间 $O(n)$。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        scanf("%d",&n);
        vector<ll>a(n),d(n);
        for(ll&x:a) {
            scanf("%lld",&x);
        }
        for(int i=1;i<n;++i) {
            scanf("%lld",&d[i]);
        }
        auto check=[&](ll e) {
            ll lo=a[0]-e,hi=a[0]+e;
            for(int i=1;i<n;++i) {
                ll L=a[i]-e,R=a[i]+e;
                ll le=min(R,hi-d[i]),rb=max(L,lo+d[i]);
                bool l=L<=le,r=rb<=R;
                if(!l && !r) {
                    return false;
                }
                lo=l?L:rb;
                hi=r?R:le;
            }
            return true;
        };
        ll lo=0,hi=1000000000;
        while(lo<hi) {
            ll mid=(lo+hi)/2;
            if(check(mid)) {
                hi=mid;
            }
            else {
                lo=mid+1;
            }
        }
        printf("%lld\n",lo);
    }
}
```
