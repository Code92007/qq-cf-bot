# B · 雨鹿行走

本版 C++17 已编译通过，与原版核对了 1 组样例输出。

## 题意

VegiCat 最近在玩《Rain World》。游戏中的雨鹿是高大的中立生物，能帮助玩家穿过危险的虫草地带。VegiCat 想研究它们的运动。

东西向数轴的线段 $[0,L]$ 上有 $N$ 只雨鹿，坐标向东递增，每只雨鹿视为一个点。时刻 $0$，第 $i$ 只雨鹿位于 $a_i$，朝东或朝西。它的支配等级为 $i$，编号越大，等级越高。每只雨鹿始终保持初始朝向，行走速度为 $1$，低头等待时静止；行走和低头之间的切换不消耗时间。

考虑尚未离开线段的一只朝东的雨鹿（坐标 $x$）和一只朝西的雨鹿（坐标 $y$）。当且仅当 $x<y$ 时，它们相向而行。如果 $0<y-x\le K$，等级较低的雨鹿必须低头等待等级较高的雨鹿。**即使等级较高的雨鹿也正在低头等待，这条规则仍然生效。**

从时刻 $0$ 开始，对所有雨鹿对同时应用上述规则。只要至少有一只等级更高的雨鹿满足等待条件，该雨鹿就必须静止；否则它就行走。两只雨鹿到达同一坐标时，视为已经相互经过，不再因彼此而等待；初始坐标相同的情况也如此。同向的雨鹿，以及朝西的雨鹿位于朝东的雨鹿左侧的情况，都不会使彼此等待。多只雨鹿可以占据同一坐标。

朝东的雨鹿一到达 $L$ 就离开线段，朝西的雨鹿一到达 $0$ 就离开。离开后不再参与过程。初始就在自己出口端点的雨鹿在时刻 $0$ 离开。

求每只雨鹿离开线段的时刻。可以证明它们都会在有限时间后离开，且所有离开时刻都是整数。

**时间限制：**15 秒。**空间限制：**1024 MB。

第一行包含整数 $T$（$1\le T\le1000$），表示测试用例数。

每个测试用例的第一行包含 $N,L,K$（$1\le N\le2000$，$1\le L\le10^9$，$1\le K\le L$）。

接下来 $N$ 行，第 $i$ 行包含整数 $a_i$ 和字符 $v_i$（$0\le a_i\le L$，$v_i\in\{\texttt{E},\texttt{W}\}$）。其中 `E` 表示朝东，`W` 表示朝西，该雨鹿的支配等级为 $i$。初始坐标不一定互不相同。

保证所有测试用例的 $N$ 之和不超过 $10^4$。

每个测试用例输出一行，包含按输入顺序排列的 $N$ 个整数，表示各只雨鹿离开线段的时刻。

## 题解

**阻挡关系与两份坐标排序**

对每对相向、尚未相遇的鹿，间距进入 $(0,K]$ 时，给较弱者增加一个阻挡者；相遇或强者离开时，删除这个阻挡者。某只鹿的阻挡者数为零才以速度 $1$ 前进，否则静止。无需沿阻挡链递归更新：阻挡资格与强者是否静止无关。

阻挡关系只在两类几何事件改变：东向鹿与西向鹿间距等于 $K$，以及两鹿实际坐标相等。前者可转成两条移动轨迹相交：将所有东向鹿坐标加 $K$，西向鹿不变。

因此维护两份有序双向链表，一份按真实坐标，一份将东向鹿平移 $K$ 后排序。另维护离开端点的事件。只有相邻轨迹需要预约相遇事件；每个预约记版本号，邻接关系或速度改变时使旧预约失效。

**同向鹿的平局顺序为什么重要**

同坐标时固定规定：西向在东向之前；同为东向时弱者在前、强者在后；同为西向时强者在前、弱者在后。这正是运动方向上“强者可以穿过弱者”的顺序。

若同向弱者追到前方静止的强者，阻挡强者的每只异向鹿也会阻挡这个弱者，弱者不能越过强者。所以这种只接触、不改变上述顺序的追及无需触发事件。只预约速度上确实接近、且平局顺序将反转的相邻元素。异向鹿朝彼此前进，最多相遇一次；同向只有强者越过弱者，最多一次。每份链表的真实换序总数为 $O(n^2)$。

**同一时刻必须整体处理**

将时间和位置都扩大两倍，速度仍为 $-1,0,1$。所有事件时刻均为整数：运动与等待转折可在 $t+x,t-x$ 两坐标中归纳，整数初始位置和整数 $K$ 使等待结束所累积的等待时间为整数；两条运动轨迹相交至多产生半整数时间。最后离开时间为整数。

