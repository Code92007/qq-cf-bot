# A · 极简主义：把编号等差转化为因子集合判定

本版 C++17 已编译通过，与原版核对了 1 组样例输出。

## 题意

已知 \(n\) 的质因数分解。将 \(n\) 的全部正因子递增排列，并从 1 开始编号。

要求统计有多少个 \(1\le m\le n\)，使得其中能够整除 \(m\) 的因子，其编号构成等差数列。一项或两项的数列也算等差数列。

虽然 \(n\) 可达 \(9\times10^{18}\)，但题面给出的正因子个数上界只有 \(153600\)。因此，我们应当枚举因子，而不是枚举 \(m\)。

输入的第一行包含一个整数 $T$ ($1 \le T \le 10$)，表示测试数据组数。

对于每组数据，整数 $n$ 以如下质因数分解的形式给出：

第一行包含一个整数 $k$ ($1 \le k \le 15$)，表示 $n$ 的不同质因子的个数。

接下来 $k$ 行，第 $i$ 行包含两个整数 $p_i$ ($p_i \ge 2$) 和 $a_i$ ($a_i \ge 1$)，表示 $n = \prod_{i=1}^{k} p_i^{a_i}$。保证所有 $p_i$ 均为互不相同的质数，且 $2 \le n \le 9 \times 10^{18}$。

对于每组数据，输出一行一个整数，表示答案。

## 题解

**核心推导**

**用 gcd 合并具有相同性质的 m**

令

\[
g=\gcd(n,m).
\]

对任意 \(d\mid n\)，有

\[
d\mid m\iff d\mid g.
\]

所以，题目选出的因子恰好是 \(g\) 的全部正因子，是否满足条件只与 \(g\) 有关。

对于固定的 \(g\mid n\)，令 \(m=gt\)，则

\[
\gcd(n,m)=g
\iff
\gcd\left(\frac ng,t\right)=1,
\qquad 1\le t\le\frac ng.
\]

因此，满足 \(\gcd(n,m)=g\) 的 \(m\) 一共有

\[
\varphi\left(\frac ng\right)
\]

个。答案变为

\[
\boxed{\sum_{\substack{g\mid n\\g\text{ 的因子编号构成等差数列}}}
\varphi\left(\frac ng\right)}.
\]

接下来只需高效判定哪些 \(g\) 合法。

**公差只有 k 种可能**

设排序后的因子表为

\[
x_0=1<x_1<\cdots<x_{D-1}=n.
\]

这里使用从 0 开始的下标。题目中的编号等于下标加 1，整体平移不影响是否为等差数列。

对于 \(g=1\)，只有因子 1，必然合法，贡献为 \(\varphi(n)\)。

考虑 \(g>1\)。它的最小非平凡因子一定是它的最小质因子，记为 \(p\)。由于 \(g\mid n\)，\(p\) 必然也是输入中的某个质因子。

设 \(p=x_s\)。那么 \(g\) 的因子下标中，最小的两项必然为

\[
0,\ s.
\]

如果这些下标构成等差数列，公差就只能是 \(s\)。

因此，我们只需要枚举输入中的 \(k\) 个质因子，由每个质因子的位置确定一种公差，而不需要枚举所有可能的公差。

**固定公差，枚举等差数列的终点**

固定一个质因子 \(p=x_s\)。合法的下标集合一定具有形式

\[
0,s,2s,\ldots,qs,\qquad q\ge1.
\]

由于 \(g\) 是自身最大的因子，所以末项对应的数必须就是 \(g\)：

\[
g=x_{qs}.
\]

于是，只需依次考虑因子表中的

\[
x_s,x_{2s},x_{3s},\ldots
\]

作为候选 \(g\)。关键在于，如何快速检查选出的这些数是否恰好为 \(g\) 的全部因子。

**LCM 保证包含，因子个数保证相等**

定义

\[
L_q=\operatorname{lcm}(x_0,x_s,x_{2s},\ldots,x_{qs}).
\]

对于候选 \(g=x_{qs}\)，有如下充要条件：

\[
\boxed{L_q=g\quad\text{且}\quad\tau(g)=q+1}.
\]

原因如下：

- 因为候选 \(g\) 本身就在选出的集合中，所以 \(L_q=g\) 当且仅当所有选出的数都整除 \(g\)。这保证选出的集合包含于 \(g\) 的因子集合。
- 选出的数共有 \(q+1\) 个，且互不相同。如果 \(\tau(g)=q+1\)，两边集合的大小也相同，因此它们必须完全相等。

