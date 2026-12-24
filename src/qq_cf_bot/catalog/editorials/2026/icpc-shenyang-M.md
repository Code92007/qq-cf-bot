# M · 挑剔的编辑二：稀疏重复与可回退倍增编号

本版 C++17 已编译通过，与原版核对了 1 组样例输出。

## 题意

编辑器维护一个初始为空的字符串。

- 遇到字母：仅当添加后仍然无平方时，才保留该字母。
- 遇到 `-`：删除当前字符串的最后一个字符；空串时不做任何事。

被拒绝的字母不进入字符串，也不会成为之后删除操作的对象。最终为空时输出 `-`。

所有操作串的总长度不超过 300000。

第一行包含一个整数 $T$ ($1 \le T \le 3\times 10^5$)，表示测试数据组数。

接下来 $T$ 行，每行包含一个仅由小写英文字母和连字符组成的操作字符串。记其长度为 $n$ ($1 \le n \le 3\times 10^5$)。

保证所有数据中 $n$ 的和不超过 $3\times 10^5$。

对于每组数据，输出一行最终字符串；若字符串为空，则输出单个连字符（`-`）。

## 题解

**核心推导**

**只检查新产生的平方后缀**

当前字符串始终无平方，因此：

- 删除末尾字符后仍然无平方。
- 添加一个字符后，任何新平方串都必须包含这个新字符，也就必须是整个字符串的后缀。

设添加前长度为 `r`，新字符为 `c`，添加后长度为 `m=r+1`。

平方后缀的长度记为 `2p`，其中 `p` 是半长。

直接枚举所有 `p` 会导致平方级复杂度。下面利用无平方性质减少候选。

**关键引理：相同子串的出现位置很稀疏**

**引理：在无平方串中，两个相同的长度为 L 的子串，结束位置之差一定大于 L。**

证明：设两次出现的起点相差 `d`，且 `1≤d≤L`。因为两个长度 L 的子串相同，从第一个起点开始的前 d 个字符，等于紧随其后的 d 个字符，于是出现了长度 `2d` 的平方串，矛盾。

因此，相同的长度 L 子串，任意两次出现都至少相隔 `L+1` 个位置。

**为什么考察“添加前”的后缀**

半长 `p=1` 很简单：当且仅当 `c` 等于当前最后一个字符时，应拒绝添加。

对于 `p≥2`，选择唯一的二次幂 L，使得：

`L < p ≤ 2L`。

也就是不超过 `p-1` 的最大二次幂。

考察添加前字符串的长度 L 后缀：

`B = S[r-L+1 .. r]`。

如果添加后存在半长 p 的平方后缀，那么 B 在前一半对应的位置也出现过，其结束位置为 `r-p`。这里 `L≤p-1`，所以这两个长度 L 的块都不包含新字符，完全位于原来的无平方串中。

这正是选择添加前后缀的好处：可以直接使用刚才的稀疏性引理。

**每个尺度只有一个候选半长**

设 B 在位置 r 之前的最近一次出现，结束于 q，并令：

`d = r-q`。

由引理，有 `d>L`。

如果存在目标平方后缀，那么结束于 `r-p` 的那次出现也存在，因此 `d≤p≤2L`。

如果 `d<p`，那么结束于 q 和 `r-p` 的两个相同长度 L 子串，其位置差为：

`p-d < L`，

再次违反引理。

所以必有 `d=p`。

**结论：对于尺度 L，唯一需要检查的候选是“当前长度 L 后缀与它上一次出现的距离”。**

若没有上一次出现，或该距离不满足 `L<p≤2L`，则这个尺度不存在平方后缀。

所有二次幂尺度总共只有 O(log n) 个。

**如何用常数次比较验证候选**

找到候选 p 后，首先要求 `2p≤m`。

待比较的两半是：

- 前半：`S[m-2p+1 .. m-p]`；
- 后半：`S[m-p+1 .. m]`，其中最后一个字符是 c。

由于候选来自 B 的上一次出现，两半中“最后一个字符之前的 L 个字符”已经确定相同。

再检查两件事：

