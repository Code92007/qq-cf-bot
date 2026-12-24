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
    int T,role;
    scanf("%d%d",&T,&role);
    while(T--) {
        int n;
        string s;
        scanf("%d",&n),read(s);
        string ans;
        if(role==1) {
            int ones=count(s.begin(),s.end(),'1');
            char c1=ones>n-ones?'1':'0',bit=s[0];
            for(char c:s) {
                ans.append(c==c1?1:2,bit);
                bit^=1;
            }
        }
        else {
            int first=1;
            while(first<n && s[first]==s[0]) {
                ++first;
            }
            char sb=first==1?s[0]:char(s[0]^1);
            for(int i=0;i<n;) {
                int j=i+1;
                while(j<n && s[j]==s[i]) {
                    ++j;
                }
                ans+=j-i==1?sb:char(sb^1);
                i=j;
            }
        }
        (printf("%d\n%s\n",(int)(ans.size()),(ans).c_str()),fflush(stdout));
    }
}
