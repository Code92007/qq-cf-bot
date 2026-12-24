# F · 暴击装备

本版 C++17 已编译通过，与原版核对了 3 组样例输出。

## 题意

VegiCat 要为游戏角色选择装备。角色有六个装备槽，第 $i$ 个槽位有 $c_i$ 件候选装备，第 $j$ 件的暴击率属性为 $p_{i,j}$，暴击伤害属性为 $d_{i,j}$。

每个槽位必须恰好选择一件装备。若第 $i$ 个槽位选择第 $k_i$ 件，记

$$P=\sum_{i=1}^{6}p_{i,k_i},\qquad D=\sum_{i=1}^{6}d_{i,k_i}.$$

角色的期望伤害定义为

$$1+\frac{\min(P,10^8)\cdot D}{10^{16}}.$$

请最大化期望伤害。

**时间限制：**3 秒。**空间限制：**1024 MB。

第一行包含六个整数 $c_1,\ldots,c_6$（$1\le c_i\le100$）。

之后依次给出六个槽位的候选装备。第 $i$ 个槽位的数据包含 $c_i$ 行，每行两个整数 $p_{i,j},d_{i,j}$（$0\le p_{i,j},d_{i,j}\le10^8$）。

输出最大可能的期望伤害。绝对误差或相对误差不超过 $10^{-9}$ 的答案均视为正确。

## 题解

**折半与支配删除**

常数 $1$ 和分母不影响最优选择。记 $C=10^8$，只需最大化整数 $\min(P,C)D$。

分别枚举前三个槽位和后三个槽位的选择，每一半最多 $100^3=10^6$ 个二维点，表示这半边的属性和 $(p,d)$。

若一个点的两个属性都不大于另一点，就可以删除它：与任意另一半组合时，目标函数在两个属性上都不减。按 $p$ 从大到小、相同时 $d$ 从大到小排序，只保留 $d$ 严格超过此前最大值的点，再反转，得到 $p$ 严格递增、$d$ 严格递减的前沿。重复点只保留一个。

设左前沿为 $(p_i,d_i)$，右前沿为 $(q_j,e_j)$，两者暂时都按第一维递增。候选值为

$$F(i,j)=c_{ij}(d_i+e_j),\qquad c_{ij}=\min(p_i+q_j,C).$$

**封顶后仍然成立的 Monge 性质**

取相邻两行两列。设 $d_2=d_1-u$、$e_2=e_1-v$，其中 $u,v\ge0$，并记 $S=d_1+e_1\ge0$。则

$$F(2,2)-F(2,1)-F(1,2)+F(1,1)$$
$$=S(c_{22}-c_{21}-c_{12}+c_{11})-u(c_{22}-c_{21})-v(c_{22}-c_{12})\le0.$$

原因是 $\min(z,C)$ 单调且凹：第一项的括号不大于零，后两项的括号非负。这个证明同时覆盖未封顶、部分封顶和全部封顶，不能只对 $P<C$ 的情况展开乘积。

将右前沿反转后，不等式方向变为非负，也就是较晚列相对较早列的优势随行号增加而不减。因此每行取**最左侧**最大值时，最优列号不减。

**分治求行最大值**

对行区间 $[l,r]$，维护最优列必在 $[L,R]$。扫描中间行 $mid$ 的所有候选列，求最左最优列 $best$；左半部分递归到 $[L,best]$，右半部分递归到 $[best,R]$。

```text
solve(l, r, L, R):
    若 l > r，返回
    mid = (l+r)/2
    扫描 j=L..R，求中间行的最左最大值 best
    用该值更新全局答案
    solve(l, mid-1, L, best)
    solve(mid+1, r, best, R)
```

比较时只在候选值**严格更大**时更新 best，即可保持最左优先。记录全局最大整数值 $V$，最后输出 $1+V/10^{16}$，使用 `long double` 并保留足够小数位。

**正确性与复杂度**

折半枚举涵盖全部装备方案；删除被支配点不会损失最优值；Monge 性质保证两侧递归保留各行的最优列；因此算法求出的全局最大值就是答案。

记两边枚举规模为 $N_1,N_2\le10^6$，前沿大小为 $L,R$。排序时间为 $O(N_1\log N_1+N_2\log N_2)$，分治扫描为 $O((L+R)\log(L+1))$，空间 $O(N_1+N_2)$。合并后的 $D\le6\cdot10^8$，目标值不超过 $6\cdot10^{16}$，有符号 64 位整数足够；乘法前务必提升到 64 位。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
using Point=pair<ll,ll>;
vector<Point>frontier(vector<Point>a) {
    sort(a.begin(),a.end(),greater<Point>());
    vector<Point>b;
    ll best=-1;
    for(auto [p,d]:a) {
        if(d>best) {
            best=d;
            b.emplace_back(p,d);
        }
    }
    reverse(b.begin(),b.end());
    return b;
}
int main() {

    array<int,6>c;
    for(int&x:c) {
        if(!((scanf("%d",&x)==1))) {
            return 0;
        }
    }
    array<vector<Point>,6>slots;
    for(int i=0;i<6;++i) {
        slots[i].resize(c[i]);
        for(auto&[p,d]:slots[i]) {
            scanf("%lld%lld",&p,&d);
        }
    }
    auto enumerate=[&](int start) {
        vector<Point>a;
        a.reserve(c[start]*c[start+1]*c[start+2]);
        for(auto [p,d]:slots[start]) {
            for(auto [q,e]:slots[start+1]) {
                for(auto [r,f]:slots[start+2]) {
                    a.emplace_back(p+q+r,d+e+f);
                }
            }
        }
        return frontier(move(a));
    };
    auto a=enumerate(0),b=enumerate(3);
    reverse(b.begin(),b.end());
    ll ans=0;
    function<void(int,int,int,int)>solve=[&](int l,int r,int L,int R) {
        if(l>r) {
            return;
        }
        int mid=(l+r)/2,opt=L;
        ll best=-1;
        for(int j=L;j<=R;++j) {
            ll val=min(a[mid].first+b[j].first,100000000LL)*
                    (a[mid].second+b[j].second);
            if(val>best) {
                best=val,opt=j;
            }
        }
        ans=max(ans,best);
        solve(l,mid-1,L,opt);
        solve(mid+1,r,opt,R);
    };
    solve(0,int(a.size())-1,0,int(b.size())-1);
    printf("%.15Lf\n",1.0L+ans/10000000000000000.0L);
}
```
