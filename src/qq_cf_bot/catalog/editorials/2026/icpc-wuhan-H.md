# H · 星战

本版验证：C++17 编译通过，通过全部 4 组原题样例、1606 组独立多边形裁剪与竖直积分检查，以及十万基地的规模检查。测试覆盖空交、平行边界、近乎平行边界和圆边相切；这里只记录本地验证，尚无当前源码的在线 AC 记录。

## 题意

正方形 $[-10^4,10^4]^2$ 中有 $n$ 个圆形基地。基地外一点到某个文明的攻击时间，正比于该点向对应圆作切线得到的切线段长度。每一点归攻击时间最短的文明所有，但任何基地内部都不属于势力范围。

输入 $n$ 和各基地的圆心、半径；$2\le n\le10^5$，圆心互不相同，所有基地都完全位于正方形内，可以相交。坐标和半径最多有三位小数。

输出第一个文明势力范围的面积，允许绝对误差或相对误差不超过 $10^{-4}$。

## 题解

**比较切线长度，得到一次不等式**

记第 $i$ 个圆的圆心为 $c_i$，半径为 $r_i$。对圆外一点 $P$，切线长的平方为

$$\operatorname{pow}_i(P)=|P-c_i|^2-r_i^2.$$

比较第一个文明和第 $i$ 个文明的攻击时间，等价于比较这两个平方。展开后，$P$ 的二次项抵消，条件只剩一个半平面。

将坐标原点平移到 $c_1$，令 $v_i=c_i-c_1$，则第一个文明不慢于第 $i$ 个文明的条件为

$$2v_i\cdot P\le |v_i|^2+r_1^2-r_i^2.$$

再加入战场正方形的四条边界。所有半平面的交是一个有界凸多边形 $K$，也可能为空或退化为线段、点。

**只需要扣掉第一个基地**

一个容易遗漏的条件是：处于其他基地内部的点也不能计算。这里不必单独求所有圆的并集。

对于 $P\in K$，有 $\operatorname{pow}_1(P)\le\operatorname{pow}_i(P)$。如果 $P$ 不在第一个基地内部，那么 $\operatorname{pow}_1(P)\ge0$，进而所有 $\operatorname{pow}_i(P)\ge0$，所以它也不在其他基地内部。

因此所求面积恰为

$$\operatorname{area}(K)-\operatorname{area}(K\cap C_1),$$

其中 $C_1$ 表示第一个基地的圆盘。边界是否计入不影响面积。

**半平面交保留整数系数**

将坐标和半径同时放大 $1000$ 倍，输入就全部变成整数。半平面写成

$$Ax+By\le C.$$

其边界沿方向 $(-B,A)$ 行进时，合法区域位于左侧。按方向极角排序，用双端队列维护半平面交；同向平行边界只保留更严格的一条。

方向排序和交点分母使用整数叉积，比较平行边界的严格程度时使用 `__int128`，避免中间乘法溢出。交点坐标与后面的面积计算使用 `long double`。正方形保证交集有界；少于三个有效顶点时，面积为零。

**将圆与多边形的交拆到每一条有向边**

设多边形顶点按逆时针排列。一条边的端点为 $a,b$，以圆心为原点，参数式为

$$P(t)=a+t(b-a),\qquad0\le t\le1.$$

先求该线段与圆的交点，用参数值将它切成若干段。每个小段的中点可以判断该段在圆内还是圆外：

- 在圆内，计入三角形的有向面积 $\operatorname{cross}(u,v)/2$。
- 在圆外，计入有向扇形面积
  $$\frac{r_1^2}{2}\operatorname{atan2}(\operatorname{cross}(u,v),\operatorname{dot}(u,v)).$$

将所有边的贡献相加，就是圆盘与多边形的交面积。正负号来自边的方向，不能逐条取绝对值，否则圆心在多边形外时会出错。

**相切也要作为切分点**

若一条边恰好与圆相切，且切点是整条边的中点，直接用中点判断会将整段误判为圆内。因此，求交时必须保留重根对应的相切点，而不只处理有两个交点的情况。

实现中先求圆心到直线的垂足，再由垂足到圆周的距离计算两个参数，避免直接计算判别式时对两个大数做相减。相切时两个参数相同，多出一个零长度小段不会影响面积。

**正确性**

半平面条件与攻击时间比较等价，故 $K$ 包含且仅包含第一个文明在时间上不劣于任何文明的点。对其中不在第一个基地内部的点，其对所有基地的幂都非负，因此恰好满足“不在任何基地内部”的要求。

边与圆的交点将每条边分为圆内、圆外两类。圆内段对应三角形面积，圆外段对应圆弧扇形面积；有向累加会抵消内部重叠部分，得到 $K\cap C_1$ 的面积。将它从 $K$ 的面积中扣除，便得到第一个文明的势力范围面积。

**复杂度**

