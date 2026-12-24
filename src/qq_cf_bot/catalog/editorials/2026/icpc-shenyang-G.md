# G · G. 绕数：半平面深度与半平面交

本版 C++17 已编译通过，与原版核对了 1 组样例输出。

## 题意

给出平面上 n 个不同的点，任意三点不共线。

我们可以任意排列这些点，并按排列顺序连接成一条有向闭合折线，允许自交。对于不在折线上的观察点 Q，计算该折线绕 Q 的卷绕数。

求在所有排列、所有合法观察点中，卷绕数的最大值。

数据范围为 n≤2000，所有测试的 n 之和不超过 2000。

输入的第一行包含一个整数 $T$ ($1\le T\le 100$)，表示测试数据组数。对于每组数据：

第一行包含一个整数 $n$ ($3\le n\le 2\,000$)，表示点的个数。

接下来 $n$ 行，第 $i$ 行包含两个整数 $x_i$ 和 $y_i$ ($-10^4\le x_i,y_i\le 10^4$)，表示点 $P_i$ 的坐标。保证所有点互不相同，且任意三点不共线。

保证所有数据中 $n$ 的和不超过 $2\,000$。

对于每组数据，输出一行一个整数，表示所有排列 $p$ 的可爱度的最大值。

## 题解

**核心推导**

**可以只考虑一般位置的观察点**

称 Q 为一般位置的点，当且仅当它不在任何两个输入点确定的直线上。

对于某条闭合折线，只要 Q 不在折线上，就存在一个足够小的邻域，使卷绕数在这个邻域内保持不变。有限条直线不可能覆盖这个邻域，因此总能把 Q 稍微移动到一般位置，而不改变卷绕数。

所以，限制观察点处于一般位置不会改变答案。这样，绕 Q 的所有点方向互不相同，也不存在一对相反方向。

**定义半平面深度，并证明上界**

定义

\[
d(Q)=\min_H |H\cap\{P_1,\ldots,P_n\}|,
\]

其中 H 遍历所有边界经过 Q、且边界不经过输入点的开半平面。

这个数称为 Q 的半平面深度。

任取这样的半平面 H，把它的边界定向，使 H 位于左侧，并取从 Q 出发的正向射线。

用射线计数法计算卷绕数：

- 每次正向穿过射线，都是从直线右侧进入左侧；
- 这条有向边的终点必定位于 H；
- 每个输入点只作为一条边的终点，因此正向穿过次数至多为 H 内的点数；
- 反向穿过只会减小卷绕数。

于是，对任意排列 p，

\[
w_p(Q)\le |H\cap\{P_i\}|.
\]

对 H 取最小值得

\[
w_p(Q)\le d(Q).
\]

接下来证明这个上界一定能达到。

**固定 Q，深度 k 一定可以实现为卷绕数**

设 Q 处于一般位置，且 d(Q)=k≥1。

将所有点绕 Q 按逆时针极角排序，编号为 0,1,…,n−1。记其角度为 θ_i，并扩展为

\[
\theta_{i+n}=\theta_i+2\pi.
\]

定义 m_i 为从第 i 个方向开始，逆时针旋转不到 π 所经过的其他点数。

旋转一个开半平面时，点数减少的时刻对应其起始边界越过某个输入点。因此

\[
\min_i m_i=k.
\]

另一方面，每一对方向恰好有一个逆时针夹角小于 π，所以

\[
\sum_i m_i=\frac{n(n-1)}2.
\]

于是 k≤⌊(n−1)/2⌋，特别地 n>2k。

#### 3.1 先构造若干个环

让每个点 i 连向 i+k，编号模 n。

因为 m_i≥k，这些边对应的逆时针角度全部小于 π。所有边的角度之和为

\[
\sum_{i=0}^{n-1}(\theta_{i+k}-\theta_i)=2\pi k.
\]

这也可以理解为：相邻方向之间的每段角度，都被这些边覆盖了恰好 k 次。

