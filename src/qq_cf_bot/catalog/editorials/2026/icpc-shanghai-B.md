# B 二进制串拼接

本地验证通过。14250 次排名查询与显式拼接全排序对拍。 [QOJ #3645062 · AC](https://qoj.ac/submission/3645062)

## 题意

有序选择两个二进制串并拼接，按数值求全部拼接结果的第 k 大，重复结果计入排名。

## 题解

用 $d_i$ 表示串 $i$ 删除前导零后的长度，全零串的长度记为 0。非零左串与右串拼接时，结果的有效位数为 $d_i+|s_j|$。全零左串拼接后，结果的有效位数则为 $d_j$。位数较大的非负二进制数一定较大。

统计原长度与有效长度的频数、后缀和。给定位数 $t$，枚举每个出现过的正有效长度 $d$，用该长度的左串数乘以原长至少为 $t-d$ 的右串数，最后加上全零左串与有效长度至少为 $t$ 的右串配对数。这就得到了位数至少是 $t$ 的结果个数。二分找到计数至少为 $k$ 的最大 $t$，记为 $L$。如果 $L=0$，直接输出 0；否则从 $k$ 中减去有效位数超过 $L$ 的结果个数。

在固定位数内，按字典序决定答案的每一位。按左串有效长度 $d$ 建组，组内记录左串候选及原长为 $L-d$ 的右串候选。全零左串单独建组，右串此时使用去掉前导零的表示。一个组中的合法配对恰是两个候选集的笛卡尔积。确定下一位时，若仍在左串内，将左候选按该位的 0、1 分区，1 区大小乘右候选数就是本组贡献；若已读到右串，就交换两边的角色。把各组贡献相加，根据当前排名决定保留 1 区还是 0 区。选择 0 时扣去 1 区总数。重复直到写完 $L$ 位。

设总输入串长为 $S$。过滤过程中，一个串作为左串至多扫描其有效长度次，作为右串至多扫描其原长次，全零左串的特殊组额外再扫描一次右串。每个非空组起初都有一个长 $d$ 的左部和一个长 $L-d$ 的右部；不同组的代表左部长度各异，代表右部长度也各异，因此遍历所有组的额外开销也是 $O(S)$。二分计数为 $O(n\log S)$，总时间 $O(S+n\log S)$，空间 $O(S+n)$。配对数和排名需用 64 位整数。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=5e6+5;
char s[N];

struct Str{
    int p,len,d;
};

struct Group{
    int d,z,cut;
    vector<int> a,b;
};

void sol(){
    int n;
    ll k;
    scanf("%d%lld",&n,&k);
    vector<Str> v(n);
    int pos=0,m=0,z=0;
    for(auto &x:v){
        scanf("%s",s+pos);
        x.p=pos;
        x.len=strlen(s+pos);
        x.d=x.len;
        while(x.d && s[pos+x.len-x.d]=='0')x.d--;
        pos+=x.len;
        m=max(m,x.len);
        if(!x.d)z++;
    }
    vector<int> a(m+2),b(m+2),val;
    for(auto x:v){
        if(x.d && !a[x.d])val.push_back(x.d);
        a[x.d]++;
        b[x.len]++;
    }
    vector<int> suf=a;
    for(int i=m;i>=0;i--)suf[i]+=suf[i+1],b[i]+=b[i+1];
    auto count=[&](int len){
        ll ans=1ll*z*suf[min(m+1,len)];
        for(int d:val)ans+=1ll*a[d]*b[clamp(len-d,0,m+1)];
        return ans;
    };
    int l=1,r=2*m,len=0;
    while(l<=r){
        int mid=(l+r)/2;
        if(count(mid)>=k)len=mid,l=mid+1;
        else r=mid-1;
    }
    if(!len){
        puts("0");
        return;
    }
    k-=count(len+1);
    vector<Group> g;
    vector<int> id(m+1,-1);
    for(int d:val){
        int j=len-d;
        if(j<1 || j>m || b[j]==b[j+1])continue;
        id[d]=g.size();
        g.push_back({d,0,0,{},{}});
    }
    if(z && len<=m && a[len]){
        id[0]=g.size();
        g.push_back({0,z,0,{},{}});
    }
    for(int i=0;i<n;i++){
        int d=v[i].d,j=len-v[i].len;
        if(d && id[d]>=0)g[id[d]].a.push_back(v[i].p+v[i].len-d);
        if(j>0 && j<=m && id[j]>=0)g[id[j]].b.push_back(v[i].p);
        if(id[0]>=0 && d==len)g[id[0]].b.push_back(v[i].p+v[i].len-d);
    }
    string ans;
    for(int p=0;p<len;p++){
        ll ones=0;
        for(auto &t:g){
            bool left=p<t.d;
            auto &w=left?t.a:t.b;
            int j=left?p:p-t.d;
            auto it=partition(w.begin(),w.end(),[&](int x){return s[x+j]=='1';});
            t.cut=it-w.begin();
            int mult=left?(int)t.b.size():(t.d?(int)t.a.size():t.z);
            ones+=1ll*t.cut*mult;
        }
        bool one=k<=ones;
        if(!one)k-=ones;
        ans+=one?'1':'0';
        for(auto &t:g){
            auto &w=p<t.d?t.a:t.b;
            if(one)w.resize(t.cut);
            else w.erase(w.begin(),w.begin()+t.cut);
        }
    }
    puts(ans.c_str());
}

int main(){
    int t;
    scanf("%d",&t);
    while(t--)sol();
    return 0;
}
```
