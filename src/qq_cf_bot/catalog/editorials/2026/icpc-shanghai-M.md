# M 棋盘游戏

本地验证通过。91 组三阶段真实进程重启测试，检查占位、禁用格、换列与阶段信息隔离，包含 n=100 及最小允许列表。 [QOJ #3645030 · AC](https://qoj.ac/submission/3645030)

## 题意

三个阶段各自读取允许的信息，为棋子分配行列，同时满足列表、目标行、换列、禁用格与互不冲突的约束。

## 题解

把每个棋子视为二分图的一条边。若同一行内的棋子必须选择不同的列，就把这一行作为一端的顶点，把列号作为边的颜色。棋子的其他互异性要求可以放在另一端。三个阶段使用同一个二分多重图列表边染色算法。

**Alice 选列。** 左侧是初始行，右侧是棋子颜色，每个棋子连接其所在行和颜色。两端度数都是 $n+1$。棋子 $i$ 这条边可以选的列恰是 $L_i$，其中至少有 $n+1$ 列。按列表做边染色后，同一行的棋子不重叠，同色棋子分布在不同的列。

**Bob 选行。** 设颜色 $g$ 的棋子占据的列集为 $C_g$，大小恰好是 $n+1$。Bob 能从棋盘 1 的颜色记录直接求出它。对该颜色所有棋子，统一排除在 $C_g$ 的任意一列中出现禁用格的行。这样的行至多 $n+1$ 个，所以 $2n+2$ 行中至少有 $n+1$ 行可用。把棋子的颜色和当前列作为两端顶点。颜色的度为 $n+1$，一列中至多有 $n$ 个棋子，故最大度为 $n+1$。用允许行的列表给边染色，每一列中的棋子落在不同行，同色棋子也占据不同行。Bob 同时为 Charlie 留下了一个保证，棋子所在行的 $C_g$ 中所有位置都没有禁用格。

**Charlie 换列。** 从棋盘 2 的编号记录和颜色信息恢复每个集合 $C_g$。将每个棋子的当前行 $a_i$ 和目标行 $h_i$ 作为两端顶点。每个当前行中同色棋子至多一个，故有至多 $n$ 个棋子。每个目标行各颜色恰有一个棋子，度为 $n$。棋子 $i$ 的允许目的列是 $C_{g_i}$ 去掉当前列，恰有 $n$ 种选择。列表边染色使得每个当前行内的目的列不同，因此第一步同时换列不会碰撞。Bob 留下的保证又使所有目的格都可用。每个目标行内的目的列也不同，因此第二步同时换行不会碰撞。

**如何做列表边染色。** 下面给出 Galvin 定理的构造。设二分多重图的最大度为 $D$，每条边的允许列表至少有 $D$ 个颜色。首先求一套普通的 $D$ 色边染色，把普通颜色作为优先级。逐条插入边 $(u,v)$ 时，取左端未用的颜色 $a$ 和右端未用的颜色 $b$。若左端也未用 $b$，可直接使用 $b$。否则从 $u$ 出发走颜色 $b,a$ 交替的路径。各色各顶点至多一条边，且 $u$ 缺 $a$，所以这是一条链。从左侧起点到右侧须经过奇数条边，奇数步走的都是 $b$，因此不可能走到缺 $b$ 的 $v$。交换链上两种颜色后，两个端点都空出了 $b$。

将每个左端的边按普通颜色从小到大排列，右端的边按普通颜色从大到小排列。依次处理真正要使用的每个颜色 $c$。只考虑尚未染色且允许 $c$ 的边，用延迟接受算法求一个稳定匹配。左端按偏好顺序提议，右端保留最喜欢的提议，并让被取代的左端继续提议。给匹配中的所有边染上 $c$。

一条允许 $c$ 却没有匹配的边，至少有一个端点匹配了比它更喜欢的边，否则这条边就会形成阻塞对。设该边的普通颜色为 $t$，左端比它更喜欢的边至多 $t-1$ 条，右端至多 $D-t$ 条。每错过一个可用颜色，至少消耗掉一条这样的边，而每条边只会染一次。因此它至多错过 $D-1$ 个可用颜色，最终必然成功。

本题每个二分图有 $O(n)$ 个顶点和 $O(n^2)$ 条边，颜色数为 $O(n)$。逐边增广时每条双色链长为 $O(n)$；每个实际颜色的匹配中，每个左端的每个优先级至多尝试一次。计算时间为 $O(n^3)$。颜色列表总占用 $O(n^3)$ 位，普通染色和棋盘矩阵另需 $O(n^2)$ 个整数。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
const int V=205,N=10105;
struct Edge{
    int u,v,col,ans;
    bitset<V> ok;
}e[N];
int n,k,m,lft[V][V],rgt[V][V];
int f[V],mat[V][V],g[N],h[N];
bitset<V> cols[V];

void put(int i,int col){
    auto &a=e[i];
    lft[a.u][col]=rgt[a.v][col]=i;
    a.col=col;
}

void paint(int nl,int nr,int d,int tot){
    for(int i=1;i<=m;i++){
        int u=e[i].u,v=e[i].v,a=1,b=1;
        while(lft[u][a])a++;
        while(rgt[v][b])b++;
        if(!lft[u][b]){
            put(i,b);
            continue;
        }
        vector<int> path;
        int col=b,j=lft[u][b];
        while(j){
            path.push_back(j);
            if(col==b)col=a,j=rgt[e[j].v][a];
            else col=b,j=lft[e[j].u][b];
        }
        for(int t:path){
            lft[e[t].u][e[t].col]=0;
            rgt[e[t].v][e[t].col]=0;
        }
        for(int t:path)put(t,e[t].col==a?b:a);
        put(i,b);
    }
    for(int c=1;c<=tot;c++){
        int cur[V]{},mate[V]{};
        for(int u=1;u<=nl;u++)cur[u]=1;
        for(int u=1;u<=nl;u++){
            int x=u;
            while(x && cur[x]<=d){
                int j=lft[x][cur[x]++];
                if(!j || e[j].ans || !e[j].ok[c])continue;
                int &i=mate[e[j].v];
                if(i && e[i].col>e[j].col)continue;
                int old=i;
                i=j;
                x=old?e[old].u:0;
            }
        }
        for(int v=1;v<=nr;v++)if(mate[v])e[mate[v]].ans=c;
    }
}

int main(){
    int p;
    if(scanf("%d%d%d",&p,&n,&k)!=3)return 0;
    m=n*(n+1);
    if(p==1){
        for(int i=1;i<=m;i++){
            int len;
            scanf("%d%d%d%d",&e[i].u,&e[i].v,&h[i],&len);
            while(len--){
                int t;
                scanf("%d",&t);
                e[i].ok.set(t);
            }
        }
        paint(n,n,n+1,k);
        for(int i=1;i<=m;i++)printf("%d%c",e[i].ans,i==m?'\n':' ');
    }else if(p==2){
        for(int j=1;j<=k;j++)scanf("%d",&f[j]);
        int cnt=0;
        for(int i=1;i<=n;i++){
            for(int j=1;j<=k;j++){
                int x;
                scanf("%d",&x);
                if(!x)continue;
                mat[i][j]=++cnt;
                e[cnt].u=x;
                e[cnt].v=j;
                cols[x].set(f[j]);
            }
        }
        for(int i=1;i<=m;i++)e[i].ok=~cols[e[i].u];
        paint(n,k,n+1,2*n+2);
        for(int i=1;i<=n;i++){
            for(int j=1;j<=k;j++)printf("%d%c",e[mat[i][j]].ans,j==k?'\n':' ');
        }
    }else{
        for(int i=1;i<=m;i++)scanf("%d%d",&g[i],&h[i]);
        for(int i=1;i<=2*n+2;i++){
            for(int j=1;j<=k;j++){
                int x;
                scanf("%d",&x);
                if(!x)continue;
                cols[g[x]].set(j);
                e[x].u=i;
                e[x].v=h[x];
                e[x].col=j;
            }
        }
        for(int i=1;i<=m;i++){
            e[i].ok=cols[g[i]];
            e[i].ok.reset(e[i].col);
        }
        paint(2*n+2,n+1,n,k);
        for(int i=1;i<=m;i++)printf("%d %d\n",e[i].ans,h[i]);
    }
    return 0;
}
```
