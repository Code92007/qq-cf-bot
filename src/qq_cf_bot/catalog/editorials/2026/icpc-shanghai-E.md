# E · 为什么会变成这样呢？

本地验证通过。3 组样例，1252 个枚举全部划分的对照实例，以及 20 万字符压力输入。 [QOJ #3645080 · AC](https://qoj.ac/submission/3645080)

## 题意

反复删去字符串中相邻的相同字母。把原串分成若干非空连续段，使任意重排这些段都得到相同的消去结果，求最长段长度的最小值。

## 题解

**把消去看成树上的行走。** 所有消去后的串作为节点。给一个节点末尾追加一种字母，得到沿这种颜色的边走一步的结果。若与末尾相同就返回父亲，否则进入一个孩子。根是空串。每个字母走两次回到原地，因此任何串的逆元都是把它倒过来；串的乘法就是拼接再消去。

任意重排结果相同，等价于各段的消去结果两两可交换。必要性来自把任意两段排到最前面并交换，再从右侧消去其他段。充分性来自相邻交换可以生成任何排列。

**如何识别可交换的元素？** 给非空消去串 $w$ 同时剥去首尾的相同字母，得到唯一分解 $w=xux^{-1}$，其中 $u$ 长为 $1$ 或首尾不同。将 $u$ 写成最短循环节的幂 $v^k$，要求 $|v|$ 整除 $|u|$。分组键取 $(x,\{v,v^{-1}\})$。同组元素都是 $xvx^{-1}$ 的整数次幂，因此两两可交换。

反过来，群元素用**左乘**作用于上述树。左乘保持边的颜色，固定某个节点的左乘只有恒等变换。若 $u$ 只有一个字母，$w$ 交换连接 $x$ 与 $xu$ 的边的两端，固定的唯一几何点是该边的中点。与它可交换的元素必须保持这条边，固定端点时只能为恒等，互换端点时只能等于 $w$。

若 $u$ 首尾不同，反复拼接 $u$ 或 $u^{-1}$ 均不会在接缝处消去。把节点 $xu^j$ 与 $xu^{j+1}$ 依次用最短路径相连（$j$ 遍历整数），得到一条双向无限直线。$w$ 沿它平移 $|u|$ 步。线上点到其像的距离是 $|u|$，线外点的距离要再加上它到直线距离的两倍，因此任何与 $w$ 可交换的元素必须保持此线。它还必须保持方向，否则会把 $w$ 的平移方向颠倒。直线上的边色由 $u$ 无限重复，保持边色的平移量必为最短循环节长度 $|v|$ 的整数倍。$xvx^{-1}$ 正好实现平移一个循环节，再利用固定节点的左乘只有恒等，便得到了全部可交换的元素。它们的非单位元素剥首尾时具有相同的 $x$，循环节等于 $v$ 或 $v^{-1}$。

**从段转为切点。** 记前 $i$ 个字母的消去结果为 $h_i$。两切点间的段对应 $h_i^{-1}h_j$。因此合法划分等价于选一个上述分组，让所有切点落在单位元或该组里。若所有段都是单位元，也包括在这一规则内。$h_n$ 非空时仅允许选其所在组。组固定后，加入全部可用切点总能让最长段尽量短。

预先把 $0,n$ 以及所有 $h_i$ 为空的位置加入有序集合，同时以可重集合维护相邻切点间距。逐组临时加入该组其余内部切点，读取最大间距作为答案候选，然后撤销本组的加入。每个位置只增删常数次。

**如何快速构造分组键？** 左到右模拟消去栈，在一棵前缀树上记录每个 $h_i$ 的节点。访问一个新节点时，当前栈保存了从根到该节点的全路径。预处理在任意节点结束、长度为 $2^j$ 的祖先路径串及其逆串的精确编号。同一层的编号由上层两半的编号对决定，将正向、反向的所有有序对一起做两趟计数排序并离散化，完全相同的串共享编号。任意等长子串只需比较覆盖两端的两个等长二次幂块，因此可以在 $O(1)$ 内判断相等。

从大到小枚举块长，跳过相等的前缀与反向后缀，同时保留非空核心。设剩下核心长为 $m$，从候选周期 $d=m$ 开始，枚举 $m$ 的每个不同质因子 $p$。若 $p\mid d$ 且核心向后平移 $d/p$ 的重叠部分完全相等，就将 $d$ 除以 $p$，直到不能再除。整除 $m$ 的可行周期正是最小循环节长度的倍数，所以这样得到的 $d$ 就是所求周期。最终用 $x$ 对应的树节点、$d$ 和循环节正反两个表示中字典序较小的编号对作为键。

每个树节点只需分类一次。倍增、质因子筛、分组及切点维护共用 $O(n\log n)$ 时间和 $O(n\log n)$ 空间。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef pair<int,int> P;
const int N=2e5+5,K=18;
int n,tot,dep[N],ch[N][3],pos[N],path[N],kind[N],spf[N];
int up[K][N],f[K][N],g[K][N],cnt[2*N];
char s[N];
struct Item{
    int x,y,id;
};

void ranks(){
    int mx=3;
    for(int k=1;(1<<k)<=n;k++){
        vector<Item> a;
        for(int v=1;v<=tot;v++){
            int u=up[k-1][v];
            up[k][v]=up[k-1][u];
            if(dep[v]<(1<<k)) continue;
            a.push_back({f[k-1][u],f[k-1][v],v});
            a.push_back({g[k-1][v],g[k-1][u],-v});
        }
        if(a.empty()) break;
        vector<Item> b(a.size());
        for(int pass=0;pass<2;pass++){
            fill(cnt,cnt+mx+1,0);
            for(auto t:a) cnt[pass?t.x:t.y]++;
            for(int i=1;i<=mx;i++) cnt[i]+=cnt[i-1];
            for(int i=(int)a.size()-1;i>=0;i--){
                Item t=a[i];
                b[--cnt[pass?t.x:t.y]]=t;
            }
            a.swap(b);
        }
        P last(-1,-1);
        mx=0;
        for(auto t:a){
            P key(t.x,t.y);
            if(key!=last) ++mx;
            if(t.id>0) f[k][t.id]=mx;
            else g[k][-t.id]=mx;
            last=key;
        }
    }
}

bool equalpart(int a,int b,int len){
    int k=31-__builtin_clz(len),z=1<<k;
    return f[k][path[a+z]]==f[k][path[b+z]] && f[k][path[a+len]]==f[k][path[b+len]];
}

map<array<int,4>,int> ids;
int label(int m){
    int l=0;
    for(int k=K-1;k>=0;k--){
        int z=1<<k;
        if(2*(l+z)<m && f[k][path[l+z]]==g[k][path[m-l]]) l+=z;
    }
    int len=m-2*l,d=len;
    for(int x=len;x>1;){
        int p=spf[x];
        while(x%p==0) x/=p;
        while(d%p==0 && equalpart(l,l+d/p,len-d/p)) d/=p;
    }
    int k=31-__builtin_clz(d),z=1<<k;
    P a(f[k][path[l+z]],f[k][path[l+d]]);
    P b(g[k][path[l+d]],g[k][path[l+z]]);
    a=min(a,b);
    array<int,4> key={path[l],d,a.first,a.second};
    return ids.emplace(key,ids.size()+1).first->second;
}

set<int> cuts;
multiset<int> gaps;

void insertcut(int i){
    auto it=cuts.lower_bound(i);
    int r=*it,l=*prev(it);
    gaps.erase(gaps.find(r-l));
    gaps.insert(i-l);
    gaps.insert(r-i);
    cuts.insert(it,i);
}

void erasecut(int i){
    auto it=cuts.find(i);
    int l=*prev(it),r=*next(it);
    gaps.erase(gaps.find(i-l));
    gaps.erase(gaps.find(r-i));
    gaps.insert(r-l);
    cuts.erase(it);
}

int main(){
    scanf("%d%s",&n,s+1);
    for(int i=1;i<=n;i++){
        int c=s[i]=='R'?0:(s[i]=='G'?1:2),v=pos[i-1];
        if(v && f[0][v]==c+1) pos[i]=up[0][v];
        else{
            if(!ch[v][c]){
                int u=ch[v][c]=++tot;
                up[0][u]=v; dep[u]=dep[v]+1;
                f[0][u]=g[0][u]=c+1;
            }
            pos[i]=ch[v][c];
        }
    }
    ranks();
    for(int i=2;i<=n;i++){
        if(spf[i]) continue;
        for(int j=i;j<=n;j+=i){
            if(!spf[j]) spf[j]=i;
        }
    }
    for(int i=1;i<=n;i++){
        int v=pos[i];
        path[dep[v]]=v;
        if(v && !kind[v]) kind[v]=label(dep[v]);
    }
    vector<vector<int>> groups(ids.size()+1);
    cuts.insert(0);cuts.insert(n);gaps.insert(n);
    for(int i=1;i<n;i++){
        if(pos[i]) groups[kind[pos[i]]].push_back(i);
        else insertcut(i);
    }
    int ans=n,last=kind[pos[n]];
    for(int j=1;j<(int)groups.size();j++){
        if(last && j!=last) continue;
        for(int i:groups[j]) insertcut(i);
        ans=min(ans,*gaps.rbegin());
        for(int i:groups[j]) erasecut(i);
    }
    printf("%d\n",ans);
    return 0;
}
```
