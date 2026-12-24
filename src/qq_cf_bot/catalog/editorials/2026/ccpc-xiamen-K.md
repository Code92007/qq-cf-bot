# K · 藏宝图

本版 C++17 已编译通过，与原版核对了 1 组样例输出，通过 1 组样例或独立检查器校验。

## 题意

海域中有若干简单多边形，每张藏宝图也给出一个简单多边形。所有多边形均按逆时针顺序给出，任意三个循环连续顶点不共线。

一次匹配需要：

- 选择一座实际岛屿；
- 用可逆仿射变换，将藏宝图顶点一一映射到该岛屿的顶点；
- 顶点对应必须保持边界相邻关系，但允许正向或反向对应。

因此，两个有 $s$ 个顶点的多边形，最多有 $2s$ 种候选顶点对应：选择第一个顶点的像，再选择遍历方向。

不同岛屿即使坐标完全相同，也要分别计数。对于每张藏宝图，求合法对应的总数。

记一组数据中海域岛屿的顶点总数为 $S$，藏宝图的顶点总数为 $K$。全体测试数据分别满足 $S$、$K$ 的总和不超过 $3\times 10^5$，不能逐对比较多边形。

## 题解

**核心观察与推导**

**用边向量消去平移**

设一个多边形的顶点依次为

$$
P_0,P_1,\ldots,P_{s-1},
$$

下标均按模 $s$ 计算，定义边向量

$$
e_i=P_{i+1}-P_i.
$$

若仿射变换为 $F(P)=LP+t$，则

$$
F(P_{i+1})-F(P_i)=Le_i.
$$

所以平移部分自动消失，只需研究边向量之间的可逆线性变换。

题目保证三个连续顶点不共线，因此

$$
D_i=\det(e_i,e_{i+1})\ne 0.
$$

也就是说，任意两个连续边向量都能作为二维空间的一组基。

**相邻边之间的递推系数是仿射不变量**

既然 $e_i,e_{i+1}$ 线性无关，就存在唯一的 $\alpha_i,\beta_i$，使得

$$
e_{i+2}=\alpha_i e_i+\beta_i e_{i+1}.
$$

分别取叉积可得

$$
\alpha_i=-\frac{\det(e_{i+1},e_{i+2})}{D_i},
\qquad
\beta_i=\frac{\det(e_i,e_{i+2})}{D_i}.
$$

经过任意可逆线性变换 $L$ 后，所有叉积都乘上同一个非零数 $\det L$，所以这两个比值不变。

于是，将多边形编码为循环序列

$$
W_i=(\alpha_i,\beta_i).
$$

这里必须保存两个系数。只保存连续三点形成的有向面积之比，一般不足以恢复整个多边形。

**这个编码不仅必要，而且充分**

考虑两个已经确定起点和遍历方向的多边形，边向量分别为 $e_i$ 和 $f_i$。

假如它们的全部编码相同，那么存在唯一的可逆线性变换 $L$，满足

$$
Le_0=f_0,\qquad Le_1=f_1.
$$

由于两组边向量使用完全相同的递推系数，归纳可得

$$
Le_i=f_i\quad\text{对所有 }i\text{ 成立}.
$$

最后选择平移量，让第一个顶点对应，其他顶点就会依次对应。

因此：

> 对于确定的起点和方向，两个多边形仿射等价，当且仅当它们的编码序列逐项相同。

这就把几何问题完整转化成了循环序列匹配问题。

**用整数三元组精确保存编码**

不能用浮点数保存上述比值。

令

$$
A_i=-\det(e_{i+1},e_{i+2}),\qquad
B_i=\det(e_i,e_{i+2}),\qquad
C_i=\det(e_i,e_{i+1}).
$$

则 $W_i=(A_i/C_i,B_i/C_i)$。

把三元组 $(A_i,B_i,C_i)$ 规范化：

