"""Build and independently check the 2026 ICPC Nanchang implementations offline."""
import argparse
from collections import Counter
from functools import lru_cache
from hashlib import sha256
from itertools import combinations, permutations, product
import json
from pathlib import Path
import random
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
CAT = ROOT / 'src/qq_cf_bot/catalog'
SRC = ROOT / 'solutions/icpc_nanchang_2026'
CID = 'icpc-2026-南昌'
MOD = 10**9 + 7
LETTERS = 'ABCDEFGHIJKLM'
rng = random.Random(5616)
counts = Counter()


def line(a):
    return ' '.join(map(str, a))


def run(letter, data):
    return subprocess.run([str(bins/letter)], input=data+'\n', text=True,
                          timeout=15, check=True, capture_output=True).stdout.split()


def batch(letter, cases):
    for i in range(0, len(cases), 900):
        rows = cases[i:i+900]
        output = run(letter, str(len(rows))+'\n'+'\n'.join(s for s, _ in rows))
        at = 0
        for s, expected in rows:
            parts = str(expected).upper().split()
            got = [x.upper() for x in output[at:at+len(parts)]]
            assert got == parts, (letter, s, got, parts)
            at += len(parts)
        assert at == len(output)
    counts[letter] += len(cases)


def brackets(s, p):
    seen = set()
    while s not in seen:
        seen.add(s)
        cur = 0
        t = [''] * len(s)
        for i, ch in enumerate(s):
            cur += 1 if ch == '(' else -1
            if cur < 0:
                return 'NO'
            t[p[i]] = ch
        if cur:
            return 'NO'
        s = ''.join(t)
    return 'YES'


def game(a, k):
    @lru_cache(None)
    def search(live, used, left, bonus):
        best = 0
        for i, (x, _) in enumerate(a):
            bit = 1 << i
            if live & bit and not used & bit:
                best = max(best, x+bonus+search(live, used | bit, left, bonus),
                           search(live ^ bit, used | bit, left, bonus+2))
        if live and left:
            mask = sum(1 << i for i, (_, h) in enumerate(a)
                       if h > k-left+1 and live >> i & 1)
            best = max(best, search(mask, used, left-1, bonus+1+bin(live).count('1')))
        return best
    return search((1 << len(a))-1, 0, k, 0)


