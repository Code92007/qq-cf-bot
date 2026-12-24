# L · 长距离滑行

本版验证：C++17 编译通过，独立模拟全部原始指令，检查了 5912 个来自小棋盘全部障碍物子集的可达局面、20000 个随机可达局面、300 个明确无解局面及全部 6 组样例。另验证了十万指令和坐标边界；尚无当前源码的在线 AC 记录。

## 题意

机器人从整数格子 $s$ 出发，依次执行字符串 $p$ 中的 `L/R/U/D`。每条指令都会沿指定方向一直滑行，停在第一个障碍物前；若下一格已有障碍物则原地不动，若一直没有障碍物则方案无效。

输入多组数据，每组给出 $s,t,p$；起终点坐标在 $[-10^9,10^9]$ 内，$1\le|p|\le10^5$，所有测试的指令长度之和不超过 $10^5$。

在执行前放置不超过 $|p|$ 个固定障碍物，使机器人执行全部指令后停在 $t$，或报告无解。障碍物互不相同，坐标必须位于 $[-2\times10^9,2\times10^9]$ 内，且不能位于 $s,t$。

## 题解

**同一坐标轴上的连续指令只保留最后一条**

将每个连续的水平指令段、竖直指令段分别压成最后一个方向，得到横纵交替的字符串 $q$。

例如 `LRLRUDDUL` 压缩为 `RUL`。在同一行的左右端或同一列的上下端都放好障碍物后，一整段指令的最终位置只由最后一个方向决定。构造时先安排 $q$ 的各个停点，再在必要的反方向远处补障碍物；最后必须模拟原串 $p$，不能只模拟压缩串。

下面构造停点序列 $P_0=s,P_1,\ldots,P_r=t$。执行方向为 $d_i$ 时，在 $P_i+d_i$ 放置障碍物，就能让该步停在 $P_i$，前提是它没有被别的障碍物提前挡住。

**先尝试矩形边界**

若最后一条水平指令为 `R`，就将矩形右边界设为 $t_x$；若为 `L`，将左边界设为 $t_x$。另一侧放到足够远处。竖直方向同理。

只要起点位于这个矩形中，执行每条指令时就滑向对应边界，最后一次水平、竖直移动分别确定终点的两个坐标。因此，这个构造的条件为：

- 最后水平指令为 `R/L` 时，分别要求 $t_x\ge s_x$ 或 $t_x\le s_x$。
- 最后竖直指令为 `U/D` 时，分别要求 $t_y\ge s_y$ 或 $t_y\le s_y$。
- 没有某一轴的指令时，该轴的起终点坐标必须相同。

只有一个方向，或只有两个相邻方向的情况，到这里已经处理完毕。不满足相应移动方向的条件就不可能到达目标。

**只出现三个方向时，增加一个转角构造**

通过旋转、镜像，可以将它归一化为只出现 `L/R/U`。矩形构造失败而仍可能有解的情况是：最后水平指令为 `R`，目标在起点左上方，且串中出现过 `L`。

令两个远端为 $-B+1$ 和 $B-1$，其中 $B=2\times10^9$。在首次 `L` 之前，`R` 走到远右端，`U` 原地不动；首次 `L` 到达远左端，随后的 `U` 上升到目标行，再由 `R` 到达目标横坐标。之后 `L/R` 在远左端与目标横坐标间往返，`U` 保持不动。

首次 `L` 后必有 `U` 和 `R`，因为 $q$ 横纵交替，且最后水平指令为 `R`。起点行与目标行不同，使先前用于阻止 `U` 的障碍物不会阻挡这一转角。其他缺失方向的情况对称处理。

**四个方向都有时，把中间行列完全分开**

现在尝试让 $q$ 的每一步都发生严格移动。为每个中间横坐标和纵坐标建立变量，同一条线段共用未改变的那个坐标。起点和终点的所有坐标暂时合并成一个抽象位置 $O$，表示包含它们的整个坐标区间。

每条方向指令产生一个严格不等式，例如 `R` 要求旧横坐标小于新横坐标。将小于关系建成有向边，做拓扑排序。

在每个坐标轴上，这些边形成一条首尾归于 $O$ 的折返链。该轴同时出现正反两个方向时，不会产生沿链绕回 $O$ 的有向环；两条链只共享 $O$。因此可以按拓扑序赋值：排在 $O$ 前面的变量放到所有起终点坐标左侧，后面的放到右侧，相邻变量间隔四格。

这样既满足每一步的方向，又保证不同中间行列及其相邻障碍物互不重合。注意，$O$ 只是确定相对顺序的抽象位置，真正的起终点仍使用输入坐标。

**额外枚举首尾相邻的冲突**

中间行列已全部分开，可能冲突的只剩首尾附近。

如果首尾线段同轴，它们的中间端点之间还可能缺少一个大小关系。分别加入“首段终点小于末段起点”和相反关系，尝试两次拓扑序。

如果末端必须放置的障碍物恰好挡住第一段，可以让第一段原地不动：在起点对应方向的相邻格放障碍物，删去压缩串第一条指令，对剩余部分重复构造。对称地，再尝试让最后一段原地不动。这三种安排各尝试两种首尾大小关系，总计六次。

