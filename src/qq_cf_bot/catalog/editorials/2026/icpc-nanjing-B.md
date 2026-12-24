# B · 环线

本版 C++17 已编译通过，与原版核对了 1 组样例输出，通过 1942 组样例或独立检查器校验。

## 题意

给定一圈摆渡车站点、各站点权与允许中转的枢纽。对每次询问求两个站点间的最小通行代价。

有多组测试数据。第一行输入一个整数 $T$（$1 \leq T \leq 10^4$），表示测试数据组数。对于每组测试数据：

第一行输入三个正整数 $n$、$k$ 和 $q$（$3 \leq n \leq 5 \cdot 10^5$，$1 \leq k \leq n$，$1 \leq q \leq 10^6$），分别表示站点数量、换乘中心数量和询问数量。

第二行输入 $n$ 个正整数 $a_1, a_2, \dots, a_n$（$1 \leq a_i \leq 10^6$），表示每座站点的系数。

第三行输入 $k$ 个互不相同的正整数 $p_1, p_2, \dots, p_k$（$1 \leq p_i \leq n$），表示所有换乘中心的编号。

对于接下来的 $q$ 行，第 $i$ 行输入两个正整数 $u_i$ 和 $v_i$（$1 \leq u_i, v_i \leq n$，$u_i \neq v_i$），表示询问从站点 $u_i$ 到站点 $v_i$ 的最小总费用。

保证所有测试数据中 $n$ 的总和不超过 $5 \cdot 10^5$，$q$ 的总和不超过 $10^6$。

对于每次询问，输出一行，包含一个整数，表示从站点 $u_i$ 到站点 $v_i$ 的最小总费用。

## 题解

**最便宜的枢纽**

设 $h$ 是 $a$ 最小的枢纽，$g=\min_i a_i$。一条路径里的内部枢纽 $v$ 可以替换为 $h$：它左右两条边都存在，且代价不会增加。重复替换并删去非负长度的闭合段，可知最优路径至多经过一次内部枢纽 $h$。

两个枢纽 $u,v$ 的距离为

$$d(u,v)=\min(a_ua_v,(a_u+a_v)g).$$

证明：直接边对应第一项。至少两条边的路径，其第一条与最后一条边之和不小于 $(a_u+a_v)g$；选择最小 $a$ 的顶点作为中间点可达到第二项。若两个端点相同，距离单独设为零。

**求所有点到 h 的距离**

对普通点，路径可以写成从 $h$ 直接到某点 $t$，随后沿环走到目的点。若中间再次出现枢纽，则可替换为 $h$ 并缩短路径。

因此将每个点的初始距离设为 $a_ha_i$，将 $h$ 自身设为零，只保留环边跑一次多源 Dijkstra。计算结束后，枢纽点的距离直接用上面的两枢纽公式覆盖。这个覆盖不要再传播：普通点距离已经由“直接边加环上路径”完整表示。

对于两个普通点 $u,v$，答案是

$$\min(\operatorname{cyc}(u,v),d(h,u)+d(h,v)).$$

**一个普通点与一个枢纽**

令普通点为 $u$、枢纽为 $v$。经过内部枢纽 $h$ 的方案已经得到；其余方案一定是先沿环走到 $t$，再直接到 $v$：

$$\min_t\{\operatorname{cyc}(u,t)+a_ta_v\}.$$

令 $P_i$ 为环上的前缀距离，$W$ 为环长，$z=a_v$。按 $t\le u$ 或 $t\ge u$ 拆开，两条环路径得到四个式子：

$$P_u+\min_{t\le u}(a_tz-P_t),$$
$$-P_u+\min_{t\ge u}(a_tz+P_t),$$
$$W-P_u+\min_{t\le u}(a_tz+P_t),$$
$$W+P_u+\min_{t\ge u}(a_tz-P_t).$$

将查询按普通点 $u$ 分组。正向扫描维护前缀内的两组直线 $a_tz\pm P_t$，反向扫描维护后缀内的两组直线。Li Chao 树在 $z\in[1,10^6]$ 上查询最小值。四项及 $d(h,u)+d(h,v)$ 取最小即可。

**正确性与边界**

上述分类覆盖了无内部枢纽、有内部枢纽、两个端点都是枢纽三种情形。用 $h$ 替换得到的是合法游走，删环不会增加代价，所以即使表达式对应的游走重复顶点，也不会低于真实最短路。反过来，每种真实最短路都被某个表达式覆盖，故答案相等。