def basic():
    cases = []
    for _ in range(1800):
        n = 2*rng.randint(1, 10)
        p = rng.sample(range(n), n)
        s = list('()'*(n//2))
        if rng.randrange(2):
            rng.shuffle(s)
        s = ''.join(s)
        cases.append((f'{n}\n{s}\n'+line(i+1 for i in p), brackets(s, p)))
    batch('A', cases)
    cases = []
    for _ in range(500):
        n, k = rng.randint(1, 6), rng.randint(1, 4)
        a = [(rng.randint(1, 7), rng.randint(1, 5)) for i in range(n)]
        cases.append((f'{n} {k}\n'+'\n'.join(map(line, a)), game(a, k)))
    cases.append(('10 2\n'+'100 1\n'*9+'1 3', 918))
    for _ in range(300):
        n, k = rng.randint(2, 7), rng.randint(1, 4)
        a = [(rng.choice([1, 5, 20, 100]), rng.choice([1, 1, 2, 3, 5])) for i in range(n)]
        cases.append((f'{n} {k}\n'+'\n'.join(map(line, a)), game(a, k)))
    batch('B', cases)
    cases = []
    for _ in range(2200):
        s = sorted({''.join(rng.choices('abc', k=rng.randint(1, 20)))
                    for i in range(rng.randint(1, 15))})
        for k in range(1, 21):
            ab = [x if len(x) <= 2*k else x[:k]+'#'+x[-k:] for x in s]
            if ab == sorted(set(ab)):
                break
        cases.append((str(len(s))+'\n'+'\n'.join(s), k))
    batch('D', cases)


def deletion(a):
    # All intervals, including those a greedy algorithm would discard.
    sums = [0]
    for x in a:
        sums.append(sums[-1]+x)
    f = [(x, 0) for x in a]
    for d in range(2, len(a)+1):
        f = [(max(sums[i+d]-sums[i], f[i][0], f[i+1][0]),)+max(f[i], f[i+1])
             for i in range(len(a)+1-d)]
    return line(f[0][1:])


@lru_cache(None)
def swaps(p):
    if all(x == i for i, x in enumerate(p)):
        return 0, 0
    res = (len(p), 0)
    for i, j in combinations(range(len(p)), 2):
        if p[i] == i or p[j] == j:
            continue
        # Only swaps fixing a position would miss optimal paths. Enumerate
        # every successor in the same cycle, recomputing the inversion count.
        t = p[i]
        while t != i and t != j:
            t = p[t]
        if t != j:
            continue
        q = list(p)
        q[i], q[j] = q[j], q[i]
        steps, cost = swaps(tuple(q))
        res = min(res, (steps+1, cost-int(inversions(tuple(q)) > inversions(p))))
    return res


@lru_cache(None)
def inversions(p):
    return sum(p[i] > p[j] for i, j in combinations(range(len(p)), 2))


def sequences():
    cases = []
    for n in range(1, 9):
        for a in product((-1, 0, 2), repeat=n):
            cases.append((f'{n}\n'+line(a), deletion(a)))
    for _ in range(450):
        n = rng.randint(2, 170)
        a = [rng.randint(-3, 6) for i in range(n)]
        cases.append((f'{n}\n'+line(a), deletion(a)))
    for n in (63, 64, 65, 128, 193):
        for a in ([2]*n, [3, -1, 3, -1]*(n//4)+[1]*(n%4)):
            cases.append((f'{n}\n'+line(a), deletion(a)))
    batch('E', cases)
    batch('F', [(f'{n}\n'+line(x+1 for x in p), -swaps(p)[1])
                for n in range(1, 8) for p in permutations(range(n))])


def interact(a):
    with subprocess.Popen([str(bins/'G')], stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                          text=True, bufsize=1) as proc:
        print(len(a), file=proc.stdin, flush=True)
        for i in range(2006):
            cmd, *args = proc.stdout.readline().split()
            if cmd == '!':
                assert list(map(int, args)) == [len(set(a))]+sorted(set(a))
                assert proc.wait(timeout=2) == 0
                return
            op, x = map(int, args)
            assert cmd == '?' and op in (1, 2) and 1 <= x <= len(a) and i < 2005
            print(int(x in a) if op == 1 else a[x-1], file=proc.stdin, flush=True)
        raise AssertionError('query limit')


def strings():
    for a in ([1], [2, 2, 3, 3, 3], [1]*999+[1001]*1001, [1000000]*1000000,
              [1]*500+[1500]*1500+[1700]*1750):
        interact(a)
        counts['G'] += 1
    for n in range(1, 9):
        for m in range(1, n+1):
            for _ in range(3):
                s = ''.join(rng.choices('abc', k=n))
                parts = []
                for cuts in combinations(range(1, n), m-1):
                    ends = (0,)+cuts+(n,)
                    parts.append([s[x:y] for x, y in zip(ends, ends[1:])])
                states = Counter({'': 1})
                for i in range(m):
                    nxt = Counter()
                    for x, w in states.items():
                        for row in parts:
                            if s.startswith(x+row[i]):
                                nxt[x+row[i]] += w
                    states = nxt
                expected = states[s]*pow(len(parts), -m, MOD) % MOD
                assert run('H', f'{n} {m}\n{s}') == [str(expected)]
                counts['H'] += 1


def cards(s, m, p):
    ones = [i for i, x in enumerate(s) if x == '1']
    for mask in range(1 << len(ones)):
        t = list(s)
        for j, i in enumerate(ones):
            if mask >> j & 1:
                t[i] = '*'
        if any(t[i:i+m].count('*') > p for i in range(0, len(t), m)):
            continue
        t = ''.join(t).replace('*', '')
        if all(t[i:i+m].count('1') <= p for i in range(0, len(t), m)):
            return 'YES'
    return 'NO'


def bipartite(n, a, b):
    g = [set() for _ in range(n)]
    for x in range(n):
        for y in [(x+i)%n for i in a]+[(i-x)%n for i in b]:
            g[x].add(y)
            g[y].add(x)
    color = {}
    res = 0
    for x in range(n):
        if x in color:
            continue
        color[x] = 0
        q = [x]
        ok = True
        for u in q:
            for v in g[u]:
                if v not in color:
                    color[v] = color[u]^1
                    q.append(v)
                if color[u] == color[v]:
                    ok = False
        res += ok
    return res


def remaining():
    cases = []
    for n in range(1, 9):
        for bits in product('01', repeat=n):
            s = ''.join(bits)
            for m in range(1, n+1):
                for p in range(1, m+1):
                    cases.append((f'{n} {m} {p}\n{s}', cards(s, m, p)))
    batch('K', cases)
    for _ in range(18):
        a = [rng.randrange(1 << 18) for i in range(rng.randint(12, 25))]
        qs = a + [0]+[rng.randrange(1 << 18) for i in range(35)]
        ans = Counter()
        for i in range(len(a)):
            span = {0}
            for x in a[i:]:
                span |= {y^x for y in span}
                ans.update(v for v in qs if v in span)
        out = run('L', f'{len(a)} {len(qs)}\n'+line(a)+'\n'+line(qs))
        assert list(map(int, out)) == [ans[v]//qs.count(v) for v in qs]
        counts['L'] += len(qs)
    cases = []
    for _ in range(2800):
        n = rng.randint(1, 40)
        a, b = [[rng.randrange(n) for i in range(rng.randrange(5))] for j in range(2)]
        cases.append((f'{n} {len(a)} {len(b)}\n'+line(a)+'\n'+line(b), bipartite(n, a, b)))
    batch('M', cases)


def graph_check(data, letter, expected=None):
    it = iter(map(int, data.split()))
    out = iter(map(int, run(letter, data)))
    for idx in range(next(it)):
        n, m = next(it), next(it)
        if letter == 'C':
            target = [0]+[next(it) for _ in range(n-1)]
            g = [[] for _ in range(n)]
            for _ in range(m):
                u, v, w = next(it)-1, next(it)-1, next(out)
                assert 0 <= w < 2**30
                g[u].append((v, w))
                g[v].append((u, w))
            seen = {(0, 0)}
            q = [(0, 0)]
            for u, w in q:
                for v, z in g[u]:
                    if (v, w^z) not in seen:
                        seen.add((v, w^z))
                        q.append((v, w^z))
            assert [min(w for x, w in seen if x == i) for i in range(n)] == target
            continue
        k = next(it)
        edges = [(next(it)-1, next(it)-1, next(it)) for _ in range(m)]

        def dist(ws):
            d = [0]+[10**30]*(n-1)
            for _ in range(n-1):
                for (x, y, _), w in zip(edges, ws):
                    d[y] = min(d[y], d[x]+w)
            return d[-1]

        value = next(out)
        if expected is not None:
            assert expected[idx] == value
        else:
            ways = [[t for t in product(range(w+1), repeat=k) if sum(t) == w]
                    for _, _, w in edges]
            vals = [list(map(dist, zip(*split))) for split in product(*ways)]
            opt = min(map(max, vals)) if letter == 'I' else max(map(min, vals))
            assert value == opt, (letter, edges, value, opt)
        if letter == 'J':
            rows = [[next(out) for _ in range(k)] for e in edges]
            assert all(min(row) >= 0 and sum(row) == w for row, (_, _, w) in zip(rows, edges))
            assert min(map(dist, zip(*rows))) == value
    assert next(out, None) is None and next(it, None) is None


def graphs():
    c, digraphs = [], []
    for _ in range(250):
        n = rng.randint(2, 8)
        edges = list(combinations(range(1, n+1), 2))
        e = [(x, y) for x, y in edges if y == x+1 or rng.randrange(2)]
        c.append(f'{n} {len(e)}\n'+line(rng.randrange(16) for _ in range(n-1))
                 +'\n'+'\n'.join(map(line, e)))
        n, k = rng.randint(1, 5), rng.randint(2, 3)
        path = [1]+rng.sample(range(2, n), rng.randrange(n-1))+[n] if n > 1 else [1, 1]
        e = list(zip(path, path[1:]))
        e += [(rng.randint(1, n), rng.randint(1, n)) for _ in range(rng.randint(0, 5-len(e)))]
        digraphs.append(f'{n} {len(e)} {k}\n'+'\n'.join(f'{x} {y} {rng.randrange(3)}' for x, y in e))
    for letter, rows in [('C', c), ('I', digraphs), ('J', digraphs)]:
        graph_check(str(len(rows))+'\n'+'\n'.join(rows), letter)
        counts[letter] += len(rows)


def report():
    statements = json.loads((CAT/'regional_statements.json').read_text())['problems']
    checks, hashes = {}, {}
    for letter in LETTERS:
        samples = statements[CID+':'+letter]['statement']['samples']
        for data, ans in samples:
            if letter == 'G':
                # Its transcript is one possible interaction, not fixed stdin.
                continue
            if letter == 'C':
                graph_check(data, letter)
            elif letter == 'J':
                graph_check(data, letter, [1, 1, 0])
            else:
                got = [v.upper() for v in run(letter, data)]
                assert got == ans.upper().split(), (letter, got, ans)
        md = CAT/'editorials/2026'/f'icpc-nanchang-{letter}.md'
        cpp = (SRC/(letter+'.cpp')).read_bytes()
        assert cpp.strip() in md.read_bytes() and counts[letter] > 0
        hashes[md.name] = sha256(md.read_bytes()).hexdigest()
        checks[letter] = dict(passed=True, compiled=True, source_sha256=sha256(cpp).hexdigest(),
                              cases=counts[letter], samples=0 if letter == 'G' else len(samples))
    return dict(contest_id=CID, contest_url='https://qoj.ac/contest/5616', official=False,
                online_judge=False, seed=5616, checks=checks, content_sha256=hashes)


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--cxx', default='g++')
    parser.add_argument('--report', type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as temp:
        bins = Path(temp)
        for letter in LETTERS:
            subprocess.run([args.cxx, '-O2', '-std=c++17', '-Wall', '-Wextra',
                            str(SRC/(letter+'.cpp')), '-o', str(bins/letter)], check=True)
        basic()
        sequences()
        strings()
        remaining()
        graphs()
        result = report()
        print(dict(counts), 'total:', sum(counts.values()))
        if args.report:
            args.report.write_text(json.dumps(result, indent=2, ensure_ascii=False)+'\n')