这不是让任意中间指令原地不动；中间行列仍然保持互异，只为可能发生边界冲突的首段、末段保留例外。

**为什么这些情况足够**

没有某一方向时，机器人沿对应轴只能单调移动；矩形和转角构造恰好覆盖满足方向约束的情况。

四向都有时，严格拓扑构造的中间停点都位于起终点坐标区间外，且间距大于一。某个停点旁的障碍物不可能落在其他中间行列上，所以只需检查首末段：同轴重合的冲突由两种端点次序处理；末端相邻格挡住首段时，由首段原地不动处理；需要先到达终点再停止的情况，由末段原地不动处理。

进一步将前两条指令旋转、镜像为 `RU`，剩余的极端冲突只有两类：某轴之后再无同向指令，无法绕过末端障碍物；或首段原地不动后，另一轴也没有第二次同向移动，无法绕过新障碍物。这时障碍物必须位于唯一通路上，任意方案都不能通过。若存在所需的再次同向移动，相应不等式链会断开，六次拓扑尝试中便能安排正确的先后关系。

这也解释了为什么不能只做一次任意拓扑序，或只尝试“每步都移动”。

**用原始指令验收，再删去没有碰到的障碍物**

对每个候选方案，将障碍物分别按行、按列排序。模拟原串 $p$ 的每一条指令，二分找到指定方向的第一个障碍物，检查它确实能够停下，最终停在 $t$，且所有障碍物都合法。

只保留模拟中实际碰到的障碍物。每条指令最多碰到一个，因此保留后总数不会超过 $|p|$。删去其他障碍物不会改变路径：每条射线上原来最先碰到的障碍物都还在，可以按执行顺序归纳。

**复杂度**

只进行常数次构造、排序和原串模拟，时间 $O(|p|\log|p|)$，空间 $O(|p|)$。中间坐标离起终点区间的距离不超过 $4|p|$，仍在题目允许范围内；远端障碍物直接使用 $\pm2\times10^9$。

## 代码

