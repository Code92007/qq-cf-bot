#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF=(1LL<<62);
struct Line {
    ll m=0,b=INF;
    ll at(int x) const {
        return m*x+b;
    }
};
struct LiChao {
    vector<int>xs;
    vector<Line>tree;
    LiChao(const vector<int>&v):xs(v),tree(4*v.size()+4) {
    }
    void clear() {
        fill(tree.begin(),tree.end(),Line{});
    }
    void add(Line line,int node,int l,int r) {
        int mid=(l+r)/2;
        bool l1=line.at(xs[l])<tree[node].at(xs[l]),
             middle=line.at(xs[mid])<tree[node].at(xs[mid]);
        if(middle) {
            swap(line,tree[node]);
        }
        if(l==r) {
            return;
        }
        if(l1!=middle) {
            add(line,node*2,l,mid);
        }
        else {
            add(line,node*2+1,mid+1,r);
        }
    }
    void add(Line line) {
        add(line,1,0,(int)xs.size()-1);
    }
    ll get(int index) {
        int node=1,l=0,r=(int)xs.size()-1;
        ll ans=INF;
        while(true) {
            ans=min(ans,tree[node].at(xs[index]));
            if(l==r) {
                return ans;
            }
            int mid=(l+r)/2;
            if(index<=mid) {
                node*=2;
                r=mid;
            }
            else {
                node=node*2+1;
                l=mid+1;
            }
        }
    }
};
struct Query {
    int u,v,xi;
};
int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        int n,k,q;
        scanf("%d%d%d",&n,&k,&q);
        vector<ll>a(n);
        for(auto&x:a) {
            scanf("%lld",&x);
        }
        vector<char>hub(n);
        int h=-1;
        for(int j=0,p;j<k;++j) {
            scanf("%d",&p);
            --p;
            hub[p]=1;
            if(h<0 || a[p]<a[h]) {
                h=p;
            }
        }
        ll g=*min_element(a.begin(),a.end());
        vector<ll>pref(n+1);
        for(int i=0;i<n;++i) {
            pref[i+1]=pref[i]+a[i]*a[(i+1)%n];
        }
        ll W=pref[n];
        auto cyclic=[&](int u,int v) {
            ll d=abs(pref[u]-pref[v]);
            return min(d,W-d);
        };
        vector<ll>dist(n);
        priority_queue<pair<ll,int>,vector<pair<ll,int>>,
                       greater<pair<ll,int>>>
            heap;
        for(int i=0;i<n;++i) {
            dist[i]=i==h?0:a[h]*a[i];
            heap.push({dist[i],i});
        }
        while(!heap.empty()) {
            auto [d,u]=heap.top();
            heap.pop();
            if(d!=dist[u]) {
                continue;
            }
            for(int v:{(u+n-1)%n,(u+1)%n}) {
                if(d+a[u]*a[v]<dist[v]) {
                    dist[v]=d+a[u]*a[v];
                    heap.push({dist[v],v});
                }
            }
        }
        for(int i=0;i<n;++i) {
            if(hub[i]) {
                dist[i]=i==h?0:min(a[h]*a[i],(a[h]+a[i])*g);
            }
        }
        vector<Query>q1(q);
        vector<ll>ans(q);
        vector<int>head(n,-1),next(q,-1),xs;
        for(int j=0;j<q;++j) {
            int u,v;
            scanf("%d%d",&u,&v);
            --u;
            --v;
            q1[j]={u,v,-1};
            if(u==v) {
                ans[j]=0;
            }
            else if(hub[u] && hub[v]) {
                ans[j]=min(a[u]*a[v],(a[u]+a[v])*g);
            }
            else if(!hub[u] && !hub[v]) {
                ans[j]=min(cyclic(u,v),dist[u]+dist[v]);
            }
            else {
                if(hub[u]) {
                    swap(u,v);
                }
                q1[j]={u,v,-1};
                ans[j]=dist[u]+dist[v];
                next[j]=head[u];
                head[u]=j;
                xs.push_back((int)a[v]);
            }
        }
        if(!xs.empty()) {
            sort(xs.begin(),xs.end());
            xs.erase(unique(xs.begin(),xs.end()),xs.end());
            for(int u=0;u<n;++u) {
                for(int j=head[u];j>=0;j=next[j]) {
                    q1[j].xi=lower_bound(xs.begin(),xs.end(),a[q1[j].v])-
                              xs.begin();
                }
            }
            LiChao minus(xs),plus(xs);
            for(int u=0;u<n;++u) {
                minus.add({a[u],-pref[u]});
                plus.add({a[u],pref[u]});
                for(int j=head[u];j>=0;j=next[j]) {
                    int t=q1[j].xi;
                    ans[j]=min({ans[j],pref[u]+minus.get(t),
                                 W-pref[u]+plus.get(t)});
                }
            }
            minus.clear();
            plus.clear();
            for(int u=n-1;u>=0;--u) {
                minus.add({a[u],-pref[u]});
                plus.add({a[u],pref[u]});
                for(int j=head[u];j>=0;j=next[j]) {
                    int t=q1[j].xi;
                    ans[j]=min({ans[j],-pref[u]+plus.get(t),
                                 W+pref[u]+minus.get(t)});
                }
            }
        }
        for(ll val:ans) {
            printf("%lld\n",val);
        }
    }
}
