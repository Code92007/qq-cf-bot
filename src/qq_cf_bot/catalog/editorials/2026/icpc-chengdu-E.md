# E · 围住这个点（Enclose the Point）

本版 C++17 已编译通过，与原版核对了 1 组样例输出。

## 题意

给定平面点集和多个待查询点。每次从点集中选点构成严格包含查询点的简单多边形，求使用顶点最少的一组构造。不存在时输出 $-1$。

第一行包含一个整数 $T$（$1\le T\le 2\cdot 10^4$），表示测试用例的数量。接下来是各组测试用例的描述。

每组测试用例的第一行包含两个正整数 $n$ 和 $q$（$3\le n\le 10^5$，$1\le q\le 10^5$），分别表示给定点的数量和询问的数量。

接下来的 $n$ 行中，第 $i$ 行包含两个整数 $x_i$ 和 $y_i$（$-10^9\le x_i,y_i\le 10^9$），表示点 $P_i$ 的坐标。保证这 $n$ 个点两两不同。

接下来的 $q$ 行中，每行包含两个整数 $x$ 和 $y$（$-10^9\le x,y\le 10^9$），表示询问点的坐标。

保证所有测试用例的 $n$ 之和不超过 $10^5$。

保证所有测试用例的 $q$ 之和不超过 $10^5$。

对于每次询问，如果不存在满足要求的多边形，输出一行，包含一个整数 $-1$。

否则，输出一个顶点数最少的多边形。第一行输出一个整数 $m$，表示顶点数。

第二行输出 $m$ 个整数 $a_1,a_2,\ldots,a_m$（$1\le a_i\le n$），依次表示多边形各顶点的编号。该多边形为 $P_{a_1}P_{a_2}\cdots P_{a_m}$。你可以按顺时针或逆时针顺序输出顶点。

这些编号必须两两不同，且输出的多边形必须是简单多边形，并将询问点严格包含在内部。如果有多个解，输出任意一个即可。

## 题解

**先缩小到三角形或四边形**

询问点不在原点集凸包的严格内部时无解；否则最多用四个顶点就够。对去掉边上共线中间点的严格凸包，从 $h_0$ 作扇形三角剖分。用二分找到询问点所在的扇形。若它在扇形三角形严格内部，直接输出这个三角形，顶点数 3 已最优。

剩下的情形是询问点在内部对角线 $h_0h_i$ 上，取四边形 $h_0,h_{i-1},h_i,h_{i+1}$，它严格包含询问点。枚举其四个三角形。除两条对角线的交点外，四边形内每个点都在某个这样的三角形严格内部。所以枚举成功就输出 3，否则询问点恰好是这两条对角线的交点。

**不能只看凸包上的四个点**

在交点退化情形，如果还有一个原点不在这两条对角线所在的直线上，那么加入它后，五个候选点中必有三个能严格包住询问点。证明可平移询问点到原点：四个角点分别在两条直线的正负四条射线上；第五点不在这两条线上，它的反方向严格落入某两个相邻射线的夹角，因此这两个角点和第五点组成严格包含原点的三角形。

若凸包至少有五个顶点，任选另一个凸包顶点即可。严格凸包中一条直线最多包含两个顶点，因此它不可能落在上述两条对角线上。若凸包恰有四个顶点，就必须检查内部的原输入点，不能直接输出 4。这个四边形以及两条对角线对所有询问固定，所以预处理时线性扫描全部原点，找到任意一个不在两条对角线上的见证点即可。若不存在，所有原点都在两条交叉直线上，没有三点能严格包住交点，此时四边形就是最优答案。

**实现与复杂度**

候选点最多五个，枚举至多十个三角形，用三个叉积同号且均不为零判断严格内点。凸包边界上的询问必须输出 -1；扇形内部对角线上的点则不能误判为凸包边界。所有叉积用 `__int128`，全程不需要浮点数。凸包预处理 $O(n\log n)$，每个询问 $O(\log n)$，空间 $O(n)$。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
using i128=__int128_t;
struct P {
    ll x,y;
    int id;
};
i128 cross(P a,P b,P c) {
    return (i128)(b.x-a.x)*(c.y-a.y)-(i128)(b.y-a.y)*(c.x-a.x);
}
bool triangle(P a,P b,P c,P q) {
    i128 x=cross(a,b,q),y=cross(b,c,q),z=cross(c,a,q);
    return (x>0 && y>0 && z>0) || (x<0 && y<0 && z<0);
}
int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        int n,q;
        scanf("%d%d",&n,&q);
        vector<P>p(n);
        for(int i=0;i<n;++i) {
            scanf("%lld%lld",&p[i].x,&p[i].y);
            p[i].id=i+1;
        }
        vector<P>sorted=p;
        sort(sorted.begin(),sorted.end(),
             [](P a,P b) { return a.x!=b.x?a.x<b.x:a.y<b.y;});
        vector<P>h;
        for(P a:sorted) {
            while(h.size()>=2 && cross(h[h.size()-2],h.back(),a)<=0) {
                h.pop_back();
            }
            h.push_back(a);
        }
        int lower=h.size();
        for(int i=n-2;i>=0;--i) {
            P a=sorted[i];
            while((int)h.size()>lower &&
                  cross(h[h.size()-2],h.back(),a)<=0) {
                h.pop_back();
            }
            h.push_back(a);
        }
        h.pop_back();
        int H=h.size(),witness=-1;
        if(H==4) {
            for(int i=0;i<n;++i) {
                if(cross(h[0],h[2],p[i])!=0 &&
                   cross(h[1],h[3],p[i])!=0) {
                    witness=i;
                    break;
                }
            }
        }
        while(q--) {
            P a;
            scanf("%lld%lld",&a.x,&a.y);
            if(H<3 || cross(h[0],h[1],a)<=0 ||
               cross(h[0],h[H-1],a)>=0) {
                printf("%d\n",-1);
                continue;
            }
            int lo=1,hi=H-1;
            while(hi-lo>1) {
                int mid=(lo+hi)/2;
                if(cross(h[0],h[mid],a)>=0) {
                    lo=mid;
                }
                else {
                    hi=mid;
                }
            }
            if(cross(h[lo],h[lo+1],a)<=0) {
                printf("%d\n",-1);
                continue;
            }
            if(cross(h[0],h[lo],a)>0) {
                printf("%d\n%d %d %d\n",3,h[0].id,h[lo].id,h[lo+1].id);
                continue;
            }
            vector<P>v{h[0],h[lo-1],h[lo],h[lo+1]};
            if(H==4) {
                if(witness>=0) {
                    v.push_back(p[witness]);
                }
            }
            else {
                for(P b:h) {
                    bool used=false;
                    for(P c:v) {
                        if(b.id==c.id) {
                            used=true;
                        }
                    }
                    if(!used) {
                        v.push_back(b);
                        break;
                    }
                }
            }
            bool found=false;
            for(int i=0;i<(int)v.size() && !found;++i) {
                for(int j=i+1;j<(int)v.size() && !found;++j) {
                    for(int k=j+1;k<(int)v.size();++k) {
                        if(triangle(v[i],v[j],v[k],a)) {
                            printf("%d\n%d %d %d\n",3,v[i].id,v[j].id,
                                   v[k].id);
                            found=true;
                            break;
                        }
                    }
                }
            }
            if(!found) {
                printf("%d\n%d %d %d %d\n",4,v[0].id,v[1].id,v[2].id,
                       v[3].id);
            }
        }
    }
}
```
