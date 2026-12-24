#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        int k;
        scanf("%d",&k);
        vector<int>a(k);
        for(int&v:a) {
            scanf("%d",&v);
        }
        sort(a.begin(),a.end());
        if(k>=2 && a[1]==0) {
            printf("%d\n",-1);
            continue;
        }
        auto feasible=[&](int m) {
            vector<ll>pre(1,1);
            ll comb=1;
            for(int h=1;h<=m && pre.back()<k;++h) {
                comb=comb*(m-h+1)/h;
                pre.push_back(min<ll>(k,pre.back()+comb));
            }
            for(int i=0;i<k;++i) {
                if(pre[min<int>(a[i],int(pre.size())-1)]<i+1) {
                    return false;
                }
            }
            return true;
        };
        int l=0,r=k-1;
        while(l<r) {
            int m=(l+r)/2;
            if(feasible(m)) {
                r=m;
            }
            else {
                l=m+1;
            }
        }
        printf("%d\n",l);
    }
}