半平面交排序需要 $O(n\log n)$ 时间，其余部分为 $O(n)$；总空间 $O(n)$。最后将放大后算出的面积除以 $10^6$。

## 代码

独立源码：`solutions/icpc_wuhan_2026/H.cpp`。

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef long double ld;
const int N=1e5+10;
const ld eps=1e-8L;
struct P{
    ld x,y;
    P operator +(P b){
        return {x+b.x,y+b.y};
    }
    P operator -(P b){
        return {x-b.x,y-b.y};
    }
    P operator *(ld t){
        return {x*t,y*t};
    }
};
struct line{
    ll a,b,c;
};
int n,tot,head,tail;
ll x[N],y[N],r[N];
line e[N],q[N];
P p[N];
ld cross(P a,P b){
    return a.x*b.y-a.y*b.x;
}
ld dot(P a,P b){
    return a.x*b.x+a.y*b.y;
}
ll det(line a,line b){
    return a.a*b.b-a.b*b.a;
}
int half(line a){
    return a.a>0 || (a.a==0 && a.b<=0);
}
bool cmp(line a,line b){
    if(half(a)!=half(b))return half(a)<half(b);
    ll d=det(a,b);
    if(d)return d>0;
    ll u=a.a?abs(a.a):abs(a.b),v=b.a?abs(b.a):abs(b.b);
    return (__int128)a.c*v<(__int128)b.c*u;
}
P meet(line a,line b){
    ld d=det(a,b);
    return {(ld)((__int128)a.c*b.b-(__int128)a.b*b.c)/d,
            (ld)((__int128)a.a*b.c-(__int128)a.c*b.a)/d};
}
bool out(line a,P b){
    return a.a*b.x+a.b*b.y-a.c>eps*hypotl(a.a,a.b);
}
int hpi(){
    sort(e,e+tot,cmp);
    int m=0;
    for(int i=0;i<tot;++i){
        if(m && det(e[m-1],e[i])==0 && half(e[m-1])==half(e[i]))continue;
        e[m++]=e[i];
    }
    head=0;tail=-1;
    for(int i=0;i<m;++i){
        while(tail-head>=1 && out(e[i],meet(q[tail-1],q[tail]))){
            --tail;
        }
        while(tail-head>=1 && out(e[i],meet(q[head],q[head+1]))){
            ++head;
        }
        if(tail>=head && det(q[tail],e[i])==0)return 0;
        q[++tail]=e[i];
    }
    while(tail-head>=2 && out(q[head],meet(q[tail-1],q[tail]))){
        --tail;
    }
    while(tail-head>=2 && out(q[tail],meet(q[head],q[head+1]))){
        ++head;
    }
    if(tail-head<2)return 0;
    m=0;
    for(int i=head;i<=tail;++i){
        int j=(i==tail?head:i+1);
        if(det(q[i],q[j])==0)return 0;
        p[m++]=meet(q[i],q[j]);
    }
    return m;
}
ld area(P a,P b,ld R){
    P v=b-a;
    ld A=dot(v,v);
    if(A<eps*eps)return 0;
    ld t[4]={0,1},mid=-dot(a,v)/A;
    P foot=a+v*mid;
    ld D=R*R-dot(foot,foot);
    int m=2;
    if(D>=0){
        ld z=sqrtl(D/A);
        ld u=mid-z,w=mid+z;
        if(u>0 && u<1)t[m++]=u;
        if(w>0 && w<1)t[m++]=w;
    }
    sort(t,t+m);
    ld ans=0;
    for(int i=0;i+1<m;++i){
        P u=a+v*t[i],w=a+v*t[i+1];
        P mid=a+v*((t[i]+t[i+1])/2);
        if(dot(mid,mid)<=R*R)ans+=cross(u,w)/2;
        else ans+=R*R*atan2l(cross(u,w),dot(u,w))/2;
    }
    return ans;
}
int main(){
    scanf("%d",&n);
    for(int i=0;i<n;++i){
        ld a,b,c;
        scanf("%Lf%Lf%Lf",&a,&b,&c);
        x[i]=llroundl(a*1000);
        y[i]=llroundl(b*1000);
        r[i]=llroundl(c*1000);
    }
    for(int i=1;i<n;++i){
        ll a=x[i]-x[0],b=y[i]-y[0];
        ll c=a*a+b*b+r[0]*r[0]-r[i]*r[i];
        e[tot++]={2*a,2*b,c};
    }
    e[tot++]={1,0,10000000-x[0]};
    e[tot++]={-1,0,10000000+x[0]};
    e[tot++]={0,1,10000000-y[0]};
    e[tot++]={0,-1,10000000+y[0]};
    int m=hpi();
    ld ans=0;
    for(int i=0;i<m;++i){
        P a=p[i],b=p[(i+1)%m];
        ans+=cross(a,b)/2-area(a,b,r[0]);
    }
    printf("%.12Lf\n",max((ld)0,ans)/1000000);
    return 0;
}
```
