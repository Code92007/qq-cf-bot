# H · 区间和

本版 C++17 已编译通过。

## 题意

**这是一道双次运行题（multi-pass problem）。**

VegiCat 和 VegiDog 分两个阶段游戏。VegiCat 获得正整数 $n,m$ 和正整数序列 $A=(a_1,\ldots,a_n)$，必须选择一个包含 $n$ 个**互不相同区间**的集合 $S$。每个区间 $[l,r]$ 满足 $1\le l\le r\le n$，并且

$$\sum_{[l,r]\in S}(r-l+1)=m.$$

之后计算

$$s=\sum_{[l,r]\in S}\sum_{i=l}^{r}a_i.$$

VegiDog 只获得 $n,s,A$，**不会获得 $m$**，必须猜出 $m$。请为 VegiCat 设计构造策略，并为 VegiDog 设计猜测策略。

**时间限制：**1 秒。**空间限制：**1024 MB。

同一个程序会运行两次，第一次扮演 VegiCat，第二次扮演 VegiDog。首先读取字符串 `cat` 或 `dog` 确定身份。两次运行的测试用例数量及顺序相同，对应测试用例的 $n,A$ 也相同。

**第一次运行：**第一行为 `cat`。第二行包含 $T$（$1\le T\le2\cdot10^4$）。每个测试用例第一行包含 $n,m$（$1\le n\le2\cdot10^5$，$n\le m\le M$），其中 $M$ 是从 $[1,n]$ 中选取 $n$ 个互不相同子区间时，长度和的最大可能值。第二行包含 $a_1,\ldots,a_n$（$1\le a_i\le10^8$）。

**第二次运行：**第一行为 `dog`。第二行包含 $T$（$1\le T\le2\cdot10^4$）。每个测试用例第一行包含 $n,s$（$1\le n\le2\cdot10^5$），其中 $s$ 由第一次运行输出的区间计算得到。第二行包含同一序列 $A$。

每次运行均保证所有测试用例的 $n$ 之和不超过 $2\cdot10^5$。

**第一次运行：**每个测试用例输出 $n$ 行，每行两个整数 $l,r$，表示一个选定区间。必须满足 $1\le l\le r\le n$，这 $n$ 个区间必须两两不同，且长度和恰好为 $m$。两个区间不同，当且仅当它们的左端点或右端点不同。输出顺序不限。

**第二次运行：**每个测试用例输出一行一个整数，表示猜测的 $m$。

**每次运行输出完所有内容后，必须刷新输出缓冲区。**C/C++ 可以使用 `fflush(stdout)` 或 `cout.flush()`，Java 可以使用 `System.out.flush()`，Python 可以使用 `sys.stdout.flush()`。

## 题解

**固定终点：最长的 n 个区间**

将全部区间按长度降序、左端点升序排序，选前 $n$ 个，记为目标区间 $I_1,\ldots,I_n$。它们的长度和显然就是题目允许的最大值 $M$。这些区间可以在 $O(n)$ 次枚举中生成。

给每个目标区间匹配一个属于它的不同位置 $p_i$，使这些位置恰好是 $1..n$。按右端点升序处理目标，每次取不小于左端点的最小未用位置，就是标准区间匹配贪心。

为什么一定匹配成功？这 $n$ 个最长区间两两相交：$n\ge5$ 时长度大于 $n/2$ 的区间已有至少 $n$ 个；$n=1,2,3,4$ 可直接列出。任取 $k$ 个目标区间，其并集于是为某段连续的 $d$ 个位置。长度分别为 $d+1,\ldots,n$ 的 $n-d$ 个前缀区间，都比这 $k$ 个区间长，必定也在选出的前 $n$ 个区间中，且不属于这个子集。因此 $k+(n-d)\le n$，即 $k\le d$，满足 Hall 条件。贪心的交换论证保证它能找到这份完美匹配。

**从 n 到 M 的规范链**

起点是 $n$ 个互不相同的单点区间 $[p_i,p_i]$，长度和为 $n$。按目标编号依次处理：把当前区间先向左扩展到 $I_i$ 的左端点，再向右扩展到右端点，每次只扩一格。全部完成后到达长度和 $M$。

中途始终有 $n$ 个互异区间。已完成目标的长度不小于当前目标；当前区间未完成时长度更短，不会和已完成目标相同，完成时目标本来互异。尚未处理的是不同的单点；当前一旦开始增长就不是单点，开始前所有单点也不同。所以每个整数长度和都对应合法输出。

