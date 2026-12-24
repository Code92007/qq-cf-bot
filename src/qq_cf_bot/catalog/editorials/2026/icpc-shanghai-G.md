# G 随从对决

本地验证通过。两组样例合计 5 个实例，另有 4865 次最多 10 个随从的真实决斗递归对拍。 [QOJ #3645040 · AC](https://qoj.ac/submission/3645040)

## 题意

多个随从两两决斗，同时攻击并按伤害移除死亡者，幸存者恢复生命。求可以达到的最小存活总代价。

## 题解

若 $a_j\ge h_i$ 且 $h_j>a_i$，则 $j$ 能单方面击杀 $i$。把没有这种对手的点称为关键点。扫描询问阈值 $a_i$，维护所有 $h_j>a_i$ 的攻击力最大值，就能判定所有关键点。

**把死亡次序化成匹配**

关键点只能通过同归于尽而死，所以实际决斗中死去的关键点都被某个双杀匹配覆盖。反过来，指定任何双杀匹配，保留其端点，把其余非关键点按 $a_i+h_i$ 从小到大依次单杀。每个此时需要删除的点均有单杀它的对手，且对手的攻击力加生命值严格更大，所以仍然存活。最后执行指定的匹配。答案等于关键点总权减去双杀匹配能覆盖的最大关键点权值。

对关键点 $i$ 和任意其他点 $j$，只要 $a_j\ge h_i$ 就能双杀，否则 $j$ 能单杀 $i$，与关键性矛盾。非关键点权值设为零，它们之间的配对边可以任意补充，最后把补出的零权配对从匹配中去掉即可。

**构造阈值图**

把关键点的不同生命值从小到大编号。对关键点 $i$，令 $y_i$ 为其生命值编号，$x_i$ 为不超过其攻击力的生命值种数，赋分 $s_i=x_i-y_i$。两个关键点 $i,j$ 之间，$x_i\ge y_j$ 和 $x_j\ge y_i$ 必然同时成立或同时不成立。故能双杀恰好等价于 $s_i+s_j\ge0$。

按关键点生命值从小到大排列时，它们能被击杀的对手集合依次缩小。把每个点自身也按 $a_i\ge h_i$ 计入这个集合，得到同样的嵌套关系。由刚才的对称性，$x_i$ 随生命值单调不增。因而同生命值关键点得分相同，不同生命值对应的得分严格递减。

对非关键点 $j$，找生命值不超过 $a_j$ 的最后一个等级，设该等级的得分为 $s$，令 $s_j=-s$。若不存在这个等级，取 $s_j$ 严格小于最大关键点得分的相反数。如此，$j$ 在关键点中的邻居正好满足 $s_i+s_j\ge0$。这就把问题化成在阈值图上选最大权值的可完全配对点集。

**单位任务与截止时间**

按 $|s|$ 降序扫描，绝对值相同时先处理非负点。每个被选负点必须和一个在它之前出现的非负点配对。只要每个前缀的被选负点数不超过被选非负点数，就能逐个配对。剩下的非负点两两可配，只需保证剩下的个数为偶数。

先假设选入全部 $k$ 个非负点，权值和为 $B$。扫描到一个负点时选它会多得 $w_i$，同时消耗一个容量；扫描到一个非负点时，舍去它会损失 $w_i$，也消耗一个容量。把这两个操作分别视作收益为 $w_i$ 和 $-w_i$ 的单位任务，它们的截止时间均为扫描到当前位置时的非负点总数。一个任务集合可放进互不相同的、不超过各自截止时间的时刻，当且仅当所有扫描前缀的消费都不超过容量。选任务总数与 $k$ 同奇偶，就可完成最后的配对。

单位截止任务的可行集合构成拟阵：可把任务匹配到它之前的任一容量时刻，两个匹配取对称差即可得到增广路。按收益降序考虑任务，放到最靠后的可用时刻，能放就选。最晚位置给较紧的截止时间留下所有可能的空间。拟阵贪心的前 $j$ 个成功任务是所有大小为 $j$ 的可行集合中收益最大的，即使后期的任务收益为负仍成立。对所有满足奇偶性的 $j$ 取最大的 $B+$ 收益，最后从关键点总权中减去它。

排序和查找的总复杂度 $O(n\log n)$，用并查集维护每个截止时间之前的最后一个空位置。空间复杂度 $O(n)$。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int N=1e6+5;
int n,a[N],h[N],w[N],id[N],ord[N],lev[N],s[N],fa[N];
bool core[N];
P job[N];

int find(int x){
    int r=x;
    while(r!=fa[r]){
        r=fa[r];
    }
    while(x!=r){
        int y=fa[x];
        fa[x]=r;
        x=y;
    }
    return r;
}

void sol(){
    scanf("%d",&n);
    for(int i=1;i<=n;++i){
        scanf("%d%d%d",&a[i],&h[i],&w[i]);
        id[i]=ord[i]=i;
    }
    sort(id+1,id+n+1,[&](int i,int j){return h[i]>h[j];});
    sort(ord+1,ord+n+1,[&](int i,int j){return a[i]>a[j];});
    int p=1,mx=-1,m=0;
    ll sum=0;
    for(int j=1;j<=n;++j){
        int i=ord[j];
        while(p<=n && h[id[p]]>a[i]){
            mx=max(mx,a[id[p]]);
            ++p;
        }
        core[i]=mx<h[i];
        if(core[i]){
            lev[m++]=h[i];
            sum+=w[i];
        }
    }
    sort(lev,lev+m);
    m=unique(lev,lev+m)-lev;
    for(int i=1;i<=n;++i){
        if(!core[i])continue;
        int y=upper_bound(lev,lev+m,h[i])-lev;
        int x=upper_bound(lev,lev+m,a[i])-lev;
        s[i]=x-y;
        id[y]=s[i];
    }
    for(int i=1;i<=n;++i){
        if(core[i])continue;
        int x=upper_bound(lev,lev+m,a[i])-lev;
        s[i]=x?-id[x]:-id[1]-1;
        w[i]=0;
    }
    for(int i=1;i<=n;++i){
        ord[i]=i;
    }
    sort(ord+1,ord+n+1,[&](int i,int j){
        if(abs(s[i])!=abs(s[j]))return abs(s[i])>abs(s[j]);
        return s[i]>s[j];
    });
    int k=0;
    ll base=0;
    for(int j=1;j<=n;++j){
        int i=ord[j];
        if(s[i]>=0){
            ++k;
            base+=w[i];
            job[j]={-w[i],k};
        }
        else job[j]={w[i],k};
    }
    sort(job+1,job+n+1,greater<P>());
    for(int j=0;j<=k;++j){
        fa[j]=j;
    }
    ll best=0,val=base;
    if(!(k&1))best=val;
    int used=0;
    for(int j=1;j<=n;++j){
        int slot=find(job[j].second);
        if(!slot)continue;
        fa[slot]=find(slot-1);
        val+=job[j].first;
        ++used;
        if((used&1)==(k&1))best=max(best,val);
    }
    printf("%lld\n",sum-best);
}

int main(){
    int T;
    scanf("%d",&T);
    while(T--){
        sol();
    }
    return 0;
}
```
