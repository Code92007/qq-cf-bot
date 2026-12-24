# G · 图的重构：用行和锁定边数与度数

本版 C++17 已编译通过，与原版核对了 1 组样例输出。

## 题意

构造一张有 $n$ 个顶点的无向简单图。对于任意不同的 $i,j>1$，删除这两个顶点后，剩余边数必须等于 $a_{ij}$。

顶点 $1$ 不会被删除。输入保证至少存在一个解，输出任意合法邻接矩阵即可。

目标是做到 $O(n^2)$，与输入、输出矩阵的规模相同。

## 题解

**核心推导**

**将删点操作写成代数关系**

记：

- $m$：整张图的边数；
- $d_i$：顶点 $i$ 的度数；
- $s=d_1$；
- $b_i\in\{0,1\}$：边 $(1,i)$ 是否存在，其中 $i>1$；
- $x_{ij}\in\{0,1\}$：边 $(i,j)$ 是否存在，其中 $i,j>1$。

删除顶点 $i,j$ 时，先分别减去它们的度数。如果 $(i,j)$ 存在，这条边被减了两次，需要加回一次。因此

$$
a_{ij}=m-d_i-d_j+x_{ij}. \tag{1}
$$

只要知道 $m$ 和所有 $d_i$，内部边就被唯一确定：

$$
x_{ij}=a_{ij}-m+d_i+d_j. \tag{2}
$$

问题变成：如何只枚举常数种可能的边数与度数？

**对一行求和**

只考虑下标集合 $S=\{2,3,\ldots,n\}$，定义

$$
R_i=\sum_{\substack{j\in S\\j\ne i}}a_{ij}.
$$

由握手定理，

$$
\sum_{i\in S}d_i=2m-s.
$$

顶点 $i$ 在 $S$ 内部的度数为 $d_i-b_i$。对式 (1) 求和，得到

$$
R_i=(n-2)m-(n-2)d_i-\bigl((2m-s)-d_i\bigr)+(d_i-b_i).
$$

整理为

$$
\boxed{R_i=(n-4)(m-d_i)+s-b_i.} \tag{3}
$$

令 $c=n-4$，再定义所有有效行和之和

$$
W=\sum_{i\in S}R_i.
$$

因为 $\sum b_i=s$，所以

$$
W=c\bigl((n-1)m-(2m-s)\bigr)+(n-2)s
  =(n-3)(cm+2s).
$$

于是可以从输入直接算出

$$
\boxed{Q=\frac{W}{n-3}=cm+2s.} \tag{4}
$$

输入保证有解，因此这里一定可以整除。

**当 $n\ge 6$：至多枚举 6 个总边数**

此时 $c=n-4\ge 2$。由于 $0\le s\le n-1$，式 (4) 给出

$$
\left\lceil\frac{Q-2(n-1)}c\right\rceil
\le m\le
\left\lfloor\frac Qc\right\rfloor.
$$

还要与合法边数范围 $[0,\binom n2]$ 取交集。

这个区间中的整数个数至多为

$$
\left\lfloor\frac{2(n-1)}{n-4}\right\rfloor+1\le 6.
$$

因此可以逐个尝试这些 $m$。对于每个候选：

1. 由 $s=(Q-cm)/2$ 求出 $s$，要求它是 $[0,n-1]$ 内的整数。
2. 对每个 $i>1$，令
   $$q_i=cm+s-R_i.$$
   由式 (3)，有
   $$q_i=cd_i+b_i.$$
3. 因为 $c\ge 2$ 且 $b_i\in\{0,1\}$，所以
   $$d_i=\left\lfloor\frac{q_i}c\right\rfloor,\qquad b_i=q_i\bmod c.$$

如果出现 $q_i<0$、余数不为 $0/1$、度数不在 $[0,n-1]$，就丢弃该候选。此外还应检查 $\sum b_i=s$。

这样，每个候选 $m$ 都至多对应一组待验证的图。

**当 $n=5$：枚举与顶点 1 相连的边**

此时 $c=1$，等式 $q_i=d_i+b_i$ 无法通过商和余数区分 $d_i$ 与 $b_i$。

但是只有四个变量 $b_2,b_3,b_4,b_5$，可以枚举全部 $2^4=16$ 种取值。

对于每种取值，依次计算

$$
s=\sum_{i=2}^5b_i,
$$

$$
m=Q-2s,
$$

$$
d_i=m+s-R_i-b_i.
$$

至此，所有与构图有关的变量都已确定，进行统一验证即可。

**当 $n=4$：直接构造**

集合 $S$ 中只有三个顶点。删除其中两个顶点 $i,j$ 后，只剩顶点 $1$ 和另一个顶点 $k$。

