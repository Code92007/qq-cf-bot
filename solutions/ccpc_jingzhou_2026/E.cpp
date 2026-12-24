#include<bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;
const int W=32,V=63;

struct Flow {
    int n,m,k,tot,words;
    const vector<int> &h;
    vector<int> a,load,done,base;
    vector<array<ull,W>> use;
    vector<array<ull,V>> occ;
    vector<unsigned short> nxt;

    Flow(const vector<int> &a,const vector<int> &h,int k)
        : n((int)a.size()),m((int)h.size()-1),k(k),tot(n+m),words((tot+63)>>6),
          h(h),a(a),load(m+1),done(tot),base(tot),use(tot),occ(m+1),nxt(n*m) {
        int p=0;
        for(int i=0;i<tot;++i) {
            base[i]=p;
            p+=max(0,end(i)-beg(i)+1);
        }
        this->a.insert(this->a.end(),h.begin(),h.end()-1);
    }

    int beg(int i) const {
        return max(1,i-n+1);
    }

    int end(int i) const {
        return min(i,m);
    }

    bool used(int i,int d) const {
        return use[i][d>>6]>>(d&63)&1;
    }

    void flip(int i,int d) {
        int w=used(i,d)?-1:1;
        use[i][d>>6]^=1ull<<(d&63);
        occ[d][i>>6]^=1ull<<(i&63);
        done[i]+=w;
        load[d]+=w;
    }

    void build(int i) {
        int b=beg(i),e=end(i),r=e,sum=0;
        for(int d=e;d>=b;--d) {
            if(d<e && sum==h[d]) {
                r=d;
            }
            nxt[base[i]+d-b]=(unsigned short)r;
            sum+=used(i,d);
        }
    }

    void init() {
        vector<int> due(h[0]+1,m),a0=a,q;
        for(int d=1;d<=m;++d) {
            if(h[d]<h[d-1]) {
                due[h[d-1]]=d;
            }
        }
        for(int d=1;d<=m;++d) {
            q.clear();
            for(int i=d;i<n+d;++i) {
                if(a0[i]) {
                    q.push_back(i);
                }
            }
            auto key=[&](int i) {
                return make_tuple(min(end(i)-a0[i]+1,due[a0[i]]),-a0[i],i);
            };
            int c=min(k,(int)q.size());
            if(c<(int)q.size()) {
                nth_element(q.begin(),q.begin()+c,q.end(),[&](int i,int j) {
                    return key(i)<key(j);
                });
            }
            for(int j=0;j<c;++j) {
                int i=q[j];
                flip(i,d);
                --a0[i];
            }
            for(int i=d;i<n+d;++i) {
                a0[i]=min(a0[i],h[d]);
            }
        }
        for(int i=0;i<tot;++i) {
            if(a[i]) {
                build(i);
            }
        }
    }

    bool augment() {
        ull rem[W],free[W];
        memset(rem,0,sizeof rem);
        memset(free,0,sizeof free);
        vector<int> right(tot),row(m+1),pre(m+1),q;
        for(int d=1;d<=m;++d) {
            int w=d>>6;
            ull S=1ull<<(d&63);
            rem[w]|=S;
            if(load[d]<k) {
                free[w]|=S;
            }
        }
        for(int i=0;i<tot;++i) {
            right[i]=beg(i)-1;
        }
        int f=0;
        auto add=[&](int i,int d,int p) {
            int l=right[i]+1,r=nxt[base[i]+d-beg(i)];
            if(l>r) {
                return;
            }
            right[i]=r;
            for(int w=l>>6;w<=r>>6;++w) {
                ull S=rem[w]&~use[i][w];
                if(w==(l>>6)) {
                    S&=~0ull<<(l&63);
                }
                if(w==(r>>6)) {
                    S&=~0ull>>(63-(r&63));
                }
                if(S&free[w]) {
                    f=w*64+__builtin_ctzll(S&free[w]);
                    row[f]=i;
                    pre[f]=p;
                    return;
                }
                rem[w]^=S;
                while(S) {
                    int t=w*64+__builtin_ctzll(S);
                    S&=S-1;
                    row[t]=i;
                    pre[t]=p;
                    q.push_back(t);
                }
            }
        };
        for(int i=0;i<tot && !f;++i) {
            if(done[i]<a[i]) {
                add(i,beg(i),0);
            }
        }
        for(int j=0;j<(int)q.size() && !f;++j) {
            int d=q[j];
            for(int w=0;w<words && !f;++w) {
                ull S=occ[d][w];
                while(S && !f) {
                    int i=w*64+__builtin_ctzll(S);
                    S&=S-1;
                    add(i,d,d);
                }
            }
        }
        if(!f) {
            return false;
        }
        vector<int> ids;
        vector<bool> vis(tot);
        for(int d=f;d;d=pre[d]) {
            int i=row[d];
            flip(i,d);
            if(pre[d]) {
                flip(i,pre[d]);
            }
            if(!vis[i]) {
                vis[i]=true;
                ids.push_back(i);
            }
        }
        for(int i:ids) {
            build(i);
        }
        return true;
    }

    bool solve() {
        int sum=accumulate(a.begin(),a.end(),0);
        if(sum>k*m) {
            return false;
        }
        init();
        int rem=sum-accumulate(done.begin(),done.end(),0);
        while(rem>0) {
            if(!augment()) {
                return false;
            }
            --rem;
        }
        return true;
    }
};

const int N=2005;
int a[N],h[N],low[N],diff[N],n,m,k;

bool check(int t,int cap) {
    fill(diff,diff+t+2,0);
    auto add=[&](int v,int b,int e) {
        int w=v-min(cap,max(0,e-t));
        if(w>0) {
            ++diff[b];
            --diff[min(t+1,b+w)];
        }
    };
    for(int i=1;i<n;++i) {
        add(a[i],1,i);
    }
    for(int b=1;b<=t;++b) {
        add(h[b-1],b,b+n-1);
    }
    for(int i=1;i<=t;++i) {
        diff[i]+=diff[i-1];
    }
    for(int l=t,sum=0;l>=1;--l) {
        sum+=diff[l];
        if(sum>k*(t-l+1))return false;
    }
    return true;
}

bool certify(int t) {
    vector<int> cap(h,h+t+1);
    return Flow(vector<int>(a,a+n),cap,k).solve();
}

bool search(int t) {
    if(!h[t-1])return certify(t-1);
    for(int x=max(low[t],h[t-1]-1);x<=min(h[t-1],m-t);++x) {
        if(!check(t,x))continue;
        h[t]=x;
        if(search(t+1))return true;
    }
    return false;
}

bool solve() {
    sort(a,a+n);
    for(int i=0;i<n;++i) {
        if(a[i]>min(i,m))return false;
    }
    h[0]=a[n-1];
    int t=0;
    while(h[t]) {
        int x=h[t]-1;
        ++t;
        if(!check(t,x))++x;
        if(x>m-t || (x==h[t-1] && !check(t,x)))return false;
        h[t]=x;
    }
    if(certify(t))return true;
    copy(h,h+t+1,low);
    return search(1);
}

int main() {
    if(scanf("%d%d%d",&n,&m,&k)!=3)return 0;
    for(int i=0;i<n;++i) {
        scanf("%d",&a[i]);
    }
    puts(solve()?"YES":"NO");
    return 0;
}
