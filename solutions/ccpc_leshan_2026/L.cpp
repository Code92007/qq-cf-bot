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
        string s;
        scanf("%d",&n),read(s);
        const int NEG=-1000000000;
        vector<array<int,2>>dp(n+1,{NEG,NEG});
        dp[0][0]=0;
        for(int i=0;i<n;++i) {
            for(int t=0;t<2;++t) {
                if(dp[i][t]<0) {
                    continue;
                }
                char last=i?s[i-1-t]:'\0';
                dp[i+1][0]=max(dp[i+1][0],dp[i][t]+(last==s[i]));
                if(i+1<n) {
                    dp[i+2][1]=
                        max(dp[i+2][1],
                            dp[i][t]+(last==s[i+1])+(s[i]==s[i+1]));
                }
            }
        }
        printf("%d\n",max(dp[n][0],dp[n][1]));
    }
}