1. 两半的最后一个字符相同，即 `S[m-p]=c`。
2. 两半的前 L 个字符相同，即比较：
   - `S[m-2p+1 .. m-2p+L]`；
   - `S[m-p+1 .. m-p+L]`。

为什么这些检查足够？把一半中的位置编号为 `1..p`，我们已经覆盖：

- 前 L 个字符：`[1,L]`；
- 最后一个字符之前的 L 个字符：`[p-L,p-1]`；
- 最后一个字符：`{p}`。

因为 `p≤2L`，这些区间覆盖了整半字符串，所以全部检查通过，当且仅当两半完全相同。

另外，由 `p>L`，第二项比较中的所有位置都不超过 r。也就是说，**可以在真正添加新字符之前完成判定**，拒绝操作不需要回退任何数据结构。

**用倍增编号精确比较子串**

定义 `id[k][i]` 表示结束于 i、长度为 `2^k` 的子串编号。

- 第 0 层直接使用字符编号 `1..26`。
- 对于 `k≥1`，令 `h=2^(k-1)`，该子串由整数对
  `(id[k-1][i-h], id[k-1][i])`
  唯一描述。

每一层分别维护一个整数对到编号的字典。同一个整数对始终获得同一个编号，不同整数对获得不同编号。

由归纳法可知：

**同一层两个编号相同，当且仅当对应子串完全相同。**

于是验证候选时，长度 L 的前缀块比较，只需比较两个编号，耗时 O(1)。

这里不是滚动哈希。代码虽然使用哈希表寻找整数对，但发生哈希冲突时会比较完整整数对，不会把不同字符串误判为相同。

**维护上一次出现，并支持删除**

对每一层的每个编号，维护：

- `last[id]`：当前字符串中，这个编号最近一次出现的结束位置；没有出现则为 0。
- `pre[k][i]`：结束于 i 的这个块，在 i 之前的最近一次出现位置。

真正接受一个新字符、其位置为 i 时，对每个需要维护的层执行：

1. 计算 `id[k][i]`。
2. 保存 `pre[k][i] = last[id[k][i]]`。
3. 更新 `last[id[k][i]] = i`。

查询当前长度 L 后缀的上一次出现，直接读取 `pre[k][r]`，而不是读取已经指向 r 的 `last`。

删除位置 i 时，恢复：

`last[id[k][i]] = pre[k][i]`。

因为只删除末尾字符，各编号的出现位置也按栈的顺序撤回，恢复完全正确。

整数对的编号字典不需要删除。已经分配的编号永久保留，但其当前最近出现位置可以恢复为 0。

**完整处理流程**

对于一个字母 c：

1. 检查半长 1，即是否与当前末尾字符相同。
2. 枚举满足 `2(L+1)≤m` 的二次幂 L。
3. 读取当前长度 L 后缀的上一次出现位置，得到唯一候选 p。
4. 检查范围、最后一个字符以及两半的前 L 个字符。
5. 任一候选形成平方串就拒绝；否则真正添加字符，并更新倍增编号与出现位置。

对于 `-`：

- 空串时忽略。
- 否则恢复所有相关层的 `last`，再缩短字符串。

实现中只建立满足 `2(L+1)≤n` 的非字符层，因为更大的尺度不可能被查询。但接受字符时，必须更新所有已建立且 `L≤当前长度` 的层，不能只更新本次判定时用到的层。

**正确性证明**

**引理一：维护的子串编号精确**

第 0 层直接对应字符，结论成立。

若第 k-1 层编号精确，那么两个长度 `2^k` 子串相同，当且仅当其左右两半分别相同，也就是描述它们的两个整数对相同。字典对整数对精确编号，因此第 k 层结论也成立。

**引理二：出现位置数据在添加和删除后始终正确**

接受添加时，新块位于字符串末尾，因此保存原来的最近位置后，将最近位置改为新位置即可。

删除末尾时，该位置必然是对应编号的最近出现位置；恢复此前保存的前驱，就得到了删除后的最近位置。其他编号不受影响。

被拒绝的添加不修改这些数据。因此所有操作后，`last` 和当前有效位置的 `pre` 始终正确。