因此

$$
b_k=a_{ij}.
$$

直接据此确定三条可能的边 $(1,k)$，并将 $S$ 内部的所有边设为不存在即可。因为输入保证可行，这些 $a_{ij}$ 一定都是 $0$ 或 $1$。

**统一构造并验证候选**

对于 $n\ge 5$，得到候选 $m,d_i,b_i$ 后：

1. 对角线全部设为 $0$。
2. 将边 $(1,i)$ 设为 $b_i$。
3. 用式 (2) 计算每条内部边 $x_{ij}$。只要某个值不是 $0$ 或 $1$，立即丢弃候选。
4. 在构造过程中统计实际边数和实际度数，要求它们分别等于候选 $m$ 和所有 $d_i$。

**不能只检查行和公式。** 行和只是必要信息，最终必须确保确实构造出了符合这些边数、度数的简单图。

一旦候选通过验证，就可以输出。输入保证有解，所以一定能找到。

**正确性证明**

**引理一：任意合法图都满足式 (1)、式 (3) 和式 (4)**

式 (1) 来自删除两顶点时的容斥计数。对式 (1) 按行求和，并使用 $\sum_{i>1}d_i=2m-s$ 及顶点 $i$ 在 $S$ 内的度数为 $d_i-b_i$，得到式 (3)。再对式 (3) 求和，使用 $\sum b_i=s$，得到式 (4)。因此这些等式对任意合法图都成立。

**引理二：当 $n\ge 5$ 时，算法不会遗漏所有合法解**

取任意一张满足输入的图。

- 若 $n\ge 6$，它的真实边数 $m$ 由式 (4) 和 $0\le s\le n-1$ 可知必在枚举区间内。枚举到这个 $m$ 时，计算出的 $s$ 就是真实值。此时 $q_i=cd_i+b_i$，而 $0\le b_i<c$，所以商和余数恰好恢复真实的 $d_i,b_i$。式 (2) 随后恢复真实的内部边，该候选必然通过验证。
- 若 $n=5$，算法一定会枚举到真实的四个 $b_i$。式 (4) 和式 (3) 随后分别恢复真实的 $m,d_i$，式 (2) 恢复真实的内部边，该候选同样通过验证。

因此，只要有解，算法就能找到一个通过验证的候选。

**引理三：当 $n\ge 5$ 时，通过验证的候选一定合法**

构造出的矩阵对称、对角线为 $0$，且所有元素都是 $0$ 或 $1$，所以它表示无向简单图。

验证保证该图的实际边数为 $m$，顶点 $i>1$ 的实际度数为 $d_i$。对于每个不同的 $i,j>1$，由构造方式，

$$
x_{ij}=a_{ij}-m+d_i+d_j.
$$

删除这两个顶点后的实际边数为

$$
m-d_i-d_j+x_{ij}=a_{ij}.
$$

所以所有要求均被满足。

**引理四：$n=4$ 时的直接构造合法**

删除任意两个 $S$ 中的顶点 $i,j$ 后，只剩顶点 $1,k$。算法令它们之间的边恰为 $a_{ij}$，因此剩余边数正确。所设置的其他内部边均已被删除，不会产生影响。

由以上引理，算法对所有合法输入都能输出满足要求的图。

**复杂度**

- $n\ge 6$ 时至多尝试 6 个候选，每次构造和验证为 $O(n^2)$。
- $n=5$ 时至多尝试 16 个候选，仍为常数次构造。
- $n=4$ 时直接构造。

因此每个测试用例的时间复杂度为 **$O(n^2)$**，空间复杂度为 **$O(n^2)$**。

所有测试用例的总时间复杂度为 $O(\sum n^2)$，符合题目的总规模限制。

**边界与易错点**

- $n=4$ 时 $c=0$，$n=5$ 时 $c=1$，都不能套用商余数恢复方法，必须分别处理。
- 第一行、第一列和对角线上的 $-1$ 不参与任何行和计算。
- $W$ 是大量矩阵元素的总和，可能超过 32 位整数范围。行和、总和和所有公式计算均使用 `long long`。
- 枚举 $m$ 时要同时限制 $0\le m\le\binom n2$，并检查 $Q-cm$ 的奇偶性。
- 恢复出的内部边必须严格为 $0$ 或 $1$，不能对非法值取整或截断。
- 输入保证存在解，因此有效部分必然对称。每条无向边只构造一次，再同时写入两个对称位置。
- 最后检查实际边数和实际度数，可直接保证用于式 (1) 的变量确实属于所构造的图。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

using int64=ll;