1. 如果 $C_i<0$，三个数同时取反，使分母为正。
2. 三个数同时除以 $\gcd(|A_i|,|B_i|,C_i)$。

规范化后的整数三元组，是这个有理数二元组的唯一表示。比较编码时，只需精确比较三个整数。

之后，可以任意规定三元组的全序。实现中按三个整数的字典序比较；这里不需要按有理数的实际大小排序。

**用最小表示统一循环起点**

原多边形更换起点，只会使编码循环移位。

对编码序列使用 Booth 最小表示法，取所有循环移位中字典序最小的一个，记作 $C(P)$。于是：

> 两个多边形存在正向的仿射顶点对应，当且仅当它们的标准形式 $C(P)$ 相同。

顶点数也必须相同。实现中，字典先比较序列长度，再比较内容。

但是，标准形式只告诉我们“是否存在对应”，还没有告诉我们“有多少种对应”。

**用最小循环节恢复匹配数量**

设长度为 $s$ 的编码序列的最小循环节长度为 $p$，即它由某个长度为 $p$ 的序列重复 $s/p$ 次组成。

那么恰好有

$$
r=\frac{s}{p}
$$

个循环移位保持编码不变。

如果另一个编码与它存在一个成功的循环对齐，那么所有成功对齐构成这些自旋转的一个平移，因此成功对齐的数量也恰好是 $r$。

用 KMP 前缀函数求最小循环节：令

$$
p_0=s-\pi_{s-1}.
$$

若 $s\bmod p_0=0$，则 $p=p_0$；否则 $p=s$。

注意，不能把一个标准形式只记成“出现了多少座岛”。同一座岛可能对一张藏宝图贡献多个不同起点的对应。

**建立海域岛屿字典**

对每座实际岛屿 $P$：

1. 按输入顺序计算编码。
2. 求其标准形式 $C(P)$。
3. 求保持编码不变的旋转数量 $r(P)$。
4. 在字典中执行

$$
\text{dict}[C(P)]\mathrel{+}=r(P).
$$

岛屿重复出现时，直接累加，正好符合题目的计数要求。

**反向匹配必须重新编码**

对于一张藏宝图 $Q$，分别计算：

- 原顶点顺序的标准形式 $C(Q)$；
- 将顶点顺序反转后，重新计算出的标准形式 $C(Q^{\mathrm{rev}})$。

答案为

$$
\boxed{\text{dict}[C(Q)]+\text{dict}[C(Q^{\mathrm{rev}})]}.
$$

不能直接将原编码数组倒序，因为反转顶点顺序会改变用于表示向量的局部基，必须重新计算编码。

即使两个标准形式相同，也要查询并相加两次：它们对应原藏宝图的两个不同遍历方向。由于顶点数至少为 $3$，正向和反向对应不可能是同一个顶点排列。

**样例与典型情况**

- 任意两个非退化三角形之间，所有 $3!=6$ 个顶点对应都能由唯一的可逆仿射变换实现。本算法中编码周期为 $1$，两个方向各贡献 $3$。
- 平行四边形的编码同样是常量序列，两个方向各有 $4$ 种对应，共 $8$ 种。
- 样例第一组的前两座岛都是平行四边形，所以第一张正方形藏宝图的答案为 $8+8=16$。
- 没有仿射对称性的多边形，匹配自身通常只有一个合法对应，而不是固定的 $2s$ 个。

**正确性证明**

**引理一：规范化编码在可逆仿射变换下不变**

仿射变换的平移部分不影响边向量；其可逆线性部分将任意叉积乘以相同的非零数。故 $\alpha_i$、$\beta_i$ 均保持不变。

规范化整数三元组是这两个有理数的唯一表示，因此编码也保持不变。引理成立。

**引理二：固定起点与方向后，编码相同等价于存在要求的仿射变换**

必要性由引理一直接得到。

对于充分性，设两个编码相同。由于各自前两条边线性无关，存在唯一的可逆线性变换，将第一组的前两条边映射到第二组的前两条边。

