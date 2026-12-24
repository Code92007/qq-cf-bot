# A · 平均值的平均值

本版 C++17 已编译通过，与原版核对了 1 组样例输出。

## 题意

在线段树中，每个非叶节点错误地将两个子节点的值直接取平均，查询合并时也采用同样的做法。

需要统计多少个区间 `[L,R]`，其查询结果仍然恰好等于真实平均值

$$\frac{L+R}{2}.$$

所有运算必须精确，不能用浮点误差判断相等。

第一行包含一个整数 $T$（$1\le T\le 10^{4}$），表示测试用例的数量。接下来是各个测试用例的描述。

接下来的 $T$ 行，每行包含一个整数 $n$（$1\le n\le 10^{6}$），表示序列的长度。

保证所有测试用例的 $n$ 之和不超过 $2\cdot 10^{6}$。

对于每个测试用例，输出一个整数，表示 VegiCat 的查询过程返回值恰好等于真实平均值的区间 $[L,R]$ 的数量。

## 题解

**核心推导**

**子问题只与长度有关**

考虑一个长度为 `m` 的节点。令

$$a=\left\lceil\frac m2\right\rceil,\qquad b=\left\lfloor\frac m2\right\rfloor.$$

它的左右子树长度分别为 `a`、`b`。

如果把所有元素同时加上常数 `c`，每次平均的结果也会加上 `c`，因此所有建树值和查询结果都会整体增加 `c`。真实平均值同样增加 `c`，所以一个区间是否正确不会改变。

于是，任意长度为 `m` 的节点，都可以转化为局部序列

$$1,2,\ldots,m.$$

定义：

- `F(m)`：长度为 `m` 的局部序列中，正确区间的数量。
- `P_m(i)`：查询局部前缀 `[1,i]` 的结果。
- `S_m(i)`：查询局部后缀 `[i,m]` 的结果。
- `V_m`：整个节点的建树值，即 `P_m(m)=S_m(1)`。

右子树的局部序列是 `1,2,…,b`，实际元素则整体增加了 `a`。

**跨越分界线的区间变成误差配对**

完全位于左、右子树内的正确区间，分别贡献 `F(a)` 和 `F(b)`。

剩下的区间一定可以写成

$$[L,a+t],\qquad 1\le L\le a,\quad 1\le t\le b.$$

其查询结果为

$$\frac{S_a(L)+a+P_b(t)}2.$$

真实平均值为

$$\frac{L+a+t}2.$$

两者相等，当且仅当

$$S_a(L)-L=t-P_b(t).$$

这就是本题的关键：

> 左侧每个后缀产生一个误差 `S_a(L)-L`，右侧每个前缀产生一个误差 `t-P_b(t)`。只需统计两类误差相等的配对数量。

若某个误差在左、右两类中分别出现 `c_left`、`c_right` 次，它贡献

$$c_{\mathrm{left}}c_{\mathrm{right}}$$

个跨越区间。

所以递推式为

$$F(m)=F(a)+F(b)+\sum_x C_a(x)D_b(x),$$

其中 `C_a(x)`、`D_b(x)` 分别是两类误差的出现次数。边界为

$$F(1)=1.$$

当查询区间恰好覆盖整个节点时，`Query` 会直接返回建树值；但该值本来就是两个子节点值的平均，因此上述公式对整个区间也成立。

**在线性时间内构造前后缀查询数组**

已知左右子树的数据后，可以直接构造当前节点的所有前后缀查询结果。

对于前缀：

$$P_m(i)=
\begin{cases}
P_a(i),&i\le a,\\
\dfrac{V_a+a+P_b(i-a)}2,&i>a.
\end{cases}$$

对于后缀：

$$S_m(i)=
\begin{cases}
\dfrac{S_a(i)+a+V_b}2,&i\le a,\\
a+S_b(i-a),&i>a.
\end{cases}$$

初始状态是

$$P_1(1)=S_1(1)=V_1=1.$$

因此，一个长度为 `m` 的状态只需要线性扫描，就能从子状态生成两个数组。

**为什么按长度记忆化后，总数组长度只有 O(n)**

不能为原线段树的每个节点都独立保存这些数组，否则会出现重复工作。

在深度为 `d` 的一层，节点长度至多只有两种：

$$\left\lfloor\frac n{2^d}\right\rfloor,
\qquad
\left\lceil\frac n{2^d}\right\rceil.$$

因此，不同长度的数量只有 `O(log n)`，而所有不同长度之和满足

