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
        string ope;
        read(ope);

        string s;
        s.reserve(ope.size());

        for(char c:ope) {
            if(c=='-') {
                if(!s.empty()) {
                    s.pop_back();
                }
                continue;
            }

            size_t m=s.size();
            if(m>=1 && s[m-1]==c) {
                continue;
            }
            if(m>=2 && s[m-2]==c) {
                continue;
            }
            s.push_back(c);
        }

        if(s.empty()) {
            printf("-\n");
        }
        else {
            printf("%s\n",(s).c_str());
        }
    }

    return 0;
}