假设前两条待用边已经正确映射，由于下一条边在这两条边上的表示系数相同，下一条边也正确映射。归纳可知全部边均正确映射。再选择使起始顶点对应的平移量，全部顶点便依次对应。

故存在要求的可逆仿射变换。引理成立。

**引理三：标准形式相同，当且仅当存在正向匹配**

标准形式相同，当且仅当两个编码存在相同的循环移位，即存在一种起点选择，使二者编码逐项相同。

由引理二，这又等价于存在正向的仿射顶点对应。引理成立。

**引理四：若两个标准形式相同，则正向匹配数等于编码长度除以最小循环节长度**

设一种成功对齐的移位为 $t_0$。另一个移位 $t$ 也成功，当且仅当移位 $t-t_0$ 保持同一编码不变。

长度为 $s$、最小循环节为 $p$ 的循环序列，保持不变的移位恰为

$$
0,p,2p,\ldots,s-p,
$$

共 $s/p$ 个。由引理二，每个成功对齐都对应一个合法的顶点对应，且不同移位对应不同的顶点排列。引理成立。

**定理：算法输出每张藏宝图的不同匹配总数**

对于每座实际岛屿，字典按其标准形式累加引理四给出的正向匹配数。因此查询 $C(Q)$，恰好得到藏宝图的全部正向匹配数。

反转藏宝图的顶点顺序后，其正向匹配与原藏宝图的反向匹配一一对应，所以查询 $C(Q^{\mathrm{rev}})$，恰好得到原藏宝图的全部反向匹配数。

两类对应互不相交，且题目允许的对应必然属于其中一类。不同岛屿的贡献也分别累加。因此两次查询结果之和恰为所求答案。

**复杂度与实现细节**

设一组数据的海域顶点总数为 $S$，藏宝图顶点总数为 $K$，最大单个多边形长度为 $L$。

- 每座岛屿编码一次，每张藏宝图编码两次，总编码长度为 $S+2K$。
- Booth 最小表示法、KMP 前缀函数均为线性时间。
- `std::map` 每次操作进行 $O(\log(n+1))$ 次键比较，每次比较最多扫描当前多边形的全部编码，因此总字典开销为 $O((S+K)\log(n+1))$。
- 记叉积绝对值上界为 $U$，欧几里得算法总开销为 $O((S+K)\log U)$。

总时间复杂度为

$$
O\bigl((S+K)(\log(n+1)+\log U)\bigr),
$$

空间复杂度为 $O(S+L)$。这里所有计算均为确定性的整数运算，没有随机哈希碰撞或浮点误差。

实现时特别注意：

1. 坐标差的绝对值不超过 $2\times10^9$，叉积绝对值不超过 $8\times10^{18}$，可用有符号 `long long` 保存；乘法与减法仍统一用 `__int128` 中间计算，避免表达式类型或溢出错误。
2. 分母非零由连续三个顶点不共线保证；分子允许为零，也允许为负。
3. 求最大公约数前统一分母符号，不能用浮点约分。
4. 最小循环节必须检查是否整除序列长度。
5. 反向匹配应反转顶点后重新编码，不能直接倒序编码。
6. 两个方向的标准形式即使相同也不能去重。
7. 字典中的值要累加旋转数量，而非仅累加岛屿数量。
8. 每座可匹配岛屿至多贡献其顶点数的两倍，所以答案实际上不超过 $2S$；参考实现仍使用 `long long` 保存答案。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

using int64=ll;
using i128=__int128_t;

struct Point {
    int64 x,y;
};

static int64 cross(const Point&a,const Point&b) {
    return static_cast<int64>((i128)a.x*b.y-(i128)a.y*b.x);
}

struct Token {
    int64 a,b,c;

    bool operator==(const Token&other) const noexcept {
        return a==other.a && b==other.b && c==other.c;
    }

