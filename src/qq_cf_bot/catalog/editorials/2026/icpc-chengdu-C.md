# C · 数组计数：按约束分段的压缩子集和 DP

本版 C++17 已编译通过，与原版核对了 1 组样例输出。

## 题意

统计长度为 $n$ 的整数数组，满足

$$a_1=0,\qquad a_{i+1}-a_i\in\{0,1\},$$

并且给定的若干个前缀和满足 $s_{p_j}=v_j$。答案对 $998244353$ 取模。

这里 $n\le 100$，但测试用例数可达 $10^4$，且没有总长度限制。因此，不能为每组数据都进行昂贵的“位置、末项、前缀和”三维 DP。

第一行包含一个整数 $T$（$1\le T\le 10^4$），表示测试用例的数量。接下来是各个测试用例的描述。

每个测试用例的格式如下：

第一行包含两个整数 $n$ 和 $m$（$1\le n\le 100$，$0\le m\le n$），分别表示数组的长度和前缀和约束的数量。

接下来 $m$ 行中的第 $j$ 行包含两个整数 $p_j$ 和 $v_j$（$1\le p_j\le n$，$0\le v_j\le 10^9$），表示一个约束：数组前 $p_j$ 个元素的和必须等于 $v_j$。

位置 $p_j$ 按严格递增的顺序给出。

对于每个测试用例，输出一个整数，表示合法数组的数量对 $998244353$ 取模的结果。

## 题解

**核心推导**

**两个约束之间的变化**

假设当前处理到位置 $p$，已知

$$s_p=V,\qquad a_p=x.$$

下一个约束是

$$s_{p+d}=W.$$

记这段中的差分为

$$b_r=a_{p+r}-a_{p+r-1}\in\{0,1\},\qquad 1\le r\le d.$$

新增的前缀和为

$$
\begin{aligned}
s_{p+d}-s_p
&=\sum_{r=1}^{d}a_{p+r}\\
&=dx+\sum_{r=1}^{d}(d-r+1)b_r.
\end{aligned}
$$

也就是说，除了固定贡献 $dx$，还要从权重 $1,2,\ldots,d$ 中选出一个子集，其元素和应为

$$R=W-V-dx.$$

如果选了 $k$ 个权重，就有 $k$ 个差分等于 $1$，因此段末的值为

$$a_{p+d}=x+k.$$

所以，我们需要预处理：从 $1,2,\ldots,d$ 中恰好选 $k$ 个数，且元素和指定时，有多少种选法。

**压缩子集和的范围**

恰好选 $k$ 个数时，最小元素和为

$$L_k=1+2+\cdots+k=\frac{k(k+1)}2,$$

最大元素和为

$$U_{d,k}=d+(d-1)+\cdots+(d-k+1)=\frac{k(2d-k+1)}2.$$

两者之差为

$$U_{d,k}-L_k=k(d-k).$$

定义

$$G[d][k][z]$$

表示从 $1,2,\ldots,d$ 中恰好选 $k$ 个数，元素和为

$$\frac{k(k+1)}2+z$$

的方案数。只需存储

$$0\le z\le k(d-k).$$

这样，每一对 $(d,k)$ 使用一个变长数组，避免存储大量不可能用到的和。

**预处理递推**

考虑是否选择权重 $d$。

- **不选 $d$**：贡献为 $G[d-1][k][z]$。
- **选择 $d$**：剩余部分选 $k-1$ 个数，其元素和为

$$\frac{k(k+1)}2+z-d.$$

减去选取 $k-1$ 个数时的最小和 $\frac{(k-1)k}{2}$，得到新的偏移量

$$z-(d-k).$$

因此

$$
G[d][k][z]
=G[d-1][k][z]+G[d-1][k-1][z-(d-k)].
$$

越界状态视为 $0$，初始状态为

$$G[0][0][0]=1.$$

这张表只与长度有关，所有测试用例共享一次预处理即可。

**在约束位置进行 DP**

加入一个隐含约束

$$s_1=0.$$

当前处理到位置 $p$，其前缀和固定为 $V$。定义

$$dp[x]$$

表示满足此前所有约束、且 $a_p=x$ 的数组前缀数量。

初始时 $p=1,V=0$，只有

$$dp[0]=1.$$

