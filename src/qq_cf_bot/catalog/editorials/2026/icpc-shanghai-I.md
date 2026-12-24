# I 红蓝树

本地验证通过。3 组官方样例，对 n≤6 的 Prüfer 序列和染色枚举真实删除选择，并测试 n=5000。 [QOJ #3645020 · AC](https://qoj.ac/submission/3645020)

## 题意

统计给顶点标号并染成红蓝两色的根树，使消除蓝父红子后能剩下的最少红点恰好为 m。

## 题解

### 从子树计算最少剩余红点

设孩子子树各自完成消除后，共剩 k 个红点。若根是红色，答案为 k + 1。若根是蓝色，答案为 max(0, k − 1)。

每次消除只能匹配原树中的一个蓝祖先和一个红后代。不同孩子的子树之间无法配对，公共的蓝根至多再消去一个红点。这个下界可以达到。先自底向上完成各棵子树的操作。若仍有红点，它所在的树一定以红点为根，否则从根走到这个红点时必有一条蓝父红子的边，还能继续消除。此时公共的蓝根就能与这个红根配对。

### 计数方程

令 F(z, u) 为根也参与标号的染色根树的指数生成函数，z 记录点数，u 记录最终红点数。孩子构成无序集合，其生成函数为 E = exp F。红根使 u 的次数加一，蓝根使次数减一，但次数为零时仍应保留在零次项。记

$$q=u+u^{-1}, \qquad p=1-u^{-1}, \qquad t=z[u^0]E.$$

其中 pt 恰好修正了蓝根在零次项上的贡献。由此得到

$$F=zq\exp F+pt.$$

取首项为 z 的形式幂级数 v，使得

$$1=zq(v)\exp F(z,v).$$

将等式两边乘以 v，可写成下式，因而能按次数逐项确定 v。

$$v=z(1+v^2)\exp F(z,v).$$

对计数方程关于 u 求偏导，再代入 u = v。此时偏导数的系数为零，解得 t。记 K = F(z, v)，代回原式即可把 z 也写成 v 的函数。

$$t=\frac{v(1-v^2)}{1+v^2}, \qquad K=1+(1-1/v)t.$$

$$z=\frac{v}{1+v^2}\exp(-K).$$

### 有界宽度的系数递推

下面把 F 看作 v 和 u 的函数。记 P = (1 + v²)²，H = 1 − 4v² − v⁴。由上式可得

$$t'=\frac{H}{P}, \qquad \frac{vz'}{z}=(1-v)t'.$$

分别对 v 和 u 求偏导，消去公共因子 1 − zq exp F，得到

$$A\,vF_v-B\,F_u=C.$$

其中三个系数分别为

$$A=u(u^2-1)P+(u^2+1)v(1-v^4),$$

$$B=u(u^2+1)(u-v)H,$$

$$C=(u-1)(u^2-1)vH-(u^2+1)t(1-v)H.$$

也可以用下面的等式核对这三个系数。

$$F=pt+T\bigl(zq\exp(pt)\bigr), \qquad T(x)=x\exp T(x).$$

令

$$f_{i,j}=[v^i u^j]F.$$

在偏微分方程两侧提取下列单项式的系数。

$$v^i u^{j+1}$$

左侧来自 A 和 B 中 v 的零次项的贡献为

$$-(i+j)f_{i,j}+(i-j+2)f_{i,j-2}.$$

其余项只依赖前五行。按 i 从 1 到 n、每行按 j 从 0 到 i 的顺序递推，移项后除以 i + j 就能得到当前系数。F 的常数项为零，负下标也按零处理。程序预存 A、B 的多项式系数，并保存第 m 列供最后换元。

### 换回题目所需的系数

令

$$g(v)=\bigl((1+v^2)\exp K\bigr)^n.$$

由拉格朗日反演，

$$[z^n u^m]F=\frac{1}{n}\sum_{i=1}^n i f_{i,m}[v^{n-i}]g.$$

利用 g(0) = 1 和下式，可以在线性时间内依次求出 g 的系数。

$$vP g'=n\bigl(P-(1-v)H\bigr)g.$$

最后乘以 n! 还原指数生成函数，再除以 n，把根固定为顶点 1。

时间复杂度为 O(n²)。递推只需保留当前行和前五行，空间复杂度为 O(n)。模数为质数，所需的 1 到 2n 均可逆。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=5005,mod=998244353;
int n,m,dp[6][N],f[N],g[N],iv[N*2],t[N],rhs[N][4];
int a[6][4],b[6][5];
int p[]={1,0,2,0,1},h[]={1,0,-4,0,-1};

int norm(ll x){
    x%=mod;
    if(x<0)x+=mod;
    return x;
}

int main(){
    scanf("%d%d",&n,&m);
    iv[1]=1;
    for(int i=2;i<=2*n;++i){
        iv[i]=mod-1ll*(mod/i)*iv[mod%i]%mod;
    }
    // h=(1+v^2)^2 t'; p=(1+v^2)^2.
    for(int d=0;d<=4;++d){
        a[d][3]+=p[d];a[d][1]-=p[d];
        b[d][4]+=h[d];b[d][2]+=h[d];
        b[d+1][3]-=h[d];b[d+1][1]-=h[d];
    }
    a[1][2]=a[1][0]=1;
    a[5][2]=a[5][0]=-1;
    for(int i=1;i<=n;++i){
        t[i]=(i==1)-(i==3);
        if(i>=2)t[i]-=t[i-2];
    }
    for(int i=1;i<=n;++i){
        int x=i<=5?h[i-1]:0,y=0;
        for(int d=0;d<=4 && d<=i;++d){
            y+=h[d]*t[i-d];
            if(i>d)y-=h[d]*t[i-d-1];
        }
        rhs[i][1]=-x;
        rhs[i][2]=-x-y;
        rhs[i][3]=x;
    }
    for(int i=1;i<=n;++i){
        int *row=dp[i%6];
        for(int j=0;j<=i;++j){
            ll z=j>=2?(ll)(i-j+2)*row[j-2]:0;
            for(int d=1;d<=5 && d<i;++d){
                int *old=dp[(i-d)%6];
                for(int k=-1;k<=2;++k){
                    int c=j-k;
                    if(c<0 || c>i-d)continue;
                    int v=a[d][k+1]*(i-d)-b[d][k+2]*c;
                    z+=(ll)v*old[c];
                }
            }
            if(j<=2)z-=rhs[i][j+1];
            row[j]=(ll)norm(z)*iv[i+j]%mod;
        }
        if(i>=m)f[i]=row[m];
    }
    // g=((1+v^2)exp(K))^n.  v*p*g'=n*(p-(1-v)*h)*g.
    g[0]=1;
    for(int i=1;i<=n;++i){
        ll z=0;
        for(int d=1;d<=5 && d<=i;++d){
            int x=d<=4?p[d]:0,y=d<=4?h[d]:0;
            z+=(ll)(n*(x-y+h[d-1])-x*(i-d))*g[i-d];
        }
        g[i]=(ll)norm(z)*iv[i]%mod;
    }
    ll ans=0;
    for(int i=1;i<=n;++i){
        ans=(ans+(ll)i*f[i]%mod*g[n-i])%mod;
    }
    ans=ans*iv[n]%mod;
    for(int i=2;i<n;++i){
        ans=ans*i%mod;
    }
    printf("%lld\n",ans);
    return 0;
}
```
