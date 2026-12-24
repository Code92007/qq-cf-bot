# M · 圆与多边形

本版 C++17 已编译通过，与原版核对了 1 组样例输出，通过 150 组样例或独立检查器校验。

## 题意

给定一个边界不经过原点的简单多边形。选择一个正半径，用原点作圆心画圆，最大化圆周与多边形边界的交点数。

有多组测试数据。第一行输入一个整数 $T$（$1 \le T \le 10^4$），表示测试数据组数。对于每组测试数据：

第一行输入一个整数 $n$（$3 \le n \le 2 \times 10^5$），表示多边形的顶点数。

对于接下来的 $n$ 行，第 $i$ 行输入两个整数 $x_i$ 和 $y_i$（$-10^6 \le x_i,y_i \le 10^6$），表示第 $i$ 个顶点的坐标。顶点按照沿多边形边界的顺时针或逆时针顺序给出。允许连续的顶点共线。原点可以在多边形内部或外部。

保证所有测试数据中 $n$ 的总和不超过 $2 \times 10^5$。

每组测试数据输出一行，包含一个整数，表示交点个数的最大值。

## 题解

**一条边产生哪些事件**

用平方半径 $t=r^2$ 扫描。对线段 $A\to B$，令 $D=B-A$，点的平方距离为

$$f(u)=|A+uD|^2,\qquad 0\le u\le1.$$

这是严格凸二次函数。若垂足参数 $u_0=-A\cdot D/|D|^2$ 严格位于 $(0,1)$，它把线段分成两条距离单调段。最小平方距离为

$$t_0=\frac{\operatorname{cross}(A,B)^2}{|B-A|^2}.$$

对不恰好等于事件值的 $t$，从小到大有：在 $t_0$ 交点数加二，在 $|A|^2$ 和 $|B|^2$ 各减一。

若垂足不在内部，整条边距离单调；在两个端点平方距离的较小值加一，较大值减一。垂足恰好在端点时也归入这种情况。

**为什么只看事件之间就够了**

一个非临界交点在半径稍小、稍大时各保留一个。内部切点在一侧贡献零个、另一侧贡献两个，而临界时贡献一个。对经过的多边形顶点，考察相邻两边：若它是距离局部极值，同样为零与二；若距离穿过这个顶点，则两侧各一个。即使连续顶点共线，分类仍成立。

因此临界半径处的不同交点数，等于左右两个邻近开区间交点数的平均值。它不会严格超过两侧最大值。原点不在边界上，最小距离严格为正；半径零不需要额外处理。

于是只需将所有同值事件合并，累计变化量，再更新答案。绝不能在同值事件逐个处理的中途更新，否则会制造不存在的半径状态。

**精确比较有理数**

整数端点事件存为分母一。垂足事件存分子 $\operatorname{cross}(A,B)^2$、分母 $|B-A|^2$；可约分但不是必需。比较 $a/b$ 与 $c/d$ 时比较 $ad$ 与 $cb$，排序和相等判断必须用同一规则。

在 $|x|,|y|\le10^6$ 下，叉积绝对值不超过 $2\times10^{12}$，平方不超过 $4\times10^{24}$，分母不超过 $8\times10^{12}$，交叉乘积不超过 $3.2\times10^{37}$，落在有符号 128 位范围内。C++ 必须在平方之前转成 `__int128`，不能先用 64 位相乘再转换。点积与长度平方可用 64 位。

每条边产生至多三个事件，时间 $O(n\log n)$、空间 $O(n)$。验证独立求解各边的二次方程，在所有临界平方半径及相邻事件中点数交点，并对公共顶点去重。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
using i128=__int128_t;
struct Point {
    ll x,y;
};
struct Event {
    i128 num;
    ll den;
    int delta;
};
bool lf(const Event&a,const Event&b) {
    return a.num*b.den<b.num*a.den;
}
int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        scanf("%d",&n);
        vector<Point>p(n);
        for(auto&v:p) {
            scanf("%lld%lld",&v.x,&v.y);
        }
        vector<Event>ev;
        ev.reserve(3*n);
        for(int i=0;i<n;++i) {
            auto a=p[i],b=p[(i+1)%n];
            ll dx=b.x-a.x,dy=b.y-a.y;
            ll den=dx*dx+dy*dy,proj=-(a.x*dx+a.y*dy),
               aa=a.x*a.x+a.y*a.y,bb=b.x*b.x+b.y*b.y;
            if(0<proj && proj<den) {
                i128 cross=i128(a.x)*b.y-i128(a.y)*b.x;
                ev.push_back({cross*cross,den,2});
                ev.push_back({aa,1,-1});
                ev.push_back({bb,1,-1});
            }
            else {
                ev.push_back({min(aa,bb),1,1});
                ev.push_back({max(aa,bb),1,-1});
            }
        }
        sort(ev.begin(),ev.end(),lf);
        int cur=0,ans=0;
        for(int i=0;i<(int)ev.size();) {
            int j=i;
            while(j<(int)ev.size() && !lf(ev[i],ev[j])) {
                cur+=ev[j++].delta;
            }
            ans=max(ans,cur);
            i=j;
        }
        printf("%d\n",ans);
    }
}
```