设

\[
g=\gcd(n,k).
\]

当前的后继关系包含 g 个环，它们分别对应编号模 g 的各个剩余类。如果 g=1，已经得到所需排列。

#### 3.2 找到能够合并所有环的位置

选择一个满足 m_i=k 的编号 i，并令

\[
j=i+k+1.
\]

因为从 i 到 j 的逆时针角度大于 π，反过来从 j 到 i+n 的角度小于 π，所以

\[
m_j\ge n-k-1.
\]

又因为 g 同时整除 n 和 k，且 n−2k>0，故

\[
n-2k\ge g,
\]

从而

\[
m_j\ge k+g-1.
\]

也就是说，从 j 向后走最多 k+g−1 个编号，对应的角度仍然小于 π。

#### 3.3 依次交换后继

按 d=1,2,…,g−1 的顺序，交换点 j 与点 j+d 的后继。

第 d 次交换前，这两条边是

\[
j\to j+k+d-1,\qquad j+d\to j+k+d.
\]

交换后变成

\[
j\to j+k+d,\qquad j+d\to j+k+d-1.
\]

两条新边依然对应小于 π 的正向角度：

- 第一条边的步长不超过 k+g−1，由 m_j 的下界保证；
- 第二条边的步长为 k−1，由所有 m_i≥k 保证。

两条边的起点集合和终点集合没有改变，而且这里可以使用同一套展开角度计算，因此角度总和保持不变。

此外，点 j+d 所在的模 g 剩余类尚未合并。交换两个不同环上的后继，会将这两个环合并成一个环。

经过 g−1 次交换，所有点组成一个大环，总角度仍为 2πk，卷绕数就是 k。

结合上界，得到本题的关键结论：

\[
\boxed{\max_p w_p(Q)=d(Q)}
\]

因此，原题转化为：**求一般位置观察点的最大半平面深度。**

**用点对确定深度限制**

考虑有向直线 P_i→P_j，记其严格右侧的输入点数为 r_{ij}。

我们要判定是否存在深度至少为 k 的一般位置点。结论是：这样的点必须且只需满足

\[
\operatorname{cross}(P_j-P_i,Q-P_i)>0
\]

对所有 r_{ij}<k 的有向点对都成立。

也就是：Q 必须严格位于这些直线的左侧。

#### 为什么这些限制是充要的？

首先，深度至少为 k 等价于：

> Q 位于任意 n−k+1 个输入点的凸包内部。

证明如下：

- 若某个过 Q 的半平面内至多有 k−1 个点，那么另一侧至少有 n−k+1 个点，选择这些点中的 n−k+1 个，其凸包不包含 Q。
- 若 Q 不在某个大小为 n−k+1 的点集的凸包内，就能用过 Q 的直线把这个点集放在同一侧，另一侧至多有 k−1 个点。

由于 Q 处于一般位置，不会出现落在这些凸包边界上的情况。

再看这些凸包的边：

- 任意这样的凸包边 P_i→P_j，其右侧至多有 k−1 个输入点。
- 反过来，若 r_{ij}<k，则可以选择 P_i、P_j，以及左侧的 n−k−1 个点，使 P_iP_j 成为所选点集的一条凸包边。

因此，所有这些凸包的内部之交，恰好就是上述严格左半平面的交。

记这个开半平面交为 F_k，则

\[
\boxed{\text{答案至少为 }k\iff F_k\ne\varnothing.}
\]

注意：这里必须要求交集具有二维内部。只有一个点或一条线段是不够的。非空开集内一定能找到不在任何输入点对连线上的 Q。

**极角排序与双指针预处理 r**

枚举起点 P_i，将其他 n−1 个点相对 P_i 的向量按极角排序。

对于一个方向 v，用双指针找到逆时针夹角严格小于 π 的所有后续向量。它们对应直线左侧的点。

若左侧有 L 个点，则

\[
r=n-2-L.
\]

