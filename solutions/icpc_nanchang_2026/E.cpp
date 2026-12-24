#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<ll,int> P;
const int N=2e5+10,M=N/64+3,INF=0x3f3f3f3f;
int n,d,st[N],best;
ll s[N],a[N],ans[N];
ull cur[M],tmp[M];

struct Event{
    int x,r;
};
vector<Event> ev[2][N];
vector<P> key;

struct Block{
    int val[64],id[64],cnt;
    ull mask[64],pre[64];
    bool dirty;

    void build(){
        pair<int,int> p[64];
        for(int i=0;i<64;++i){
            p[i]={val[i],i};
        }
        sort(p,p+64);
        cnt=0;
        ull u=0;
        for(auto &[v,i]:p){
            if(!cnt || id[cnt-1]!=v){
                id[cnt]=v;
                mask[cnt++]=0;
            }
            u|=1ull<<i;
            mask[cnt-1]|=1ull<<i;
            pre[cnt-1]=u;
        }
        dirty=false;
    }

    int get(ull x){
        if(x&mask[0])return 0;
        int l=1,r=cnt-1,res=r;
        while(l<=r){
            int mid=(l+r)/2;
            if(x&pre[mid])res=mid,r=mid-1;
            else l=mid+1;
        }
        return res;
    }
};

struct Side{
    Block b[M];
    int win[M];
    ull take[M];

    void init(int op){
        for(int i=0;i<=n/64;++i){
            fill(b[i].val,b[i].val+64,INF);
            b[i].dirty=true;
        }
        int top=0;
        for(int i=0;i<=n;++i){
            while(top && a[st[top]]>=a[i]){
                int z=st[top--];
                if(!top)continue;
                int l=st[top];
                key.push_back({a[z]-a[l],l-z});
                ev[op][i-l].push_back({op?n-l:l,(int)key.size()-1});
            }
            st[++top]=i;
        }
        while(top>1){
            int z=st[top--],l=st[top];
            key.push_back({a[z]-a[l],l-z});
            ev[op][n+1-l].push_back({op?n-l:l,(int)key.size()-1});
        }
    }

    void update(int op,int k){
        for(auto &[x,r]:ev[op][k]){
            b[x/64].val[x%64]=r;
            b[x/64].dirty=true;
        }
        ev[op][k].clear();
    }

    void query(int i,ull x){
        if(!x){
            win[i]=INF;
            return;
        }
        Block &t=b[i];
        if(t.dirty)t.build();
        int j=t.get(x);
        win[i]=t.id[j];
        best=min(best,win[i]);
        take[i]=t.mask[j]&x;
    }

    void move(int l,int r,int k){
        int w=k/64,h=k%64;
        for(int i=l;i<=r;++i){
            if(win[i]!=best)continue;
            ull x=take[i];
            if(k>=0){
                tmp[i+w]|=x<<h;
                if(h)tmp[i+w+1]|=x>>(64-h);
            }
            else{
                tmp[i+w]|=x>>(-h);
                if(h && i+w>0)tmp[i+w-1]|=x<<(64+h);
            }
        }
    }
} L,R;

int rk[2*N],ord[2*N];
void sol(){
    scanf("%d",&n);
    ll mn=0,mx=LLONG_MIN;
    int l=0;
    d=n;
    vector<int> start;
    for(int i=1;i<=n;++i){
        scanf("%lld",&s[i]);
        s[i]+=s[i-1];
        ll v=s[i]-mn;
        if(v>mx || (v==mx && i-l<d)){
            mx=v;
            d=i-l;
            start.clear();
        }
        if(v==mx && i-l==d)start.push_back(l);
        if(s[i]<=mn)mn=s[i],l=i;
    }
    for(int i=n;i>=d;--i){
        ans[i]=mx;
    }
    if(d>1){
        key.clear();
        for(int i=0;i<=n;++i){
            a[i]=s[i];
        }
        L.init(0);
        for(int i=0;i<=n;++i){
            a[i]=-s[n-i];
        }
        R.init(1);
        int m=key.size();
        iota(ord,ord+m,0);
        sort(ord,ord+m,[&](int x,int y){
            return key[x]<key[y];
        });
        for(int i=0;i<m;++i){
            if(i && key[ord[i]]==key[ord[i-1]])rk[ord[i]]=rk[ord[i-1]];
            else rk[ord[i]]=i;
        }
        for(int i=0;i<=n+1;++i){
            for(int op=0;op<2;++op){
                for(auto &e:ev[op][i]){
                    e.r=rk[e.r];
                }
            }
        }
        fill(cur,cur+n/64+2,0);
        for(int &x:start){
            cur[x/64]|=1ull<<(x%64);
        }
        int last=n+2;
        while(d>1){
            while(last>d){
                --last;
                L.update(0,last);
                R.update(1,last);
            }
            best=INF;
            int r=(n-d)/64,w=d/64,h=d%64;
            for(int i=0;i<=r;++i){
                L.query(i,cur[i]);
            }
            for(int i=w;i<=n/64;++i){
                ull x=cur[i-w]<<h;
                if(h && i>w)x|=cur[i-w-1]>>(64-h);
                R.query(i,x);
            }
            auto [v,neg]=key[ord[best]];
            fill(tmp,tmp+(n-d-neg)/64+2,0);
            L.move(0,r,-neg);
            R.move(w,n/64,-d);
            mx-=v;
            for(int i=0;i<-neg;++i){
                ans[--d]=mx;
            }
            copy(tmp,tmp+(n-d)/64+2,cur);
        }
        for(int i=1;i<last;++i){
            ev[0][i].clear();
            ev[1][i].clear();
        }
    }
    for(int i=n-1;i>=0;--i){
        printf("%lld%c",ans[i],i?' ':'\n');
    }
}

int main(){
    int T;
    scanf("%d",&T);
    while(T--){
        sol();
    }
    return 0;
}
