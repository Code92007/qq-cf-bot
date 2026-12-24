# K · 凸包序列

本版 C++17 已编译通过，与原版核对了 1 组样例输出。

## 题意

给定平面上的点序列 $P_1,\ldots,P_n$，其中 $P_i=(x_i,y_i)$。所有点两两不同，且都不是原点 $(0,0)$。

一组不全共线的点的凸包，是包含这些点的最小凸多边形，点可以在内部或边界上。若所有点共线，凸包为连接两个最远端点的线段；只有一个点时，凸包就是该点。这两种退化凸包的面积均为 $0$。

若区间 $[l,r]$ 中各点的凸包**面积为正**，且**包含原点**（允许原点在边界上），则称该区间合法。

求最短合法区间的长度 $r-l+1$，不存在则输出 $-1$。

**时间限制：**1 秒。**空间限制：**1024 MB。

第一行包含整数 $T$（$1\le T\le10^4$）。

每个测试用例第一行包含 $n$（$3\le n\le10^5$）。接下来 $n$ 行，每行两个整数 $x_i,y_i$（$-10^9\le x_i,y_i\le10^9$），按序列顺序给出坐标。

同一测试用例中不存在重合点或原点，但所有点可能共线。保证所有测试用例的 $n$ 之和不超过 $10^5$。

每个测试用例输出一个整数，表示最短合法区间的长度；不存在则输出 $-1$。

## 题解

**将包含原点转成角度判据**

所有点都不是原点。它们的凸包不包含原点，当且仅当存在一条过原点的直线，使所有点严格位于同一侧；等价于所有方向都落在某个长度**严格小于** $\pi$ 的圆弧内。

将不同方向按极角循环排序，这又等价于存在相邻方向之间的逆时针空隙**严格大于** $\pi$。

所以原点属于凸包，当且仅当所有循环相邻极角空隙都不大于 $\pi$。恰好 $\pi$ 是允许的，它对应原点可能位于凸包边界。

还要检查正面积。当包含原点时，面积为零只能是所有点落在同一条过原点的直线上，也就是最多两个不同射线方向。因此完整判据为：

1. 至少有三个不同的射线方向；
2. 没有严格大于 $\pi$ 的循环角度空隙。

仅判断原点在凸包中而忽略第一个条件，会把一对反向共线点误判为合法。

**用整数维护极角集合**

把向量 $(x,y)$ 除以 $\gcd(|x|,|y|)$，同一射线得到同一个键，反方向仍保留为不同键。用频次表处理多个点落在同一射线的情况。

极角比较先比较所在半平面，再比较叉积符号，不要用浮点角度。对于循环相邻的两个**不同**方向 $u,v$，逆时针空隙大于 $\pi$ 当且仅当 $u\times v<0$；叉积为零且方向不同只能是反向，空隙为 $\pi$，合法。

维护有序集合和坏空隙数 $bad$。插入一个此前不存在的方向时，将“前驱到后继”这一个空隙替换成“前驱到新点”和“新点到后继”；删除时反过来。出现频次变化但射线仍存在时，不改空隙。

集合只有一个方向时，将它到自己的整周空隙视为坏空隙；集合为空时 $bad=0$。这样从一个方向变成两个方向及反向删除时，仍可以使用同一套局部增减规则。最后用“不同方向数至少三且 $bad=0$”判断即可。

**双指针**

区间一旦合法，添加更多点仍然合法：旧凸包包含于新凸包，包含原点和正面积都不会失去。因此右端点递增，每次插入新点后，只要窗口合法，就记录长度并删除左端点，直到不合法。

```text
left = 0
for right = 0..n-1:
    加入 P[right]
    while 当前窗口合法:
        ans = min(ans, right-left+1)
        删除 P[left]
        left++
```

每个点加入、删除各一次。由单调性，每个右端点对应的最短合法窗口都会被记录，所以得到全局最短长度。

**复杂度与数值**

时间 $O(n\log n)$，空间 $O(n)$。叉积中间运算建议使用 `__int128`。不要将一条射线上的多个不同坐标当成多个不同方向，也不要把反向向量归一化成同一个键。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
using Dir=pair<ll,ll>;
__int128 cross(Dir a,Dir b) {
    return (__int128)a.first*b.second-(__int128)a.second*b.first;
}
int half(Dir a) {
    return a.second>0 || (a.second==0 && a.first>0)?0:1;
}
struct AngleLess {
    bool operator()(Dir a,Dir b) const {
        if(half(a)!=half(b)) {
            return half(a)<half(b);
        }
        return cross(a,b)>0;
    }
};
struct Window {
    map<Dir,int,AngleLess>count;
    int bad=0;
    static int gap(Dir a,Dir b) {
        return a==b || cross(a,b)<0;
    }
    void add(Dir d) {
        auto it=count.find(d);
        if(it!=count.end()) {
            ++it->second;
            return;
        }
        if(count.empty()) {
            count[d]=1;
            bad=1;
            return;
        }
        auto r=count.lower_bound(d);
        if(r==count.end()) {
            r=count.begin();
        }
        auto l=r==count.begin()?prev(count.end()):prev(r);
        bad-=gap(l->first,r->first);
        bad+=gap(l->first,d)+gap(d,r->first);
        count[d]=1;
    }
    void remove(Dir d) {
        auto it=count.find(d);
        if(--it->second) {
            return;
        }
        if(count.size()==1) {
            count.clear();
            bad=0;
            return;
        }
        auto r=next(it);
        if(r==count.end()) {
            r=count.begin();
        }
        auto l=it==count.begin()?prev(count.end()):prev(it);
        bad-=gap(l->first,d)+gap(d,r->first);
        bad+=gap(l->first,r->first);
        count.erase(it);
    }
    bool valid() const {
        return count.size()>=3 && bad==0;
    }
};
int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        scanf("%d",&n);
        vector<Dir>a(n);
        for(auto&[x,y]:a) {
            scanf("%lld%lld",&x,&y);
            ll g=gcd(llabs(x),llabs(y));
            x/=g;
            y/=g;
        }
        Window w;
        int l=0,ans=n+1;
        for(int r=0;r<n;++r) {
            w.add(a[r]);
            while(w.valid()) {
                ans=min(ans,r-l+1);
                w.remove(a[l++]);
            }
        }
        printf("%d\n",(ans==n+1?-1:ans));
    }
}
```