**引理三：每个可能的平方后缀都会成为某一层的候选**

半长为 1 的情况由相邻字符检查覆盖。

对于半长 `p≥2`，选取二次幂 L，使 `L<p≤2L`。平方结构保证添加前的长度 L 后缀在距离 p 的位置出现过。根据相同块的稀疏性，这次出现必然是最近的上一次出现，所以算法在这一层得到的候选恰好是 p。

**引理四：候选验证通过，当且仅当对应后缀为平方串**

候选的来源保证两半中最后一个字符之前的 L 个字符相同。算法又精确比较两半的前 L 个字符及最后一个字符。

由 `p≤2L`，这些位置覆盖两半的全部字符，因此验证通过当且仅当两半完全相同。

**定理：算法输出恰好是编辑器最终维护的字符串**

对操作顺序归纳。

初始空串无平方。删除操作按定义处理，并保持无平方性质。

添加时，原字符串内部没有平方串，因此只可能新增平方后缀。由引理三，算法不会漏掉任何平方后缀；由引理四，算法也不会误判。因此接受和拒绝的决定都与题意一致。

由引理一、二，辅助数据始终正确，归纳可以持续进行。最终输出即为题目要求的字符串。

**复杂度**

设一组操作串长度为 n。

- 每次添加检查 O(log n) 个尺度。
- 每次成功添加进行 O(log n) 次字典操作。
- 每次删除恢复 O(log n) 个位置。
- 每层至多产生 O(n) 个不同编号。

因此，使用哈希表时：

- **期望时间复杂度：O(n log n)**。
- **空间复杂度：O(n log n)**。

所有测试逐组处理。若总长度为 N，则总期望时间为 O(N log N)。

代码使用开放寻址哈希表，并把两个子编号及最近出现位置压入一个 64 位整数。每个字段占 19 位，因为所有编号和位置都小于 `2^19`。最大 n 下，主要数组约占 105 MiB。

**边界与易错点**

1. **半长 1 单独处理。** 分尺度的推导使用了 `p≥2`。
2. **使用添加前的后缀。** 它仍处于无平方串中，稀疏性引理才能直接使用。
3. **尺度范围是 `L<p≤2L`。** 不是 `L≤p<2L`；实现中的端点必须与推导一致。
4. **必须检查 `2p≤m`。** 两次相同短块的出现不一定意味着字符串足够长，可以容纳完整平方后缀。
5. **拒绝的添加不能留下记录。** 本实现先判定，接受后才更新数据。
6. **删除恢复的是当前字符对应的出现记录。** 它不是撤销上一条操作。
7. **删除后可以保留编号字典。** 但必须恢复各编号的最近出现位置，否则会引用已经删除的内容。
8. **哈希冲突不会影响答案。** 哈希仅用于定位，完整整数对才是判等依据。
9. **空串删除与空串输出。** 前者忽略，后者输出单个 `-`。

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

static uint64_t mix64(uint64_t x) {
    x+=0x9e3779b97f4a7c15ULL;
    x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;
    x=(x^(x>>27))*0x94d049bb133111ebULL;
    return x^(x>>31);
}

struct Level {
    static constexpr int BITS=19;
    static constexpr uint64_t km=(1ULL<<(2*BITS))-1;

    int len1;
    uint64_t salt;
    uint32_t S;
    uint32_t used;

    // The entry for a block ending at i is indexed by i - length.
    vector<uint32_t>ids;
    vector<uint32_t>pre;
    vector<uint32_t>table;

    // Low 38 bits: the pair of half-block IDs.
    // Higher bits: the most recent active ending position.
    vector<uint64_t>node;

    Level(int bl,int n,uint64_t rs):len1(bl),salt(rs),S(0),used(0) {
        int pos=n-len1+1;
        ids.assign(pos,0);
        pre.assign(pos,0);

        int mn=pos;
        if(len1==2) {
            mn=min(mn,26*26);
        }
        node.assign(mn+1,0);

        uint32_t capacity=1;
        while(uint64_t(capacity)*7<uint64_t(mn)*10) {
            capacity<<=1;
        }
        table.assign(capacity,0);
        S=capacity-1;
    }