这两个条件必须同时检查。仅比较编号和因子个数，不能保证等差位置上的数都整除 \(g\)。

LCM 可以递推维护：

\[
L_q=\operatorname{lcm}(L_{q-1},x_{qs})
=\frac{L_{q-1}}{\gcd(L_{q-1},x_{qs})}\cdot x_{qs}.
\]

所有参与运算的数都是 \(n\) 的因子，所以每个 \(L_q\) 也整除 \(n\)，不会超过 \(n\)。

**枚举因子时一并计算所需信息**

已知

\[
n=\prod_{i=1}^k p_i^{a_i}.
\]

对每个因子

\[
g=\prod_{i=1}^k p_i^{b_i},\qquad 0\le b_i\le a_i,
\]

递归枚举指数，并同时计算：

\[
g=\prod p_i^{b_i},\qquad
\tau(g)=\prod(b_i+1),\qquad
\varphi(n/g)=\prod\varphi(p_i^{a_i-b_i}).
\]

其中

\[
\varphi(p^e)=
\begin{cases}
1,&e=0,\\
p^{e-1}(p-1),&e\ge1.
\end{cases}
\]

这样每个因子都保存三个字段：数值、因子个数、贡献。按数值排序后即可直接使用，无需再次分解任何整数。

**完整算法**

1. 预处理各质因子的幂及对应的欧拉函数值。
2. 枚举 \(n\) 的全部因子，同时计算 \(\tau(g)\) 和 \(\varphi(n/g)\)，然后排序。
3. 将答案初始化为 \(\varphi(n)\)，处理 \(g=1\)。
4. 对每个输入质因子 \(p\)：
   - 二分找到它在因子表中的下标 \(s\)。
   - 从下标 \(s\) 开始，每次增加 \(s\)，递推维护所选元素的 LCM。
   - 当前下标为 \(qs\) 时，如果 LCM 等于当前因子，且当前因子的因子个数为 \(q+1\)，就加入它的贡献。
5. 输出答案。

**正确性证明**

**引理 1：固定 gcd 的贡献为欧拉函数**

对于任意 \(g\mid n\)，满足 \(\gcd(n,m)=g\) 的整数 \(m\in[1,n]\) 与满足

\[
1\le t\le n/g,\qquad \gcd(t,n/g)=1
\]

的整数 \(t\) 通过 \(m=gt\) 一一对应，因此其数量为 \(\varphi(n/g)\)。同时，题目选出的因子恰好为 \(g\) 的全部因子。

**引理 2：每个合法的 g>1 都会被检查**

设 \(g\) 的最小质因子为 \(p=x_s\)。\(g\) 的最小两个因子是 1 和 \(p\)，对应下标 0 和 \(s\)，所以合法等差数列的公差必为 \(s\)。

算法枚举了 \(n\) 的每个质因子，因而会枚举到 \(p\)。由于 \(g\) 是其因子集合的最大值，其下标必为某个 \(qs\)，算法也会检查到这个终点。

**引理 3：算法的判定条件与合法性等价**

固定公差 \(s\) 和终点 \(g=x_{qs}\)。

如果算法接受，则 \(L_q=g\)，说明 \(x_0,x_s,\ldots,x_{qs}\) 全部是 \(g\) 的因子；又有 \(\tau(g)=q+1\)，所以这些数恰好为 \(g\) 的全部因子。它们的下标构成等差数列，因此 \(g\) 合法。

反过来，如果 \(g\) 的全部因子恰好位于这些下标，它们共有 \(q+1\) 个，且包含 \(g\) 本身，所以 \(\tau(g)=q+1\)、\(L_q=g\)，算法一定接受。

**引理 4：合法的 g 不会重复计数**

\(g=1\) 只在初始化时计数。

对于 \(g>1\)，其最小质因子唯一，因此合法编号等差数列的公差唯一。根据引理 3，任何接受 \(g\) 的扫描都必须使用这个公差，所以 \(g\) 不会被不同扫描重复计数。

**定理**

由引理 2、3、4，算法恰好计入所有合法的 \(g\)，且每个只计入一次。再由引理 1，每个 \(g\) 的贡献恰好是对应的合法 \(m\) 数量。因此算法输出题目所求答案。

**复杂度**

令 \(D=\tau(n)\)，各质因子对应的公差为 \(s_i\)。LCM 更新总次数为

\[
S=\sum_{i=1}^k\left\lfloor\frac{D-1}{s_i}\right\rfloor.
\]

