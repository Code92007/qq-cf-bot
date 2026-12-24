#include<bits/stdc++.h>
using namespace std;

static constexpr int mod=998244353;
static constexpr int mn=100;

static vector<int>ways[mn+1][mn+1];
static int power2[mn+1];

void pre() {
    ways[0][0]={1};

    for(int d=1;d<=mn;++d) {
        for(int k=0;k<=d;++k) {
            auto&cur=ways[d][k];
            cur.assign(k*(d-k)+1,0);

            // Do not choose weight d.
            if(k<d) {
                const auto&pre1=ways[d-1][k];
                copy(pre1.begin(),pre1.end(),cur.begin());
            }

            // Choose weight d: the offset increases by d-k.
            if(k>0) {
                const auto&pre1=ways[d-1][k-1];
                int shift=d-k;
                for(int z=0;z<static_cast<int>(pre1.size());++z) {
                    int val=cur[z+shift]+pre1[z];
                    if(val>=mod) {
                        val-=mod;
                    }
                    cur[z+shift]=val;
                }
            }
        }
    }

    power2[0]=1;
    for(int i=1;i<=mn;++i) {
        power2[i]=power2[i-1]*2%mod;
    }
}

int main() {
        int T;
    if(!(scanf("%d",&T)==1)) {
        return 0;
    }

    pre();

    string output;
    output.reserve(static_cast<size_t>(T)*12);

    while(T--) {
        int n,m;
        scanf("%d",&n);
        scanf("%d",&m);

        vector<int>dp(n,0),nd(n,0);
        dp[0]=1;

        int p1=1;
        int ps=0;
        bool valid=true;

        for(int j=0;j<m;++j) {
            int p,v;
            scanf("%d",&p);
            scanf("%d",&v);

            if(!valid) {
                continue;
            }

            if(v>p*(p-1)/2 || v<ps) {
                valid=false;
                continue;
            }

            // The only possible repeated position is the implicit p=1.
            if(p==p1) {
                if(v!=ps) {
                    valid=false;
                }
                continue;
            }

            int d=p-p1;
            int delta=v-ps;
            int mws=d*(d+1)/2;
            fill(nd.begin(),nd.end(),0);

            for(int x=0;x<p1;++x) {
                if(dp[x]==0) {
                    continue;
                }

                int required=delta-d*x;
                if(required<0 || required>mws) {
                    continue;
                }

                for(int k=0;k<=d;++k) {
                    int z=required-k*(k+1)/2;
                    if(z<0) {
                        break;
                    }
                    if(z>k*(d-k)) {
                        continue;
                    }

                    int count=ways[d][k][z];
                    if(count==0) {
                        continue;
                    }

                    int&tar=nd[x+k];
                    tar=static_cast<int>((tar+1LL*dp[x]*count)%mod);
                }
            }

            dp.swap(nd);
            p1=p;
            ps=v;
        }

        int ans=0;
        if(valid) {
            int sum=0;
            for(int x=0;x<p1;++x) {
                sum+=dp[x];
                if(sum>=mod) {
                    sum-=mod;
                }
            }
            ans=static_cast<int>(1LL*sum*power2[n-p1]%mod);
        }

        output+=to_string(ans);
        output.push_back('\n');
    }

    fwrite(output.data(),1,output.size(),stdout);
    return 0;
}