同点查询输出零；Li Chao 查询值、边权乘积和环长均用 64 位。时间 $O(n\log n+(n+q)\log 10^6)$，空间取决于 Li Chao 的静态或动态实现，约 $O(n+q+10^6)$。验证使用显式构造全部枢纽边的 Floyd 最短路作独立对照。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF=(1LL<<62);
struct Line {
    ll m=0,b=INF;
    ll at(int x) const {
        return m*x+b;
    }
};
struct LiChao {
    vector<int>xs;
    vector<Line>tree;
    LiChao(const vector<int>&v):xs(v),tree(4*v.size()+4) {
    }
    void clear() {
        fill(tree.begin(),tree.end(),Line{});
    }
    void add(Line line,int node,int l,int r) {
        int mid=(l+r)/2;
        bool l1=line.at(xs[l])<tree[node].at(xs[l]),
             middle=line.at(xs[mid])<tree[node].at(xs[mid]);
        if(middle) {
            swap(line,tree[node]);
        }
        if(l==r) {
            return;
        }
        if(l1!=middle) {
            add(line,node*2,l,mid);
        }
        else {
            add(line,node*2+1,mid+1,r);
        }
    }
    void add(Line line) {
        add(line,1,0,(int)xs.size()-1);
    }
    ll get(int index) {
        int node=1,l=0,r=(int)xs.size()-1;
        ll ans=INF;
        while(true) {
            ans=min(ans,tree[node].at(xs[index]));
            if(l==r) {
                return ans;
            }
            int mid=(l+r)/2;
            if(index<=mid) {
                node*=2;
                r=mid;
            }
            else {
                node=node*2+1;
                l=mid+1;
            }
        }
    }
};
struct Query {
    int u,v,xi;
};
int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        int n,k,q;
        scanf("%d%d%d",&n,&k,&q);
        vector<ll>a(n);
        for(auto&x:a) {
            scanf("%lld",&x);
        }
        vector<char>hub(n);
        int h=-1;
        for(int j=0,p;j<k;++j) {
            scanf("%d",&p);
            --p;
            hub[p]=1;
            if(h<0 || a[p]<a[h]) {
                h=p;
            }
        }
        ll g=*min_element(a.begin(),a.end());
        vector<ll>pref(n+1);
        for(int i=0;i<n;++i) {
            pref[i+1]=pref[i]+a[i]*a[(i+1)%n];
        }
        ll W=pref[n];
        auto cyclic=[&](int u,int v) {
            ll d=abs(pref[u]-pref[v]);
            return min(d,W-d);
        };
        vector<ll>dist(n);
        priority_queue<pair<ll,int>,vector<pair<ll,int>>,
                       greater<pair<ll,int>>>
            heap;
        for(int i=0;i<n;++i) {
            dist[i]=i==h?0:a[h]*a[i];
            heap.push({dist[i],i});
        }
        while(!heap.empty()) {
            auto [d,u]=heap.top();
            heap.pop();
            if(d!=dist[u]) {
                continue;
            }
            for(int v:{(u+n-1)%n,(u+1)%n}) {
                if(d+a[u]*a[v]<dist[v]) {
                    dist[v]=d+a[u]*a[v];
                    heap.push({dist[v],v});
                }
            }
        }
        for(int i=0;i<n;++i) {
            if(hub[i]) {
                dist[i]=i==h?0:min(a[h]*a[i],(a[h]+a[i])*g);
            }
        }
        vector<Query>q1(q);
        vector<ll>ans(q);
        vector<int>head(n,-1),next(q,-1),xs;
        for(int j=0;j<q;++j) {
            int u,v;
            scanf("%d%d",&u,&v);
            --u;
            --v;
            q1[j]={u,v,-1};
            if(u==v) {
                ans[j]=0;
            }
            else if(hub[u] && hub[v]) {
                ans[j]=min(a[u]*a[v],(a[u]+a[v])*g);
            }
            else if(!hub[u] && !hub[v]) {
                ans[j]=min(cyclic(u,v),dist[u]+dist[v]);
            }
            else {
                if(hub[u]) {
                    swap(u,v);
                }
                q1[j]={u,v,-1};
                ans[j]=dist[u]+dist[v];
                next[j]=head[u];
                head[u]=j;
                xs.push_back((int)a[v]);
            }
        }
        if(!xs.empty()) {
            sort(xs.begin(),xs.end());
            xs.erase(unique(xs.begin(),xs.end()),xs.end());
            for(int u=0;u<n;++u) {
                for(int j=head[u];j>=0;j=next[j]) {
                    q1[j].xi=lower_bound(xs.begin(),xs.end(),a[q1[j].v])-
                              xs.begin();
                }
            }
            LiChao minus(xs),plus(xs);
            for(int u=0;u<n;++u) {
                minus.add({a[u],-pref[u]});
                plus.add({a[u],pref[u]});
                for(int j=head[u];j>=0;j=next[j]) {
                    int t=q1[j].xi;
                    ans[j]=min({ans[j],pref[u]+minus.get(t),
                                 W-pref[u]+plus.get(t)});
                }
            }
            minus.clear();
            plus.clear();
            for(int u=n-1;u>=0;--u) {
                minus.add({a[u],-pref[u]});
                plus.add({a[u],pref[u]});
                for(int j=head[u];j>=0;j=next[j]) {
                    int t=q1[j].xi;
                    ans[j]=min({ans[j],-pref[u]+plus.get(t),
                                 W+pref[u]+minus.get(t)});
                }
            }
        }
        for(ll val:ans) {
            printf("%lld\n",val);
        }
    }
}
```
