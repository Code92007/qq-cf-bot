# A · 夜深了，注意休息

本版 C++17 已编译通过，与原版核对了 2 组样例输出，通过 2 组样例或独立检查器校验。

## 题意

小R 是一个可爱的女孩子，她正在水ICPC 武汉站选手群。

![](/statement-wuhan-2026-a.png)

图 1：群聊的聊天记录。

群聊中共有n 条消息，每条消息都是仅由小写字母组成的字符串。所有消息共分为三类：

- yeshenle（代表“夜深了，注意休息”），只有可能出现在00:00 至00:59 之间。

- zaoshanghao（代表“早上好，美好的一天又开始了”），只有可能出现在07:00 至07:59 之间。

- 其他消息，可能出现在一天的任何时候。

注意，只有与yeshenle 或zaoshanghao 完全一致的消息才有出现时间限制，yeshenlexiuxi、zaoshang等消息均可能出现在一天的任何时候。

定义一天的范围为00:00 至23:59。现在按照发送时间从早到晚给定这n 条消息，请你帮她求出这些消息至少跨越了多少天。

第一行包含一个整数n (1 ≤n ≤$10^{5}$)，表示消息条数。

接下来n 行，每行包含一个仅由小写字母组成的字符串s (1 ≤|s| ≤15)，按照时间顺序给出所有消息。

输出一行，包含一个整数，表示这些消息至少跨越的天数。

## 题解

**做法与正确性**

只保留两种有时间限制的消息，把 `yeshenle` 记为 0，把 `zaoshanghao` 记为 7。同一天内，这个序列必须非降；唯一必须换日的情况是前一个受限消息为 7、当前消息为 0。因此答案初始为 1，扫描时遇到这样的下降就加一。

每次下降都强制跨过一天，给出了下界。反过来，在这些下降处换日，把每段中的两类消息分别安排在对应小时，其他消息插在其间即可达到这个下界。即使没有受限消息，答案仍是 1。时间 $O(n)$，额外空间 $O(1)$。

## 代码

```cpp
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

    int n,days=1,last=-1;
    scanf("%d",&n);
    string s;
    while(n--) {
        read(s);
        int now=s=="yeshenle"?0:s=="zaoshanghao"?7:-1;
        if(now<0) {
            continue;
        }
        if(now<last) {
            ++days;
        }
        last=now;
    }
    printf("%d\n",days);
}
```
