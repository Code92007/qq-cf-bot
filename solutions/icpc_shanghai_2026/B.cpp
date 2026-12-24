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