$$\sum_{m\text{ 为不同状态}}m
\le \sum_{d=0}^{\lceil\log_2 n\rceil}
2\left\lceil\frac n{2^d}\right\rceil
=O(n).$$

对每种长度只计算一次，即可将所有数组的总长度压到 `O(n)`。

注意：左右子树长度相同时，可以共享同一份状态，但答案中仍然要加两次 `F(a)`，因为它们对应两个不同的位置范围。

**用整数精确表示所有查询结果**

由于 `n≤10^6<2^20`，线段树高度最多为 `20`。

每次运算只是除以 `2`，任意建树值和查询结果的分母都整除 `2^20`。取

$$K=2^{20},$$

把所有查询结果乘以 `K` 存储，就能完全使用整数计算。

例如，左侧误差的整数形式为

$$E_{\mathrm{left}}=K S_a(L)-KL,$$

右侧误差为

$$E_{\mathrm{right}}=Kt-KP_b(t).$$

数组递推中的常数 `a` 也应替换成 `aK`。所有除以 `2` 的操作都能整除，不存在截断误差。

查询值是查询区间内元素的凸组合，所以这两类误差均非负。数值、中间加法以及答案都能放入 64 位整数。

**排序统计配对，使用三趟基数排序加速**

将两类误差放进同一个数组，并用最低位记录来源：

- 左侧误差 `E` 编码为 `2E`；
- 右侧误差 `E` 编码为 `2E+1`。

排序后，所有具有相同 `编码值 >> 1` 的元素连续出现。统计其中最低位为 `0`、`1` 的数量，相乘加入答案即可。

编码值小于 `2^41`。实现使用每趟 `14` 位的稳定计数排序，进行三趟，覆盖全部 `42` 位。

对于长度不超过 `2048` 的小数组，直接调用 `std::sort`，避免初始化桶数组的额外开销。

例如 `n=5` 时，根的左右长度为 `3`、`2`：

- 左侧后缀误差为 `5/4, 1/2, 0`；
- 右侧前缀误差为 `0, 1/2`。

共有两个匹配，分别对应 `[3,4]`、`[2,5]`。因此

$$F(5)=F(3)+F(2)+2=5+3+2=10.$$

**正确性证明**

**引理一：同长度节点的答案及查询数据仅相差整体平移**

将所有叶子值加上常数 `c` 后，两个子结果的平均也增加 `c`。由递归归纳，所有建树值与查询结果均增加 `c`。

区间真实平均值同样增加 `c`，故正确性不变。中点划分产生的左右长度也只与节点长度有关，所以可以按长度共享状态。

**引理二：前后缀数组递推正确**

若前缀终点位于左子树，查询直接进入左子树，结果为 `P_a(i)`；否则查询由整个左子树与右子树的一个前缀合并，右侧结果需要加上平移量 `a`，故得到前缀递推式。

后缀同理：起点在右子树时直接查询右侧并加上 `a`；否则合并左侧后缀与整个右子树，得到后缀递推式。

若覆盖整个节点，建树值采用的也是同一平均公式。因此所有边界均包含在递推中。

**引理三：误差配对恰好统计全部正确跨越区间**

任意跨越区间唯一对应一对 `(L,t)`。它正确当且仅当

$$\frac{S_a(L)+a+P_b(t)}2=\frac{L+a+t}2,$$

等价于

$$S_a(L)-L=t-P_b(t).$$

因此，相等误差之间的每个配对都对应一个正确区间，反之亦然。按出现次数相乘不会遗漏或重复。

**定理：算法输出所有正确区间的数量**

对长度 `m` 归纳。

`m=1` 时只有一个区间，算法返回 `1`，正确。

当 `m>1` 时，全部区间恰好分为完全位于左子树、完全位于右子树、跨越左右子树三类。前两类由归纳假设分别正确统计为 `F(a)`、`F(b)`，第三类由引理三正确统计。

三类互不相交且覆盖全部区间，故递推得到的 `F(m)` 正确。

整数缩放是精确的，基数排序完整排序了所有编码位，因此实现中的相等判断和频次统计与上述有理数推导一致。

**复杂度**

设某组输入为 `n`。

- 不同长度状态的数组总长度为 `O(n)`。
- 对长度 `m>2048` 的排序，桶数为 `2^14≤8m`，三趟基数排序耗时 `O(m)`。
- 对小数组，比较排序至多带来固定的 `log 2048` 因子。
- 每个状态构造前后缀数组、生成误差和分组计数也都是线性的。