每扩一格，总权重和增加对应的正整数 $a_j$，因此规范链上的 $s(m)$ 严格递增。狗知道相同的 $A$，可以重建整条链并二分唯一的 $m$。

**不实际走完平方级步骤**

第 $i$ 个目标从单点扩到完整区间，需要 $|I_i|-1$ 步，权重增量是该区间元素和减 $a_{p_i}$。预处理这两个量的前缀和，给定 $m-n$ 次扩展后，二分定位正在处理的目标；之前的目标完整、之后的仍是单点，当前的左右端点直接计算。数组前缀和使一次 $s(m)$ 查询只需 $O(\log n)$。

猫按这个规则输出 $n$ 个区间；狗二分 $m$。注意题目示例的猫可以使用别的合法策略，不能要求本策略的狗单独解码另一个策略产生的示例数据；必须用同一份程序的两次运行检验。

**正确性与复杂度**

匹配保证规范链起点合法，逐步扩展保证整条链合法并覆盖全部允许的 $m$，正权值保证权重和严格单调，因此二分解码恰好得到猫的输入。

构造及匹配 $O(n\log n)$；猫另需 $O(n)$ 输出，狗另需 $O(\log M\log n)$ 查询，空间 $O(n)$。长度总和及权重和使用 64 位整数；最大权重和不超过 $4\cdot10^{18}$。两次运行输出完毕都要刷新缓冲区。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2e6+10;
char buf[N];
bool read(string&s) {
    if(scanf("%2000000s",buf)!=1) {
        return false;
    }
    s=buf;
    return true;
}

int main() {

    string role;
    read(role);
    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        ll val;
        scanf("%d%lld",&n,&val);
        vector<ll>a(n+1),sum(n+1);
        for(int i=1;i<=n;++i) {
            scanf("%lld",&a[i]);
            sum[i]=sum[i-1]+a[i];
        }
        vector<pair<int,int>>tar;
        for(int len=n;len>=1 && int(tar.size())<n;--len) {
            for(int l=1;l+len-1<=n && int(tar.size())<n;++l) {
                tar.emplace_back(l,l+len-1);
            }
        }
        vector<int>order(n),start(n);
        iota(order.begin(),order.end(),0);
        sort(order.begin(),order.end(),[&](int i,int j) {
            if(tar[i].second!=tar[j].second) {
                return tar[i].second<tar[j].second;
            }
            return tar[i].first<tar[j].first;
        });
        set<int>unused;
        for(int i=1;i<=n;++i) {
            unused.insert(i);
        }
        for(int i:order) {
            auto it=unused.lower_bound(tar[i].first);
            assert(it!=unused.end() && *it<=tar[i].second);
            start[i]=*it;
            unused.erase(it);
        }
        vector<ll>cost(n+1),gain(n+1);
        for(int i=0;i<n;++i) {
            auto [l,r]=tar[i];
            cost[i+1]=cost[i]+r-l;
            gain[i+1]=gain[i]+sum[r]-sum[l-1]-a[start[i]];
        }
        auto partial=[&](int i,ll steps) {
            auto [l,r]=tar[i];
            int p=start[i];
            ll l1=min<ll>(steps,p-l);
            return pair<int,int>{p-int(l1),p+int(steps-l1)};
        };
        auto val1=[&](ll m) {
            ll steps=m-n;
            int full=int(upper_bound(cost.begin(),cost.end(),steps)-
                          cost.begin())-
                      1;
            ll res=sum[n]+gain[full];
            if(full<n) {
                auto [l,r]=partial(full,steps-cost[full]);
                res+=sum[r]-sum[l-1]-a[start[full]];
            }
            return res;
        };
        if(role=="cat") {
            ll steps=val-n;
            int full=int(upper_bound(cost.begin(),cost.end(),steps)-
                          cost.begin())-
                      1;
            for(int i=0;i<n;++i) {
                pair<int,int>seg=i<full?tar[i]
                                    :i==full
                                        ?partial(i,steps-cost[i])
                                        :pair<int,int>{start[i],start[i]};
                printf("%d %d\n",seg.first,seg.second);
            }
        }
        else {
            ll lo=n,hi=n+cost[n];
            while(lo<hi) {
                ll mid=(lo+hi)/2;
                if(val1(mid)>=val) {
                    hi=mid;
                }
                else {
                    lo=mid+1;
                }
            }
            printf("%lld\n",lo);
        }
    }
    fflush(stdout);
}
```