任意三点不共线，保证这里不会出现需要额外处理的共线方向。

每个起点的极角排序为 O(n log n)，双指针为 O(n)，总预处理时间为 O(n² log n)。

答案上界为

\[
U=\left\lfloor\frac{n-1}{2}\right\rfloor.
\]

因此，只保存 r<U 的直线即可，其他直线永远不会参与判定。

一条无向点对的两个方向，其右侧点数之和为 n−2，不可能同时小于 U。所以保存的直线最多为 n(n−1)/2 条。

**只排序一次，二分时线性半平面交**

把保存的所有直线按方向排序。对于同向平行的直线，把限制更强的排在前面。

判定 k 时：

1. 按已有顺序扫描，只保留 r<k 的直线；
2. 每个同向平行组只取第一条满足条件的直线；
3. 使用双端队列做严格半平面交；
4. 判断交集是否有二维内部。

过滤后的顺序仍然是方向序，因此每次判定不需要重新排序，耗时 O(n²)。

随着 k 增大，限制只会增加，故可二分答案。

深度至少为 1 的可行区域就是输入点凸包的内部，因此答案至少为 1。

**用整数精确完成半平面交**

不能随意用浮点误差判断交集面积是否为零：即使输入坐标是整数，直线交点之间也可能非常接近。

将一个左半平面写成

\[
d_x y-d_y x>c,
\]

其中 d=(d_x,d_y) 为方向向量，c=cross(d,P_i)。

设两条边界为 a、b，令

\[
D=a_xb_y-a_yb_x,
\]

\[
X=c_ab_x-a_xc_b,\qquad Y=c_ab_y-a_yc_b.
\]

当 D≠0 时，它们的交点为 (X/D,Y/D)。

判断该交点是否严格位于第三个半平面 h 内，只需判断

\[
\frac{h_xY-h_yX-c_hD}{D}>0.
\]

代码用 `__int128` 计算分子，完全不需要除法、浮点数或 EPS。

另外加入包含所有输入点的开包围盒 −10001<x,y<10001。对于 k≥1，原交集已经位于输入点凸包内部，所以包围盒不会改变结果；它使半平面交可以统一按有界情形处理。

队列维护时，如果一个相邻边界交点不严格满足新半平面，就弹出相应端点边界。最终不足三条有效边界，或无法形成有二维内部的有界多边形，就判定不可行。

**正确性证明**

**引理一：可以只考虑一般位置的观察点**

任意合法观察点附近存在不与折线相交的小邻域，卷绕数在其中不变。该邻域内存在不位于任何输入点对连线上的点，因此限制一般位置不改变最优值。

**引理二：固定一般位置点 Q，最大卷绕数等于 d(Q)**

射线计数说明，任意排列的卷绕数不超过任意过 Q 的开半平面内的点数，所以不超过 d(Q)。

令 k=d(Q)。按极角排序后，步长 k 的后继关系产生总角度为 2πk 的环覆盖。利用一个恰好包含 k 个后续方向的半圆，可以找到编号 j，使从 j 开始的前 k+g−1 个方向都在一个开半圆内，其中 g=gcd(n,k)。依次交换 j 与 j+1,…,j+g−1 的后继，所有边仍保持小于 π 的正向转角，角度总和不变，并将 g 个环合并成一个环。因此存在卷绕数为 k 的排列。

故最大卷绕数等于 d(Q)。

**引理三：F_k 非空，当且仅当存在一般位置点的深度至少为 k**

一般位置点的深度至少为 k，等价于它位于每个大小为 n−k+1 的点集的凸包内部。这些凸包边所对应的限制，恰好是所有右侧点数小于 k 的有向点对的严格左半平面。

因此，深度至少为 k 的一般位置点恰好是 F_k 中的一般位置点。F_k 是开集，若非空，就一定包含一般位置点。

**引理四：每次判定正确计算 F_k 是否非空**

