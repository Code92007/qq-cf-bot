# B · 弹跳粒子

本版验证：C++17 编译通过，通过 53165 次直接反射、分裂模拟查询及全部 4 个原题样例询问。小网格逐格核对了可达状态，另检查了 $n=2$ 和 $n=10^9$ 时各十万次询问的规模；这里只记录本地验证，尚无当前源码的在线 AC 记录。

## 题意

$n\times n$ 网格的 $(x_0,y_0)$ 初始有四个粒子，分别朝四组水平、竖直方向运动。每一步先将越界方向反转，再在水平和竖直方向各产生一个继承方向的新粒子，原粒子消失。粒子之间互不影响，可以重叠。

输入多组数据。每组给出 $n,x_0,y_0,q$，再给出 $q$ 个询问 $A,B,C,t$；$2\le n\le10^9$，$0\le t\le10^9$，$|A|,|B|,|C|\le10^9$，且 $A,B$ 不同时为零。所有测试的询问总数不超过 $10^5$。

对每个询问，输出时刻 $t$ 在直线 $Ax+By+C=0$ 上至少有一个粒子的格子数，同一格只计算一次。

## 题解

**位置只与水平移动次数有关**

暂时忽略反射。固定一个初始方向 $(d_x,d_y)$，其中 $d_x,d_y\in\{-1,1\}$。每条分裂路径都可以看作从水平、竖直移动中选择一个的指令串。

若经过 $t$ 步，其中 $h$ 步水平移动，则终点为

$$(x_0+d_xh,\ y_0+d_y(t-h)),\qquad0\le h\le t.$$

每个整数 $h$ 都能通过一条对应的移动路径实现。反射可以分别在横纵坐标上处理：某个坐标只在该方向被选择时改变，所以它的位置只取决于该方向累计移动了多少步。

**用三角波统一处理反射**

先将坐标减一，网格范围变成 $[0,L]$，其中 $L=n-1$。令周期 $W=2L$，定义

$$\operatorname{fold}(z)=\min(u,W-u),\qquad u=z\bmod W\in[0,W).$$

这就是在两个端点之间往返的三角波。一个初始方向对应的实际位置为

$$\left(1+\operatorname{fold}(x_0-1+d_xh),
1+\operatorname{fold}(y_0-1+d_y(t-h))\right).$$

横纵坐标关于 $h$ 都以 $W$ 为周期。因此，若 $t\ge W$，只需保留一个完整周期的参数；总之只用枚举

$$0\le h\le H=\min(t,W-1).$$

这里枚举的是参数区间，不会逐个枚举其中的整数。

**折叠后的轨迹至多分成二十条线段**

三角波仅在展开坐标为 $L$ 的整数倍时改变斜率。参数区间长度小于 $2L$，所以每个坐标最多有两个内部折点；横纵折点合并后，至多将一个初始方向切成五段。

每一段内，两个坐标关于 $h$ 都是斜率为 $1$ 或 $-1$ 的一次函数。因此得到一条斜率为 $1$ 或 $-1$ 的对角线段，且线段上的每个整数横坐标都恰好对应一个可达格子。四种初始方向总计至多二十段。

折点参数都是整数，作为相邻两段的公共端点保留即可，最后统一去重。处理负展开坐标时要使用向下取整的除法，不能直接依赖 C++ 对负数整数除法的截零规则。

**与询问直线求交**

对一段长度为 $\ell$ 的参数轨迹，写成

$$(x,y)=(x_s,y_s)+h(d_x,d_y),\qquad0\le h\le\ell.$$

代入询问直线，得到

$$(Ad_x+Bd_y)h+(Ax_s+By_s+C)=0.$$

若一次项系数非零，检查唯一解是否为区间内的整数；合法时得到一个格子。若一次项系数为零，且常数项也为零，则整段都在询问直线上；否则没有贡献。退化为单点的线段直接检查即可。

**整段和孤立交点分别去重**

所有与询问直线重合的线段必然具有相同斜率，可以用整数横坐标区间表示。将这些区间排序合并，累加每段的 $r-l+1$。