一次取出堆中最早时刻的全部事件。此时先保持旧速度不变，在每份链表中收集事件处**所有同坐标元素**。真实坐标组里的东西向配对删除阻挡，平移坐标组里的配对增加阻挡，然后按固定平局顺序重排整组。这样也覆盖很多轨迹同时相遇、部分轨迹正在等待的情况。

处理离开的鹿并清除其阻挡关系后，统一按新的阻挡数修改速度，再预约受影响的相邻对和离开事件。不能处理一对鹿后立刻修改速度，否则会改变同一时刻其他事件的含义。初始时即在出口的鹿先移除；初始同坐标鹿视为已经相遇。

**正确性与复杂度**

初始直接枚举所有配对建立正确的阻挡关系。在两个连续事件之间，排序、阻挡关系和速度均不变，线性移动准确。关系改变只可能发生在上述两种相交或离开事件；排序首次改变必有相邻证书失效，整组处理保证不会漏掉同一时刻的相交。统一更新后的阻挡计数再次与规则一致，归纳得出所有离开时间正确。

每次真正换序可计入某对鹿的一次穿越，组内操作也可计入这些相遇配对。邻居和速度改变只增加常数个预约。时间 $O(n^2\log n)$，空间 $O(n^2)$，包括配对标记和允许延迟删除的事件堆。实现用 64 位时间。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Event {
    ll time;
    int type,l,r,version;
    bool operator>(const Event&other) const {
        return time>other.time;
    }
};
int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        ll L,K;
        scanf("%d%lld%lld",&n,&L,&K);
        vector<ll>p1(n),last(n),ans(n,-1);
        vector<int>direction(n),velocity(n),blockers(n),ev(n),cs(n,-1);
        vector<unsigned char>alive(n,1),active(size_t(n)*n);
        int rem=n;
        for(int i=0;i<n;++i) {
            ll a;
            char d;
            scanf("%lld %c",&a,&d);
            p1[i]=2*a;
            direction[i]=d=='E'?1:-1;
            if((direction[i]==1 && a==L) ||
               (direction[i]==-1 && a==0)) {
                alive[i]=0;
                ans[i]=0;
                --rem;
            }
        }
        for(int i=0;i<n;++i) {
            if(alive[i]) {
                for(int j=i+1;j<n;++j) {
                    if(alive[j] && direction[i]!=direction[j]) {
                        ll gap=
                            direction[i]==1?p1[j]-p1[i]:p1[i]-p1[j];
                        if(gap>0 && gap<=2*K) {
                            active[size_t(i)*n+j]=1;
                            ++blockers[i];
                        }
                    }
                }
            }
        }
        for(int i=0;i<n;++i) {
            velocity[i]=alive[i] && blockers[i]==0?direction[i]:0;
        }
        vector<vector<int>>pre(2,vector<int>(n,-1)),
            next(2,vector<int>(n,-1));
        vector<vector<int>>version(2,vector<int>(n)),
            ds(2,vector<int>(n,-1)),seen(2,vector<int>(n,-1));
        auto tl=[&](int i,int j) {
            if(direction[i]!=direction[j]) {
                return direction[i]==-1;
            }
            return direction[i]==1?i<j:i>j;
        };
        auto x1=[&](int list,int i,ll time) {
            return p1[i]+velocity[i]*(time-last[i])+
                   (list==1 && direction[i]==1?2*K:0);
        };
        priority_queue<Event,vector<Event>,greater<Event>>heap;
        auto se=[&](int list,int i,ll time) {
            if(i<0 || !alive[i]) {
                return;
            }
            int j=next[list][i];
            if(j<0 || !alive[j] || velocity[i]<=velocity[j] || !tl(j,i)) {
                return;
            }
            ll gap=x1(list,j,time)-x1(list,i,time);
            assert(gap>=0 && gap%(velocity[i]-velocity[j])==0);
            ll when=time+gap/(velocity[i]-velocity[j]);
            assert(when>time);
            heap.push({when,list,i,j,version[list][i]});
        };
        auto se1=[&](int i,ll time) {
            if(!alive[i] || velocity[i]==0) {
                return;
            }
            ll p=x1(0,i,time);
            ll when=time+(velocity[i]==1?2*L-p:p);
            assert(when>time);
            heap.push({when,2,i,-1,ev[i]});
        };
        for(int list=0;list<2;++list) {
            vector<int>order;
            for(int i=0;i<n;++i) {
                if(alive[i]) {
                    order.push_back(i);
                }
            }
            sort(order.begin(),order.end(),[&](int i,int j) {
                ll x=x1(list,i,0),y=x1(list,j,0);
                return x!=y?x<y:tl(i,j);
            });
            for(int p=0;p<int(order.size());++p) {
                int i=order[p];
                pre[list][i]=p?order[p-1]:-1;
                next[list][i]=p+1<int(order.size())?order[p+1]:-1;
            }
            for(int i:order) {
                se(list,i,0);
            }
        }
        for(int i=0;i<n;++i) {
            se1(i,0);
        }
        int epoch=0;
        auto valid=[&](const Event&e) {
            if(!alive[e.l]) {
                return false;
            }
            if(e.type==2) {
                return ev[e.l]==e.version && velocity[e.l]!=0;
            }
            return alive[e.r] && next[e.type][e.l]==e.r &&
                   version[e.type][e.l]==e.version;
        };
        while(rem) {
            while(!heap.empty() && !valid(heap.top())) {
                heap.pop();
            }
            assert(!heap.empty());
            ll time=heap.top().time;
            ++epoch;
            vector<pair<int,int>>dirty;
            vector<int>changed,exits;
            auto md=[&](int list,int i) {
                if(i>=0 && ds[list][i]!=epoch) {
                    ds[list][i]=epoch;
                    ++version[list][i];
                    dirty.emplace_back(list,i);
                }
            };
            auto mc=[&](int i) {
                if(cs[i]!=epoch) {
                    cs[i]=epoch;
                    changed.push_back(i);
                }
            };
            auto cp=[&](int i,int j,bool to) {
                if(i>j) {
                    swap(i,j);
                }
                auto&flag=active[size_t(i)*n+j];
                if(bool(flag)!=to) {
                    flag=to;
                    blockers[i]+=to?1:-1;
                    mc(i);
                }
            };
            while(!heap.empty() && heap.top().time==time) {
                Event e=heap.top();
                heap.pop();
                if(!valid(e)) {
                    continue;
                }
                if(e.type==2) {
                    exits.push_back(e.l);
                    continue;
                }
                int list=e.type;
                if(seen[list][e.l]==epoch) {
                    continue;
                }
                ll val=x1(list,e.l,time);
                int first=e.l;
                while(pre[list][first]>=0 &&
                      x1(list,pre[list][first],time)==val) {
                    first=pre[list][first];
                }
                vector<int>group,east,west;
                int after=first;
                while(after>=0 && x1(list,after,time)==val) {
                    group.push_back(after);
                    seen[list][after]=epoch;
                    (direction[after]==1?east:west).push_back(after);
                    after=next[list][after];
                }
                for(int i:east) {
                    for(int j:west) {
                        cp(i,j,list==1);
                    }
                }
                int before=pre[list][first];
                md(list,before);
                for(int i:group) {
                    md(list,i);
                }
                sort(group.begin(),group.end(),tl);
                if(before>=0) {
                    next[list][before]=group.front();
                }
                if(after>=0) {
                    pre[list][after]=group.back();
                }
                for(int p=0;p<int(group.size());++p) {
                    int i=group[p];
                    pre[list][i]=p?group[p-1]:before;
                    next[list][i]=
                        p+1<int(group.size())?group[p+1]:after;
                }
            }
            for(int i:exits) {
                if(alive[i]) {
                    p1[i]=x1(0,i,time);
                    last[i]=time;
                    alive[i]=0;
                    --rem;
                    assert(time%2==0);
                    ans[i]=time/2;
                    ++ev[i];
                    for(int list=0;list<2;++list) {
                        int before=pre[list][i],after=next[list][i];
                        if(before>=0) {
                            next[list][before]=after;
                        }
                        if(after>=0) {
                            pre[list][after]=before;
                        }
                        md(list,before);
                        md(list,i);
                        pre[list][i]=next[list][i]=-1;
                    }
                    for(int j=0;j<n;++j) {
                        if(j!=i && direction[i]!=direction[j]) {
                            cp(i,j,false);
                        }
                    }
                }
            }
            for(int i:changed) {
                if(alive[i]) {
                    int v=blockers[i]?0:direction[i];
                    if(velocity[i]!=v) {
                        p1[i]=x1(0,i,time);
                        last[i]=time;
                        velocity[i]=v;
                        ++ev[i];
                        for(int list=0;list<2;++list) {
                            md(list,pre[list][i]);
                            md(list,i);
                        }
                        se1(i,time);
                    }
                }
            }
            for(auto [list,i]:dirty) {
                se(list,i,time);
            }
        }
        for(int i=0;i<n;++i) {
            printf("%lld%c",ans[i],(i+1==n?'\n':' '));
        }
    }
}
```