预处理准确统计每条有向点对右侧的点数。判定时恰好选择 r<k 的约束，同向平行约束只保留最强者不会改变交集。

加入的包围盒不改变交集。排序后的严格半平面交维护有效边界，所有交点内外关系均通过整数式精确判断，因此能正确区分非空二维内部与空集、点、线段等不可行情形。

**定理**

由引理一、二，原题答案等于一般位置点的最大半平面深度；由引理三、四，判定函数正确判断答案是否至少为 k。该性质具有单调性，因此二分得到的最大可行 k 就是原题答案。

**复杂度**

设保存的直线数为 M，且 M=O(n²)。

- 每个输入点处极角排序并统计左右侧点数：O(n² log n)。
- 所有候选直线统一排序：O(M log M)=O(n² log n)。
- 每次半平面交判定：O(M)=O(n²)。
- 二分 O(log n) 次：O(n² log n)。

总时间复杂度为

\[
\boxed{O(n^2\log n)}.
\]

空间复杂度为

\[
\boxed{O(n^2)}.
\]

代码保存每条直线的四个整数，并用整数下标维护队列；n=2000 时，主要数组合计约 40 MB。

**边界与易错点**

1. **必须判定二维内部是否非空。** 深度区域若退化为单点或线段，不能直接算作可行。
2. **答案至多为 ⌊(n−1)/2⌋。** 尤其 n 为偶数时，不可能达到 n/2。
3. **点对的两个端点不计入左右侧点数。** 因此 r=n−2−L。
4. **严格左侧对应 r<k，而不是 r≤k。** 多一位或少一位都会改变深度含义。
5. **不同点对的直线仍可能平行。** 任意三点不共线并不排除平行线，必须合并同向约束并处理反向平行情况。
6. **不要在每次二分中重新排序全部直线。** 全局只排序一次，判定时过滤即可。
7. **不能依赖浮点 EPS 判断退化。** 本实现的半平面交使用整数与 `__int128` 精确判断。
8. **n=3 或 n=4 时答案恒为 1。** 代码可以直接返回。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;

using int64=long long;
using i128=__int128_t;

struct Point {
    int x,y;
};

struct Ray {
    int x,y;
};

// The open half-plane is dx * y - dy * x > c.
// cut is the number of input points strictly to the right.
struct Line {
    int dx,dy,c,cut;
};

static int half(int x,int y) {
    return (y>0 || (y==0 && x>0))?0:1;
}

static int64 cr1(const Ray&a,const Ray&b) {
    return 1LL*a.x*b.y-1LL*a.y*b.x;
}

static int64 cl(const Line&a,const Line&b) {
    return 1LL*a.dx*b.dy-1LL*a.dy*b.dx;
}

static bool sd(const Line&a,const Line&b) {
    return cl(a,b)==0 && 1LL*a.dx*b.dx+1LL*a.dy*b.dy>0;
}

static bool ll(const Line&a,const Line&b) {
    int ha=half(a.dx,a.dy);
    int hb=half(b.dx,b.dy);
    if(ha!=hb) {
        return ha<hb;
    }

    int64 cr=cl(a,b);
    if(cr!=0) {
        return cr>0;
    }

    // Same direction: put the stronger constraint first.
    int sa=a.dx!=0?abs(a.dx):abs(a.dy);
    int sb=b.dx!=0?abs(b.dx):abs(b.dy);
    int64 lhs=1LL*a.c*sb;
    int64 rhs=1LL*b.c*sa;
    if(lhs!=rhs) {
        return lhs>rhs;
    }
    return a.cut<b.cut;
}

// Whether the intersection of a and b is strictly inside h.
// The caller guarantees that a and b are not parallel.
static bool ii(const Line&h,const Line&a,const Line&b) {
    int64 D=cl(a,b);
    int64 X=1LL*a.c*b.dx-1LL*a.dx*b.c;
    int64 Y=1LL*a.c*b.dy-1LL*a.dy*b.c;
    i128 val=(i128)h.dx*Y-(i128)h.dy*X-(i128)h.c*D;
    return D>0?val>0:val<0;
}