因此，在本题的定长整数范围内：

- **时间复杂度：每组 O(n)，全部测试 O(Σn)。**
- **空间复杂度：O(n)。**

若将实现中的基数排序统一替换成比较排序，则时间复杂度为 `O(n log n)`。

实现只为根的子状态建立数组，根节点自身仅计算答案，省去了不再使用的两份根数组。

**边界与易错点**

1. `n=1` 时直接输出 `1`。
2. 奇数长度的左子树比右子树长一，不能把两边简单视为镜像。
3. 右子树局部查询结果必须加上左子树长度；缩放后应加 `aK`。
4. 相同误差可能重复出现，必须计算两侧频次的乘积，不能只统计不同误差个数。
5. 左右长度相同时，状态可以复用，但两边的区间贡献仍要分别计入。
6. 整个节点对应的区间也属于跨越区间；建树值保证跨越公式仍然成立。
7. 不要使用浮点数判断相等，也不要使用 32 位整数保存缩放值或答案。答案最大不超过 `n(n+1)/2`。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

class Solver {
    using U64=uint64_t;
    static constexpr U64 SCALE=1ULL<<20;

    struct Data {
        vector<U64>pre;
        vector<U64>suf;
        ll ways=0;
    };

    map<int,Data>memo;

    static void rs(vector<U64>&values) {
        if(values.size()<=2048) {
            sort(values.begin(),values.end());
            return;
        }

        constexpr int BITS=14;
        constexpr int BUCKETS=1<<BITS;
        constexpr U64 MASK=BUCKETS-1;
        array<int,BUCKETS>count;
        vector<U64>buffer(values.size());

        for(int shift=0;shift<42;shift+=BITS) {
            count.fill(0);
            for(U64 val:values) {
                ++count[(val>>shift)&MASK];
            }

            int sum=0;
            for(int&c:count) {
                int frequency=c;
                c=sum;
                sum+=frequency;
            }

            for(U64 val:values) {
                buffer[count[(val>>shift)&MASK]++]=val;
            }
            values.swap(buffer);
        }
    }

    static ll cc(const Data&l,const Data&r) {
        int a=static_cast<int>(l.pre.size());
        int b=static_cast<int>(r.pre.size());
        vector<U64>keys(a+b);

        for(int i=0;i<a;++i) {
            U64 error=l.suf[i]-U64(i+1)*SCALE;
            keys[i]=error<<1;
        }
        for(int i=0;i<b;++i) {
            U64 error=U64(i+1)*SCALE-r.pre[i];
            keys[a+i]=(error<<1)|1ULL;
        }

        rs(keys);

        ll res=0;
        size_t i=0;
        while(i<keys.size()) {
            U64 error=keys[i]>>1;
            ll cl=0;
            ll cr=0;
            do {
                if(keys[i]&1ULL) {
                    ++cr;
                }
                else {
                    ++cl;
                }
                ++i;
            } while(i<keys.size() && (keys[i]>>1)==error);
            res+=cl*cr;
        }
        return res;
    }

    Data&build(int n) {
        auto found=memo.find(n);
        if(found!=memo.end()) {
            return found->second;
        }

        Data now;
        if(n==1) {
            now.pre={SCALE};
            now.suf={SCALE};
            now.ways=1;
        }
        else {
            int a=(n+1)/2;
            int b=n/2;
            const Data&l=build(a);
            const Data&r=build(b);

            // Temporary sorting buffers are released before allocating arrays.
            now.ways=l.ways+r.ways+cc(l,r);
            now.pre.resize(n);
            now.suf.resize(n);

            U64 offset=U64(a)*SCALE;
            U64 lv=l.pre.back();
            U64 rv=r.pre.back();

            for(int i=0;i<a;++i) {
                now.pre[i]=l.pre[i];
                now.suf[i]=(l.suf[i]+offset+rv)/2;
            }
            for(int i=0;i<b;++i) {
                now.pre[a+i]=(lv+offset+r.pre[i])/2;
                now.suf[a+i]=offset+r.suf[i];
            }
        }

        return memo.emplace(n,move(now)).first->second;
    }

  public:
    ll solve(int n) {
        if(n==1) {
            return 1;
        }
        const Data&l=build((n+1)/2);
        const Data&r=build(n/2);
        return l.ways+r.ways+cc(l,r);
    }
};

int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        scanf("%d",&n);
        Solver solver;
        printf("%lld\n",solver.solve(n));
    }
    return 0;
}
```
