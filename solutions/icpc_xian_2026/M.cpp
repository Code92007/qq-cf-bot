#include<bits/stdc++.h>
using namespace std;
const int N=2e6+10;
char buf[N];
bool read(string&s) {
    if(scanf("%2000000s",buf)!=1) {
        return false;
    }
    s=buf;
    return true;
}

int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        scanf("%d",&n);
        array<string,4>s;
        for(auto&v:s) {
            read(v);
        }
        array<int,4>g{2000,2000,2000,2000},combo{};
        array<bool,4>dead{};
        for(int j=0;j<n;++j) {
            array<int,4>delta{};
            int heals=0;
            array<int,4>give{};
            for(int i=0;i<4;++i) {
                char c=s[i][j];
                combo[i]=c=='H'?combo[i]+1:0;
                if(combo[i]==100) {
                    combo[i]=0;
                    give[i]=1;
                    ++heals;
                }
                delta[i]=c=='J'?-50
                          :c=='A'?-100
                          :c=='M'?-200
                                     :0;
            }
            for(int i=0;i<4;++i) {
                g[i]=min(2000,g[i]+delta[i]+30*(heals-give[i]));
                if(g[i]<=0) {
                    dead[i]=true;
                }
            }
        }
        for(int i=0;i<4;++i) {
            printf("%d%c",(dead[i]?0:g[i]),(i==3?'\n':' '));
        }
    }
}