static bool feasible(const vector<Line>&lines,int k,vector<int>&que) {
    int head=0,tail=0;
    int ld=-1;

    for(int id=0;id<(int)lines.size();++id) {
        const Line&cur=lines[id];
        if(cur.cut>=k) {
            continue;
        }

        // The first active line in a parallel group is the strongest.
        if(ld!=-1 && sd(lines[ld],cur)) {
            continue;
        }
        ld=id;

        while(tail-head>=2 &&
              !ii(cur,lines[que[tail-2]],lines[que[tail-1]])) {
            --tail;
        }
        while(tail-head>=2 &&
              !ii(cur,lines[que[head]],lines[que[head+1]])) {
            ++head;
        }

        // Same-direction lines have already been removed.
        // With the bounding box, adjacent opposite directions
        // cannot occur for a feasible bounded open intersection.
        if(tail>head && cl(lines[que[tail-1]],cur)==0) {
            return false;
        }
        que[tail++]=id;
    }

    while(tail-head>=3 &&
          !ii(lines[que[head]],lines[que[tail-2]],lines[que[tail-1]])) {
        --tail;
    }
    while(tail-head>=3 &&
          !ii(lines[que[tail-1]],lines[que[head]],lines[que[head+1]])) {
        ++head;
    }

    if(tail-head<3) {
        return false;
    }

    // A bounded polygon with nonempty interior has every
    // consecutive direction gap strictly between 0 and pi.
    for(int pos=head;pos<tail;++pos) {
        int nxt=(pos+1==tail?head:pos+1);
        if(cl(lines[que[pos]],lines[que[nxt]])<=0) {
            return false;
        }
    }
    return true;
}

int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        scanf("%d",&n);
        vector<Point>p(n);
        for(auto&pt:p) {
            scanf("%d%d",&pt.x,&pt.y);
        }

        int upper=(n-1)/2;
        if(upper==1) {
            printf("%d\n",1);
            continue;
        }

        vector<Line>lines;
        lines.reserve((size_t)n*(n-1)/2+4);
        vector<Ray>rays;
        rays.reserve(n-1);

        for(int i=0;i<n;++i) {
            rays.clear();
            for(int j=0;j<n;++j) {
                if(i==j) {
                    continue;
                }
                rays.push_back({p[j].x-p[i].x,p[j].y-p[i].y});
            }

            sort(rays.begin(),rays.end(),[](const Ray&a,const Ray&b) {
                int ha=half(a.x,a.y);
                int hb=half(b.x,b.y);
                if(ha!=hb) {
                    return ha<hb;
                }
                return cr1(a,b)>0;
            });

            int m=(int)rays.size();
            int re=1;
            for(int a=0;a<m;++a) {
                re=max(re,a+1);
                while(re<a+m && cr1(rays[a],rays[re%m])>0) {
                    ++re;
                }

                int lc=re-a-1;
                int rc=n-2-lc;
                if(rc<upper) {
                    int dx=rays[a].x;
                    int dy=rays[a].y;
                    int64 c=1LL*dx*p[i].y-1LL*dy*p[i].x;
                    lines.push_back({dx,dy,(int)c,rc});
                }
            }
        }

        constexpr int B=10001;
        lines.push_back({1,0,-B,0});
        lines.push_back({0,1,-B,0});
        lines.push_back({-1,0,-B,0});
        lines.push_back({0,-1,-B,0});

        sort(lines.begin(),lines.end(),ll);
        vector<int>que(lines.size());

        int lo=1,hi=upper;
        while(lo<hi) {
            int mid=(lo+hi+1)/2;
            if(feasible(lines,mid,que)) {
                lo=mid;
            }
            else {
                hi=mid-1;
            }
        }
        printf("%d\n",lo);
    }
    return 0;
}
```