    bool operator<(const Token&other) const noexcept {
        if(a!=other.a) {
            return a<other.a;
        }
        if(b!=other.b) {
            return b<other.b;
        }
        return c<other.c;
    }
};

using Word=vector<Token>;

struct WordLess {
    bool operator()(const Word&a,const Word&b) const {
        if(a.size()!=b.size()) {
            return a.size()<b.size();
        }
        return lexicographical_compare(a.begin(),a.end(),b.begin(),b.end());
    }
};

static int64 abs64(int64 x) {
    return x<0?-x:x;
}

static vector<Point>rp() {
    int s;
    scanf("%d",&s);
    vector<Point>p(s);
    for(auto&pt:p) {
        scanf("%lld",&pt.x);
        scanf("%lld",&pt.y);
    }
    return p;
}

static Word encode(const vector<Point>&p) {
    int s=static_cast<int>(p.size());
    vector<Point>edge(s);
    for(int i=0;i<s;++i) {
        int j=(i+1==s?0:i+1);
        edge[i]={p[j].x-p[i].x,p[j].y-p[i].y};
    }

    Word w(s);
    for(int i=0;i<s;++i) {
        const Point&u=edge[i];
        const Point&v=edge[(i+1)%s];
        const Point&z=edge[(i+2)%s];
        int64 a=-cross(v,z);
        int64 b=cross(u,z);
        int64 c=cross(u,v);
        if(c<0) {
            a=-a;
            b=-b;
            c=-c;
        }
        int64 g=std::gcd(std::gcd(abs64(a),abs64(b)),c);
        w[i]={a/g,b/g,c/g};
    }
    return w;
}

static int mr(const Word&w) {
    int s=static_cast<int>(w.size());
    int i=0,j=1,k=0;
    while(i<s && j<s && k<s) {
        const Token&a=w[(i+k)%s];
        const Token&b=w[(j+k)%s];
        if(a==b) {
            ++k;
            continue;
        }
        if(b<a) {
            i+=k+1;
            if(i==j) {
                ++i;
            }
        }
        else {
            j+=k+1;
            if(i==j) {
                ++j;
            }
        }
        k=0;
    }
    return min(i,j);
}

static void can(Word&w) {
    int start=mr(w);
    rotate(w.begin(),w.begin()+start,w.end());
}

static int64 rc(const Word&w) {
    int s=static_cast<int>(w.size());
    vector<int>pi(s,0);
    for(int i=1;i<s;++i) {
        int j=pi[i-1];
        while(j>0 && !(w[i]==w[j])) {
            j=pi[j-1];
        }
        if(w[i]==w[j]) {
            ++j;
        }
        pi[i]=j;
    }
    int per=s-pi[s-1];
    if(s%per!=0) {
        per=s;
    }
    return s/per;
}

int main() {
        int T;
    if(!(scanf("%d",&T)==1)) {
        return 0;
    }
    string output;
    output.reserve(2000000);

    while(T--) {
        int n,m;
        scanf("%d",&n);
        scanf("%d",&m);
        map<Word,int64,WordLess>table;

        for(int i=0;i<n;++i) {
            vector<Point>p=rp();
            Word w=encode(p);
            can(w);
            int64 ways=rc(w);
            auto res=table.try_emplace(std::move(w),ways);
            if(!res.second) {
                res.first->second+=ways;
            }
        }

        for(int i=0;i<m;++i) {
            vector<Point>p=rp();
            Word w=encode(p);
            can(w);
            int64 ans=0;
            auto it=table.find(w);
            if(it!=table.end()) {
                ans+=it->second;
            }

            reverse(p.begin(),p.end());
            w=encode(p);
            can(w);
            it=table.find(w);
            if(it!=table.end()) {
                ans+=it->second;
            }

            output+=to_string(ans);
            output.push_back('\n');
        }
    }

    fwrite(output.data(),1,output.size(),stdout);
    return 0;
}
```