将质因子递增排列为 \(p_1<p_2<\cdots<p_k\)。在 \(p_i\) 前面至少有 1 和前 \(i-1\) 个质因子，因此其从 0 开始的下标满足 \(s_i\ge i\)。于是

\[
S\le(D-1)\sum_{i=1}^k\frac1i=(D-1)H_k.
\]

因为 \(k\le15\)，有 \(H_k<3.319\)。即使 \(D=153600\)，每组数据也只有约 51 万次 LCM 更新。

预处理质数幂需要 \(O(\sum a_i)\) 时间。枚举因子的递归树中，每个非叶结点至少有两个孩子，叶子数为 \(D\)，因此结点总数为 \(O(D)\)。排序需要 \(O(D\log D)\)，每次 GCD 运算需要 \(O(\log n)\) 时间。

每组数据总时间复杂度为

\[
\boxed{O(D\log D+D H_k\log n+\sum a_i)}.
\]

空间复杂度为 \(O(D+k+\sum a_i)\)，在本题中可简写为 \(O(D)\)。

**边界与易错点**

- **从 0 开始的下标与从 1 开始的编号不要混淆。** 若质因子位于下标 \(s\)，公差就是 \(s\)，不是 \(s+1\)。
- **\(g=1\) 单独处理。** 它对应只有一项的等差数列，贡献为 \(\varphi(n)\)。
- **两项数列自然合法。** 每次扫描的第一个候选就是对应质因子 \(p\)，必然通过判定。
- **不能只检查因子个数。** 还必须用 LCM 确保所选的每个数都整除候选 \(g\)。
- **\(\varphi(1)=1\)。** 当 \(g=n\) 时，其贡献是 1，对应 \(m=n\)。
- **输入中的质因子不一定有序。** 代码会排序；枚举出的全部因子也必须按数值排序。
- **使用有符号 64 位整数。** \(n\le9\times10^{18}<2^{63}-1\)，答案也不超过 \(n\)。因子、欧拉函数及其枚举过程中的部分乘积均不超过 \(n\)。
- **LCM 必须先除后乘。** 使用 \((L/\gcd(L,x))\cdot x\)，其结果始终整除 \(n\)，因此不会溢出；直接计算 \(L\cdot x\) 则可能溢出。
- **不要在 LCM 大于当前候选时提前停止。** 后续更大的候选仍有可能合法，例如 \(g=n\)。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

using int64=ll;

struct Factor {
    int64 p;
    int a;
    vector<int64>power;
    vector<int64>phi;
};

struct DivisorInfo {
    int64 val;
    int dc;
    int64 ways;
};

int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        int k;
        scanf("%d",&k);

        vector<Factor>factors(k);
        int td=1;

        for(auto&f:factors) {
            scanf("%lld%d",&f.p,&f.a);
            td*=f.a+1;

            f.power.assign(f.a+1,1);
            f.phi.assign(f.a+1,1);
            for(int e=1;e<=f.a;++e) {
                f.power[e]=f.power[e-1]*f.p;
                f.phi[e]=f.power[e-1]*(f.p-1);
            }
        }

        sort(factors.begin(),factors.end(),
             [](const Factor&a,const Factor&b) { return a.p<b.p;});

        vector<DivisorInfo>divisors;
        divisors.reserve(td);

        auto generate=[&](auto && self,int index,int64 val,int dc,
                           int64 ways) -> void {
            if(index==k) {
                divisors.push_back({val,dc,ways});
                return;
            }

            const Factor&f=factors[index];
            for(int b=0;b<=f.a;++b) {
                self(self,index+1,val*f.power[b],dc*(b+1),
                     ways*f.phi[f.a-b]);
            }
        };

        generate(generate,0,1,1,1);

        sort(divisors.begin(),divisors.end(),
             [](const DivisorInfo&a,const DivisorInfo&b) {
                 return a.val<b.val;
             });

        const int D=static_cast<int>(divisors.size());
        int64 ans=divisors[0].ways;

        for(const Factor&f:factors) {
            auto it=lower_bound(divisors.begin(),divisors.end(),f.p,
                                 [](const DivisorInfo&item,int64 val) {
                                     return item.val<val;
                                 });
            int step=static_cast<int>(it-divisors.begin());

            int64 cl=1;
            for(int pos=step,terms=2;pos<D;pos+=step,++terms) {
                const DivisorInfo&now=divisors[pos];
                cl=(cl/gcd(cl,now.val))*now.val;

                if(cl==now.val && now.dc==terms) {
                    ans+=now.ways;
                }
            }
        }

        printf("%lld\n",ans);
    }

    return 0;
}
```