其余交点按坐标去重，再排除横坐标已被合并区间覆盖的点。存在重合线段时，询问直线不可能竖直，因此其横坐标能唯一确定纵坐标，这样判断覆盖不会误删其他格子。

**正确性**

分裂过程包含每一种水平、竖直移动次数组合，三角波又准确还原每个方向的反射位置，因此参数轨迹的并集恰好是时刻 $t$ 的所有有粒子格子。

周期截取不改变轨迹并集，按全部折点切分也不遗漏任何整数参数。线性方程检查计算出每条轨迹与询问直线的全部整数交点，区间合并与交点去重使每个格子恰好计算一次，所以最终计数正确。

**复杂度**

每个询问只处理常数条线段及交点，时间、额外空间均为 $O(1)$；总时间 $O(q)$。所有坐标、直线代入值与答案均使用 `ll`。

## 代码

独立源码：`solutions/icpc_chengdu_2026/B.cpp`。

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<ll,ll> P;
const int N=40,M=10;
ll n,x,y,L,W,A,B,C,t,H,cut[M];
P pt[N],seg[N];
int pc,sc,cc;
ll fold(ll x){
    x%=W;
    if(x<0)x+=W;
    return (x<=L?x:W-x)+1;
}
ll divfloor(ll x,ll y){
    ll q=x/y;
    if(x%y<0)--q;
    return q;
}
void split(ll a,int d){
    ll b=a+d*H;
    for(ll k=divfloor(min(a,b),L);k<=divfloor(max(a,b),L);++k){
        ll h=(k*L-a)*d;
        if(h>0 && h<H)cut[cc++]=h;
    }
}
void add(P a,P b,ll len){
    ll v=A*a.first+B*a.second+C;
    if(!len){
        if(!v)pt[pc++]=a;
        return;
    }
    ll dx=(b.first-a.first)/len,dy=(b.second-a.second)/len;
    ll d=A*dx+B*dy;
    if(!d){
        if(!v)seg[sc++]={min(a.first,b.first),max(a.first,b.first)};
        return;
    }
    if((-v)%d)return;
    ll h=(-v)/d;
    if(h>=0 && h<=len)pt[pc++]={a.first+h*dx,a.second+h*dy};
}
ll query(){
    pc=sc=0;
    H=min(t,W-1);
    for(int dx=-1;dx<=1;dx+=2){
        for(int dy=-1;dy<=1;dy+=2){
            ll a=x-1,b=y-1+dy*t;
            cc=0;cut[cc++]=0;cut[cc++]=H;
            split(a,dx);
            split(b,-dy);
            sort(cut,cut+cc);
            cc=unique(cut,cut+cc)-cut;
            if(cc==1)add({fold(a),fold(b)},{fold(a),fold(b)},0);
            for(int i=0;i+1<cc;++i){
                ll l=cut[i],r=cut[i+1];
                add({fold(a+dx*l),fold(b-dy*l)},
                    {fold(a+dx*r),fold(b-dy*r)},r-l);
            }
        }
    }
    sort(seg,seg+sc);
    int m=0;
    for(int i=0;i<sc;++i){
        if(m && seg[i].first<=seg[m-1].second+1){
            seg[m-1].second=max(seg[m-1].second,seg[i].second);
        }
        else seg[m++]=seg[i];
    }
    ll ans=0;
    for(int i=0;i<m;++i){
        ans+=seg[i].second-seg[i].first+1;
    }
    sort(pt,pt+pc);
    pc=unique(pt,pt+pc)-pt;
    for(int i=0;i<pc;++i){
        bool ok=true;
        for(int j=0;j<m;++j){
            if(seg[j].first<=pt[i].first && pt[i].first<=seg[j].second)ok=false;
        }
        if(ok)++ans;
    }
    return ans;
}
int main(){
    int T;
    scanf("%d",&T);
    while(T--){
        int q;
        scanf("%lld%lld%lld%d",&n,&x,&y,&q);
        L=n-1;W=2*L;
        while(q--){
            scanf("%lld%lld%lld%lld",&A,&B,&C,&t);
            printf("%lld\n",query());
        }
    }
    return 0;
}
```
