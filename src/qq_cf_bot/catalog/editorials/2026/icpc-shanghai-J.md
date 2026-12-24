# J 寻找隐藏顶点

本地验证通过。43 次真实子进程交互检查，包含 20 万点长链和大网格。 [QOJ #3645005 · AC](https://qoj.ac/submission/3645005)

## 题意

通过不超过两次交互，在给定的网格子图内定位两个隐藏顶点，同时满足询问大小及独立集限制。

## 题解

把每个格点映射到两个坐标 $u=x+y$、$v=x-y$。沿图上一条边移动时，两个坐标都恰好变化 1。两坐标的奇偶性相同，固定奇偶性的一批顶点构成独立集。

选取同奇偶的余数 $r,s$，第一次询问所有满足 $u\equiv r\pmod {90}$ 或 $v\equiv s\pmod {90}$ 的顶点。枚举余数对，最小化两条条件各自覆盖的顶点数之和。均匀选一对同奇偶余数时，每个顶点被每条条件分别计入的概率都是 $1/90$，故最小和不超过 $2n/90<4500$。

删去第一次所选顶点的关联边后，其余每个连通分量都落在相邻两条横界与相邻两条纵界之间。在每维的 89 个严格内部坐标中，与 $r$ 同奇偶的只有 44 个。坐标映射是单射，因此一个分量中至多有 $44^2$ 个该颜色的顶点。询问回复让我们知道哪些分量含有隐藏顶点，这样的分量至多两个。第二次询问它们中所有与 $r$ 同奇偶、且尚未询问的顶点，询问大小至多 $2\cdot 44^2=3872$。累计选中的顶点仍是独立集。

在每个含隐藏顶点的分量中，每条尚存的边必有一个端点在第二次被选中；第一次选中的顶点已经孤立。两个隐藏顶点现在都是孤立点，第二次回复中恰有两个正值，输出它们的编号。时间 $O(n+m+90^2)$，空间 $O(n)$。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
const int N=2e5+5,B=90;
int n,m,x[N],y[N],a[B],b[B],c[N];
bool used[N];

void ask(vector<int> &v){
    printf("? %d",(int)v.size());
    for(int i:v)printf(" %d",i);
    puts("");
    fflush(stdout);
    for(int i=1;i<=n;i++)if(scanf("%d",&c[i])!=1)exit(0);
}

int main(){
    if(scanf("%d%d",&n,&m)!=2)return 0;
    for(int i=1;i<=n;i++){
        int u,v;
        scanf("%d%d",&u,&v);
        x[i]=((u+v)%B+B)%B;
        y[i]=((u-v)%B+B)%B;
        a[x[i]]++;
        b[y[i]]++;
    }
    for(int i=1,u,v;i<=m;i++)scanf("%d%d",&u,&v);
    int r=0,s=0;
    for(int i=0;i<B;i++){
        for(int j=i%2;j<B;j+=2){
            if(a[i]+b[j]<a[r]+b[s])r=i,s=j;
        }
    }
    vector<int> q;
    for(int i=1;i<=n;i++){
        if(x[i]==r || y[i]==s){
            used[i]=true;
            q.push_back(i);
        }
    }
    ask(q);
    q.clear();
    for(int i=1;i<=n;i++){
        if(!used[i] && c[i] && x[i]%2==r%2)q.push_back(i);
    }
    ask(q);
    printf("!");
    for(int i=1;i<=n;i++)if(c[i])printf(" %d",i);
    puts("");
    fflush(stdout);
    return 0;
}
```