    uint32_t gi(int ep) const {
        return ids[ep-len1];
    }

    uint32_t last(uint32_t id) const {
        return uint32_t(node[id]>>(2*BITS));
    }

    void sl(uint32_t id,uint32_t p1) {
        node[id]=(node[id]&km)|(uint64_t(p1)<<(2*BITS));
    }

    uint32_t intern(uint32_t l,uint32_t r) {
        uint64_t key=uint64_t(l)|(uint64_t(r)<<BITS);
        uint32_t slot=uint32_t(mix64(key+salt))&S;

        while(table[slot]!=0) {
            uint32_t id=table[slot];
            if((node[id]&km)==key) {
                return id;
            }
            slot=(slot+1)&S;
        }

        uint32_t id=++used;
        node[id]=key;
        table[slot]=id;
        return id;
    }
};

static void solve(uint64_t seed) {
    string ope;
    read(ope);
    int n=int(ope.size());

    vector<Level>levels;
    levels.reserve(18);
    for(int len1=2;2*(len1+1)<=n;len1<<=1) {
        levels.emplace_back(len1,n,mix64(seed+uint64_t(len1)));
    }

    // All positions of the current string are one-based.
    vector<uint32_t>s(n+1,0);
    vector<uint32_t>pc(n+1,0);
    array<uint32_t,27>lc{};
    int len=0;

    for(char operation:ope) {
        if(operation=='-') {
            if(len==0) {
                continue;
            }

            for(Level&level:levels) {
                if(level.len1>len) {
                    break;
                }
                int index=len-level.len1;
                level.sl(level.ids[index],level.pre[index]);
            }
            lc[s[len]]=pc[len];
            --len;
            continue;
        }

        uint32_t c=uint32_t(operation-'a'+1);
        int m=len+1;
        bool forbidden=(len>0 && s[len]==c);

        // A scale L covers half-lengths L < p <= 2L.
        for(int k=0,len1=1;!forbidden && 2*(len1+1)<=m;
            ++k,len1<<=1) {

            uint32_t op;
            if(k==0) {
                op=pc[len];
            }
            else {
                op=levels[k-1].pre[len-len1];
            }
            if(op==0) {
                continue;
            }

            int p=len-int(op);
            if(p<=len1 || p>2*len1 || 2*p>m) {
                continue;
            }
            if(s[m-p]!=c) {
                continue;
            }

            int fe=m-2*p+len1;
            int se=m-p+len1;
            uint32_t fi,si;

            if(k==0) {
                fi=s[fe];
                si=s[se];
            }
            else {
                const Level&level=levels[k-1];
                fi=level.gi(fe);
                si=level.gi(se);
            }

            if(fi==si) {
                forbidden=true;
            }
        }

        if(forbidden) {
            continue;
        }

        // The append is accepted. Only now modify the maintained data.
        s[m]=c;
        pc[m]=lc[c];
        lc[c]=uint32_t(m);

        for(int k=0;k<int(levels.size());++k) {
            Level&level=levels[k];
            if(level.len1>m) {
                break;
            }

            uint32_t l,r;
            if(k==0) {
                l=s[m-1];
                r=s[m];
            }
            else {
                const Level&smaller=levels[k-1];
                int half=level.len1/2;
                l=smaller.gi(m-half);
                r=smaller.gi(m);
            }

            uint32_t id=level.intern(l,r);
            int index=m-level.len1;
            level.ids[index]=id;
            level.pre[index]=level.last(id);
            level.sl(id,uint32_t(m));
        }
        len=m;
    }

    if(len==0) {
        printf("-\n");
    }
    else {
        string ans;
        ans.reserve(len);
        for(int i=1;i<=len;++i) {
            ans.push_back(char('a'+s[i]-1));
        }
        printf("%s\n",(ans).c_str());
    }
}

int main() {

    int T;
    scanf("%d",&T);
    uint64_t seed=
        uint64_t(chrono::steady_clock::now().time_since_epoch().count());

    while(T--) {
        seed=mix64(seed);
        solve(seed);
    }
    return 0;
}
```