对于下一个约束 $s_{p+d}=W$，枚举当前末项 $x$ 和这段中增加的次数 $k$。所需偏移量为

$$z=W-V-dx-\frac{k(k+1)}2.$$

当

$$0\le z\le k(d-k)$$

时，执行

$$ndp[x+k]\mathrel{+}=dp[x]\cdot G[d][k][z].$$

所有运算均取模。

处理完这个约束后，用 $ndp$ 替换 $dp$，并更新当前位置与前缀和。

实现中还可以先检查

$$0\le W-V-dx\le\frac{d(d+1)}2,$$

不满足时，这个 $x$ 不可能转移。

**最后没有约束的部分**

设最后处理到的位置为 $P$。之后还有 $n-P$ 个差分，每个差分均可独立取 $0$ 或 $1$，并且没有新的前缀和约束。

所以最终答案为

$$\left(\sum_x dp[x]\right)2^{n-P}\pmod{998244353}.$$

若没有任何约束，当前状态始终停留在隐含约束 $s_1=0$，公式自然得到 $2^{n-1}$。

**正确性证明**

**引理一：预处理表的含义正确**

对于任意 $d,k,z$，按是否包含元素 $d$，所有满足条件的子集被划分为两个互不相交的集合。

不包含 $d$ 时，方案数为 $G[d-1][k][z]$；包含 $d$ 时，删去 $d$ 后，选取个数变为 $k-1$，偏移量变为 $z-(d-k)$。

因此预处理递推恰好统计所有合法子集，且没有重复。结合初始状态，可知表中所有计数均正确。

**引理二：一次分段转移恰好统计所有合法扩展**

固定当前末项 $x$。一段长度为 $d$ 的差分序列，与权重集合 $\{1,2,\ldots,d\}$ 的一个子集一一对应：某个差分为 $1$，就选择其在新增前缀和中对应的权重。

若选择了 $k$ 个权重，则段末值必为 $x+k$；新增前缀和满足目标约束，当且仅当所选权重之和为 $W-V-dx$。

由引理一，满足这一条件的扩展数正是

$$G\left[d\right]\left[k\right]\left[W-V-dx-\frac{k(k+1)}2\right].$$

所以转移没有遗漏，也没有重复。

**引理三：每次处理完约束后，DP 状态的含义成立**

初始时，唯一的长度为 $1$ 的数组是 $(0)$，因此初始状态正确。

假设处理某个约束后的状态正确。根据引理二，下一次转移枚举了所有且仅有满足新约束的扩展；此前的约束不会受到后续元素影响。因此新状态仍满足定义。

由归纳法，所有约束处理结束后，$dp[x]$ 正确统计了末项为 $x$ 的合法数组前缀数量。

**定理：算法输出正确答案**

根据引理三，最后一个约束之前的合法前缀均被正确计数。对每个前缀，剩余 $n-P$ 个差分可以独立选择，共有 $2^{n-P}$ 种扩展。

不同前缀或不同差分序列产生的完整数组互不相同，因此将前缀方案数求和后乘以该因子，恰好得到所有合法数组的数量。

**复杂度**

令全局最大长度为 $N=100$。

预处理存储的系数总数为

$$
S=\sum_{d=0}^{N}\sum_{k=0}^{d}\bigl(k(d-k)+1\bigr)=O(N^4).
$$

当 $N=100$ 时，恰好有 $4\,254\,726$ 个系数，整数数据约占 $17$ MB。每个系数的递推只涉及常数次操作，因此预处理时间和空间均为 $O(N^4)$，且只进行一次。

对于单组测试，考虑每个长度为 $d\ge 1$ 的约束间隔。当前位置为 $p$ 时，最多枚举 $p(d+1)$ 对 $(x,k)$。由于所有间隔长度之和不超过 $n-1$，且 $d+1\le 2d$，总转移次数为 $O(n^2)$。清空辅助数组等操作也不超过 $O(n^2)$。

因此：

- **单组时间复杂度**：$O(n^2)$。
- **单组额外空间复杂度**：$O(n)$。
- **全部测试的时间复杂度**：$O(N^4+\sum n^2)$。

即使没有总长度限制，$T\le 10^4,n\le100$ 也有 $\sum n^2\le10^8$；预处理又被全部测试共享，适合本题的数据范围。

