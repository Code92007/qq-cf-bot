#include<bits/stdc++.h>
using namespace std;

static constexpr int mod=998244353;

struct Operation {
    int x;
    int y;
    int pos;
    int ti;
};

class Fenwick {
  private:
    int n;
    vector<int>tree;

  public:
    explicit Fenwick(int n_):n(n_),tree(n_+1,0) {
    }

    void add(int index,int val) {
        for(int i=index;i<=n;i+=i&-i) {
            tree[i]+=val;
            if(tree[i]>=mod) {
                tree[i]-=mod;
            }
        }
    }

    int ps(int index) const {
        int res=0;
        for(int i=index;i>0;i-=i&-i) {
            res+=tree[i];
            if(res>=mod) {
                res-=mod;
            }
        }
        return res;
    }
};

int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        int p,q;
        scanf("%d%d",&p,&q);

        vector<Operation>ope;
        ope.reserve(p+q);

        for(int i=1;i<=p;++i) {
            int x,y;
            scanf("%d%d",&x,&y);
            ope.push_back({x,y,i,0});
        }
        for(int i=1;i<=q;++i) {
            int x,y;
            scanf("%d%d",&x,&y);
            ope.push_back({x,y,i,1});
        }

        sort(ope.begin(),ope.end(),
             [](const Operation&a,const Operation&b) { return a.x<b.x;});

        vector<pair<int,int>>important;
        important.reserve(min(p,q));

        for(size_t l=0;l<ope.size();) {
            size_t r=l;
            int la=0,lb=0;
            int va=0,vb=0;

            while(r<ope.size() && ope[r].x==ope[l].x) {
                const Operation&op=ope[r];
                if(op.ti==0) {
                    if(op.pos>la) {
                        la=op.pos;
                        va=op.y;
                    }
                }
                else {
                    if(op.pos>lb) {
                        lb=op.pos;
                        vb=op.y;
                    }
                }
                ++r;
            }

            if(la!=0 && lb!=0 && va!=vb) {
                important.emplace_back(la,lb);
            }
            l=r;
        }

        sort(important.begin(),important.end());

        Fenwick fenwick(q);
        int ans=1;
        for(const auto&item:important) {
            int sp=item.second;
            int dp=fenwick.ps(sp-1)+1;
            if(dp>=mod) {
                dp-=mod;
            }

            fenwick.add(sp,dp);
            ans+=dp;
            if(ans>=mod) {
                ans-=mod;
            }
        }

        printf("%d\n",ans);
    }

    return 0;
}
