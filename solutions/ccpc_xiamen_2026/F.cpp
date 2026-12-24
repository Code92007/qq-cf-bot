#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

using int64=ll;
using i128=__int128_t;

struct TestCase {
    int n;
    int64 x,y;
};

int main() {

    int T;
    scanf("%d",&T);
    vector<TestCase>tests(T);
    int N=0;
    for(auto&tc:tests) {
        scanf("%d%lld%lld",&tc.n,&tc.x,&tc.y);
        N=max(N,tc.n);
    }

    vector<int64>power6(N+1,1);
    for(int d=1;d<=N;++d) {
        power6[d]=power6[d-1]*6;
    }

    // need[d][k] = 6^d times the minimum normalized capital
    // needed to make at least k of the 2^d paths successful.
    vector<vector<int64>>need(N+1);
    need[0]={0,1};
    const int64 INF=numeric_limits<int64>::max()/4;

    for(int d=1;d<=N;++d) {
        const int m=1<<(d-1);
        const auto&pre=need[d-1];
        auto&now=need[d];
        now.assign(2*m+1,INF);

        for(int i=0;i<=m;++i) {
            const int64 tu=3*pre[i];
            const int64 tu1=2*pre[i];
            for(int j=0;j<=i;++j) {
                const int64 v=max(tu,tu1+4*pre[j]);
                int64&val=now[i+j];
                if(v<val) {
                    val=v;
                }
            }
        }
    }

    (void)0;
    for(const auto&tc:tests) {
        const int tp=1<<tc.n;
        const i128 budget=static_cast<i128>(tc.x)*power6[tc.n];
        int lo=0,hi=tp;
        while(lo<hi) {
            const int mid=lo+(hi-lo+1)/2;
            const i128 required=static_cast<i128>(need[tc.n][mid])*tc.y;
            if(required<=budget) {
                lo=mid;
            }
            else {
                hi=mid-1;
            }
        }
        const double ans=static_cast<double>(lo)/tp;
        printf("%.17lf\n",ans);
    }

    return 0;
}