**边界与易错点**

1. **位置 $1$ 的约束**：必须为 $s_1=0$，不能再进行一次长度为 $0$ 的普通转移。
2. **明显过大的前缀和**：由于 $a_i\le i-1$，必有 $s_p\le p(p-1)/2$，可以直接判为无解。
3. **前缀和不能下降**：所有 $a_i$ 非负，若后一个约束值小于前一个，也可直接判为无解。
4. **偏移量要减去最小和**：查询表时使用的是 $W-V-dx-k(k+1)/2$，不是直接使用新增前缀和。
5. **尾部自由选择的指数是 $n-P$**：当前位置已经包含在 DP 中，剩下的是 $n-P$ 个差分。
6. **无约束与 $n=1$**：初始状态和尾部公式会自动覆盖，分别得到 $2^{n-1}$ 和 $1$。
7. **乘法使用 64 位整数**：两个模数范围内的计数相乘可能超过 32 位整数范围。
8. **发现无解后仍需读完本组输入**：否则会破坏后续测试用例的读取。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;

static constexpr int mod=998244353;
static constexpr int mn=100;

static vector<int>ways[mn+1][mn+1];
static int power2[mn+1];

void pre() {
    ways[0][0]={1};

    for(int d=1;d<=mn;++d) {
        for(int k=0;k<=d;++k) {
            auto&cur=ways[d][k];
            cur.assign(k*(d-k)+1,0);

            // Do not choose weight d.
            if(k<d) {
                const auto&pre1=ways[d-1][k];
                copy(pre1.begin(),pre1.end(),cur.begin());
            }

            // Choose weight d: the offset increases by d-k.
            if(k>0) {
                const auto&pre1=ways[d-1][k-1];
                int shift=d-k;
                for(int z=0;z<static_cast<int>(pre1.size());++z) {
                    int val=cur[z+shift]+pre1[z];
                    if(val>=mod) {
                        val-=mod;
                    }
                    cur[z+shift]=val;
                }
            }
        }
    }

    power2[0]=1;
    for(int i=1;i<=mn;++i) {
        power2[i]=power2[i-1]*2%mod;
    }
}

int main() {
        int T;
    if(!(scanf("%d",&T)==1)) {
        return 0;
    }

    pre();

    string output;
    output.reserve(static_cast<size_t>(T)*12);

    while(T--) {
        int n,m;
        scanf("%d",&n);
        scanf("%d",&m);

        vector<int>dp(n,0),nd(n,0);
        dp[0]=1;

        int p1=1;
        int ps=0;
        bool valid=true;

        for(int j=0;j<m;++j) {
            int p,v;
            scanf("%d",&p);
            scanf("%d",&v);

            if(!valid) {
                continue;
            }

            if(v>p*(p-1)/2 || v<ps) {
                valid=false;
                continue;
            }

            // The only possible repeated position is the implicit p=1.
            if(p==p1) {
                if(v!=ps) {
                    valid=false;
                }
                continue;
            }

            int d=p-p1;
            int delta=v-ps;
            int mws=d*(d+1)/2;
            fill(nd.begin(),nd.end(),0);

            for(int x=0;x<p1;++x) {
                if(dp[x]==0) {
                    continue;
                }

                int required=delta-d*x;
                if(required<0 || required>mws) {
                    continue;
                }

                for(int k=0;k<=d;++k) {
                    int z=required-k*(k+1)/2;
                    if(z<0) {
                        break;
                    }
                    if(z>k*(d-k)) {
                        continue;
                    }

                    int count=ways[d][k][z];
                    if(count==0) {
                        continue;
                    }

                    int&tar=nd[x+k];
                    tar=static_cast<int>((tar+1LL*dp[x]*count)%mod);
                }
            }

            dp.swap(nd);
            p1=p;
            ps=v;
        }

        int ans=0;
        if(valid) {
            int sum=0;
            for(int x=0;x<p1;++x) {
                sum+=dp[x];
                if(sum>=mod) {
                    sum-=mod;
                }
            }
            ans=static_cast<int>(1LL*sum*power2[n-p1]%mod);
        }

        output+=to_string(ans);
        output.push_back('\n');
    }

    fwrite(output.data(),1,output.size(),stdout);
    return 0;
}
```
