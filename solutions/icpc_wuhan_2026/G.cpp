#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

using int64=ll;

static int64 mb(const vector<int64>&a,int64 len) {
    const int64 bl=static_cast<int64>(a.size())-1;
    const int64 q=len/bl;
    const int64 r=len%bl;

    // Before the first complete block, every song occurs at most once.
    if(q==0) {
        return 0;
    }

    const int64 threshold=(r==0?q/2:(q+1)/2);

    int64 dq=0;
    int64 dt=0;
    int64 gq=0;
    int64 gt=0;

    for(int64 x:a) {
        if(x<q) {
            dq+=q-x;
        }
        if(x<threshold) {
            dt+=threshold-x;
        }
        if(x>q) {
            ++gq;
        }
        if(x>threshold) {
            ++gt;
        }
    }

    if(r==0) {
        return max(dq-q,dt);
    }

    const int64 first=dq-q+max(1LL,r-gq);
    int64 second=dt;

    if((q&1LL)==0) {
        second+=max(0LL,r-gt);
    }

    return max(first,second);
}

int main() {

    int T;
    scanf("%d",&T);

    while(T--) {
        int n;
        int64 k;
        scanf("%d%lld",&n,&k);

        vector<int64>a(n);
        int64 sum=k;
        for(int i=0;i<n;++i) {
            scanf("%lld",&a[i]);
            sum+=a[i];
        }

        int64 lo=0;
        int64 hi=sum;
        while(lo<hi) {
            const int64 mid=lo+(hi-lo+1)/2;
            if(mb(a,mid)<=k) {
                lo=mid;
            }
            else {
                hi=mid-1;
            }
        }

        printf("%lld\n",lo);
    }

    return 0;
}
