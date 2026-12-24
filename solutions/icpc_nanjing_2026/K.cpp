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
        int pos=0;
        for(int id=0;id<n;++id) {
            vector<int>roll;
            int start[11];
            for(int f=0;f<10;++f) {
                start[f]=roll.size();
                int from=pos;
                if(f<9) {
                    pos+=(s[pos]=='X'?1:2);
                }
                else {
                    pos+=((s[pos]=='X' || s[pos+1]=='/')?3:2);
                }
                for(int j=from;j<pos;++j) {
                    char c=s[j];
                    roll.push_back(c=='X'?10
                                   :c=='/'?10-roll.back()
                                              :c-'0');
                }
            }
            start[10]=roll.size();
            int ans=0;
            for(int f=0;f<10;++f) {
                int p=start[f],q=start[f+1],base=0;
                for(int j=p;j<q;++j) {
                    base+=roll[j];
                }
                ans+=base;
                if(f<9) {
                    if(q-p==1) {
                        ans+=roll[q]+roll[q+1];
                    }
                    else if(base==10) {
                        ans+=roll[q];
                    }
                }
            }
            if(id) {
                printf(" ");
            }
            printf("%d",ans);
        }
        printf("\n");
    }
}