bool bc(int n,const vector<int>&a,int64 m,const vector<int>&d,
        const vector<int>&b,vector<unsigned char>&ans) {
    if(m<0 || m>1LL*n*(n-1)/2) {
        return false;
    }
    for(int i=1;i<n;++i) {
        if(d[i]<0 || d[i]>=n) {
            return false;
        }
        if(b[i]<0 || b[i]>1) {
            return false;
        }
    }

    ans.assign(n*n,0);
    vector<int>ad(n,0);
    int64 ae=0;

    for(int i=1;i<n;++i) {
        ans[i]=ans[i*n]=static_cast<unsigned char>(b[i]);
        ad[0]+=b[i];
        ad[i]+=b[i];
        ae+=b[i];
    }

    for(int i=1;i<n;++i) {
        for(int j=i+1;j<n;++j) {
            int64 x=static_cast<int64>(a[i*n+j])-m+d[i]+d[j];
            if(x<0 || x>1) {
                return false;
            }
            ans[i*n+j]=ans[j*n+i]=static_cast<unsigned char>(x);
            ad[i]+=static_cast<int>(x);
            ad[j]+=static_cast<int>(x);
            ae+=x;
        }
    }

    if(ae!=m) {
        return false;
    }
    for(int i=1;i<n;++i) {
        if(ad[i]!=d[i]) {
            return false;
        }
    }
    return true;
}

vector<unsigned char>rec(int n,const vector<int>&a) {
    vector<unsigned char>ans;

    // Code uses vertices 0..n-1; vertex 0 is the special vertex.
    if(n==4) {
        ans.assign(n*n,0);
        for(int v=1;v<n;++v) {
            int p=-1,q=-1;
            for(int u=1;u<n;++u) {
                if(u==v) {
                    continue;
                }
                if(p==-1) {
                    p=u;
                }
                else {
                    q=u;
                }
            }
            ans[v]=ans[v*n]=static_cast<unsigned char>(a[p*n+q]);
        }
        return ans;
    }

    vector<int64>rs(n,0);
    int64 sum=0;
    for(int i=1;i<n;++i) {
        for(int j=1;j<n;++j) {
            if(i!=j) {
                rs[i]+=a[i*n+j];
            }
        }
        sum+=rs[i];
    }

    const int c=n-4;
    const int64 Q=sum/(n-3);
    const int64 me=1LL*n*(n-1)/2;
    vector<int>d(n,0),b(n,0);

    if(n==5) {
        for(int S=0;S<(1<<(n-1));++S) {
            int s=0;
            for(int i=1;i<n;++i) {
                b[i]=(S>>(i-1))&1;
                s+=b[i];
            }

            int64 m=Q-2LL*s;
            if(m<0 || m>me) {
                continue;
            }

            bool ok=true;
            for(int i=1;i<n;++i) {
                int64 deg=m+s-rs[i]-b[i];
                if(deg<0 || deg>=n) {
                    ok=false;
                    break;
                }
                d[i]=static_cast<int>(deg);
            }
            if(ok && bc(n,a,m,d,b,ans)) {
                return ans;
            }
        }
    }
    else {
        int64 lo=0;
        int64 numerator=Q-2LL*(n-1);
        if(numerator>0) {
            lo=(numerator+c-1)/c;
        }
        int64 hi=min(Q/c,me);

        for(int64 m=lo;m<=hi;++m) {
            int64 ts=Q-c*m;
            if(ts<0 || ts%2!=0) {
                continue;
            }
            int64 s=ts/2;
            if(s<0 || s>n-1) {
                continue;
            }

            bool ok=true;
            int sb=0;
            for(int i=1;i<n;++i) {
                int64 val=c*m+s-rs[i];
                if(val<0) {
                    ok=false;
                    break;
                }
                int64 deg=val/c;
                int64 rem=val%c;
                if(deg>=n || rem>1) {
                    ok=false;
                    break;
                }
                d[i]=static_cast<int>(deg);
                b[i]=static_cast<int>(rem);
                sb+=b[i];
            }
            if(!ok || sb!=s) {
                continue;
            }
            if(bc(n,a,m,d,b,ans)) {
                return ans;
            }
        }
    }

    // The statement guarantees that a solution exists.
    assert(false && "No valid candidate found");
    return {};
}

int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        scanf("%d",&n);
        vector<int>a(n*n);
        for(int&x:a) {
            scanf("%d",&x);
        }

        vector<unsigned char>ans=rec(n,a);
        string output;
        output.reserve(static_cast<size_t>(2)*n*n);
        for(int i=0;i<n;++i) {
            for(int j=0;j<n;++j) {
                output.push_back(static_cast<char>('0'+ans[i*n+j]));
                output.push_back(j+1==n?'\n':' ');
            }
        }
        printf("%s",(output).c_str());
    }
    return 0;
}
```