独立源码：`solutions/icpc_chengdu_2026/L.cpp`。

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<ll,ll> P;
const int N=1e5+10;
const ll B=2e9;
char s[N];
string p,q;
P st,ed;
vector<P> answer;
vector<int> g[N];
int deg[N],que[N],X[N],Y[N];
ll val[N];
bool horizontal(char c){
    return c=='L' || c=='R';
}
P dir(char c){
    if(c=='L')return {-1,0};
    if(c=='R')return {1,0};
    if(c=='U')return {0,1};
    return {0,-1};
}
bool check(vector<P> &path){
    if(path.size()!=q.size()+1)return false;
    vector<P> obs;
    for(int i=0;i<(int)q.size();++i){
        P d=dir(q[i]),a=path[i],b=path[i+1];
        obs.push_back({b.first+d.first,b.second+d.second});
        if(horizontal(q[i]))obs.push_back({q[i]=='R'?-B:B,a.second});
        else obs.push_back({a.first,q[i]=='U'?-B:B});
    }
    sort(obs.begin(),obs.end());
    obs.erase(unique(obs.begin(),obs.end()),obs.end());
    vector<P> rows,hit;
    for(auto &u:obs){
        if(u==st || u==ed || abs(u.first)>B || abs(u.second)>B)return false;
        rows.push_back({u.second,u.first});
    }
    sort(rows.begin(),rows.end());
    P now=st;
    for(char &c:p){
        P z;
        if(horizontal(c)){
            auto it=lower_bound(rows.begin(),rows.end(),P{now.second,now.first});
            if(c=='R'){
                if(it==rows.end() || it->first!=now.second)return false;
                z={it->second,it->first};
                now.first=z.first-1;
            }
            else{
                if(it==rows.begin())return false;
                --it;
                if(it->first!=now.second)return false;
                z={it->second,it->first};
                now.first=z.first+1;
            }
        }
        else{
            auto it=lower_bound(obs.begin(),obs.end(),now);
            if(c=='U'){
                if(it==obs.end() || it->first!=now.first)return false;
                z=*it;
                now.second=z.second-1;
            }
            else{
                if(it==obs.begin())return false;
                --it;
                if(it->first!=now.first)return false;
                z=*it;
                now.second=z.second+1;
            }
        }
        hit.push_back(z);
    }
    if(now!=ed)return false;
    sort(hit.begin(),hit.end());
    hit.erase(unique(hit.begin(),hit.end()),hit.end());
    answer=hit;
    return true;
}
bool rectangle(){
    char x=0,y=0;
    for(char &c:q){
        if(horizontal(c))x=c;
        else y=c;
    }
    if(!x && st.first!=ed.first)return false;
    if(!y && st.second!=ed.second)return false;
    if(x=='R' && ed.first<st.first)return false;
    if(x=='L' && ed.first>st.first)return false;
    if(y=='U' && ed.second<st.second)return false;
    if(y=='D' && ed.second>st.second)return false;
    ll l=(x=='L'?ed.first:-B+1),r=(x=='R'?ed.first:B-1);
    ll b=(y=='D'?ed.second:-B+1),t=(y=='U'?ed.second:B-1);
    vector<P> path{st};
    for(char &c:q){
        P a=path.back();
        if(c=='L')a.first=l;
        if(c=='R')a.first=r;
        if(c=='U')a.second=t;
        if(c=='D')a.second=b;
        path.push_back(a);
    }
    return check(path);
}
P rotate(P a){
    return {-a.second,a.first};
}
char rotate(char c){
    if(c=='R')return 'U';
    if(c=='U')return 'L';
    if(c=='L')return 'D';
    return 'R';
}
bool corner(){
    P a=st,b=ed;
    string z=q;
    for(int r=0;r<4;++r){
        for(int flip=0;flip<2;++flip){
            P u=a,v=b;
            string w=z;
            if(flip){
                u.first=-u.first;v.first=-v.first;
                for(char &c:w){
                    if(c=='L')c='R';
                    else if(c=='R')c='L';
                }
            }
            char last=0;
            bool ok=true,seen=false;
            for(char &c:w){
                if(c=='D')ok=false;
                if(horizontal(c))last=c;
            }
            if(!ok || last!='R' || v.first>=u.first || v.second<=u.second)continue;
            vector<P> path{u};
            for(char &c:w){
                P x=path.back();
                if(c=='L')x.first=-B+1,seen=true;
                if(c=='R')x.first=seen?v.first:B-1;
                if(c=='U' && seen)x.second=v.second;
                path.push_back(x);
            }
            for(auto &x:path){
                if(flip)x.first=-x.first;
                for(int i=0;i<r;++i){
                    x={x.second,-x.first};
                }
            }
            if(check(path))return true;
        }
        a=rotate(a);b=rotate(b);
        for(char &c:z){
            c=rotate(c);
        }
    }
    return false;
}
void add(int u,int v){
    g[u].push_back(v);
    ++deg[v];
}
bool topo(int type,int order){
    string z=q;
    if(type==1)z.erase(z.begin());
    if(type==2)z.pop_back();
    int n=z.size(),cnt=0,lx=0,ly=0;
    if(!n)return false;
    for(int i=0;i<=n;++i){
        g[i].clear();deg[i]=0;
    }
    for(int i=1;i<=n;++i){
        if(horizontal(z[i-1]))lx=i;
        else ly=i;
    }
    if(!lx || !ly)return false;
    X[0]=Y[0]=0;
    for(int i=1;i<=n;++i){
        X[i]=X[i-1];Y[i]=Y[i-1];
        int a,b;
        if(horizontal(z[i-1])){
            a=X[i-1];b=(i==lx?0:++cnt);X[i]=b;
        }
        else{
            a=Y[i-1];b=(i==ly?0:++cnt);Y[i]=b;
        }
        if(z[i-1]=='L' || z[i-1]=='D')swap(a,b);
        add(a,b);
    }
    if(horizontal(z.front())==horizontal(z.back())){
        int a=horizontal(z.front())?X[1]:Y[1];
        int b=horizontal(z.back())?X[n-1]:Y[n-1];
        if(order)swap(a,b);
        add(a,b);
    }
    int head=0,tail=0;
    for(int i=0;i<=cnt;++i){
        if(!deg[i])que[tail++]=i;
    }
    while(head<tail){
        int u=que[head++];
        for(int &v:g[u]){
            if(!--deg[v])que[tail++]=v;
        }
    }
    if(tail!=cnt+1)return false;
    int anchor=0;
    while(que[anchor]!=0){
        ++anchor;
    }
    ll l=min({st.first,st.second,ed.first,ed.second});
    ll r=max({st.first,st.second,ed.first,ed.second});
    for(int i=0;i<=cnt;++i){
        if(i<anchor)val[que[i]]=l-4ll*(anchor-i);
        if(i>anchor)val[que[i]]=r+4ll*(i-anchor);
    }
    vector<P> path;
    if(type==1)path.push_back(st);
    for(int i=0;i<=n;++i){
        ll x=X[i]?val[X[i]]:(i>=lx?ed.first:st.first);
        ll y=Y[i]?val[Y[i]]:(i>=ly?ed.second:st.second);
        path.push_back({x,y});
    }
    if(type==2)path.push_back(ed);
    return check(path);
}
int main(){
    int T;
    scanf("%d",&T);
    while(T--){
        scanf("%lld%lld%lld%lld%s",&st.first,&st.second,&ed.first,&ed.second,s);
        p=s;q.clear();answer.clear();
        for(char &c:p){
            if(!q.empty() && horizontal(q.back())==horizontal(c))q.back()=c;
            else q.push_back(c);
        }
        bool ok=rectangle();
        if(!ok)ok=corner();
        for(int type=0;type<3 && !ok;++type){
            for(int order=0;order<2 && !ok;++order){
                ok=topo(type,order);
            }
        }
        if(!ok){
            puts("NO");
            continue;
        }
        puts("YES");
        printf("%d\n",(int)answer.size());
        for(auto &[x,y]:answer){
            printf("%lld %lld\n",x,y);
        }
    }
    return 0;
}
```
