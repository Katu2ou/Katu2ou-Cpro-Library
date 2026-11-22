#!/usr/bin/env python3
"""general-matching.cpp の Library Checker (general_matching) 検証。

python3 verify.py build    提出コード submission.cpp と manifest.json を生成
python3 verify.py local    提出コードを手元でコンパイルし、自作の入力で出力を検査
python3 verify.py submit   匿名提出し、判定を online-results.json と judge/ に保存

submit には HTTPS が使える Python が要る (例: /opt/homebrew/bin/python3.12)。
同じソースで提出済みなら再提出せず、判定の取得だけを行う。
ライブラリを編集したら build からやり直す (manifest のハッシュが合わなくなる)。
"""
from datetime import datetime, timezone
import hashlib
import json
from pathlib import Path
import random
import re
import subprocess
import sys
import tempfile
import time
import urllib.request

HERE = Path(__file__).resolve().parent
LIB = HERE.parent.parent
HEADER = 'general-matching.cpp'
PROBLEM = 'general_matching'
API = 'https://v3.api.judge.yosupo.jp'
FINAL = {'AC', 'WA', 'RE', 'TLE', 'MLE', 'CE', 'OLE', 'IE'}
RESULT = HERE/'online-results.json'
SOURCE = HERE/'submission.cpp'

MAIN = r'''
#include <cstdio>
int main() {
    int n, m;
    if (std::scanf("%d %d", &n, &m) != 2) return 0;
    std::vector<std::pair<int, int>> edges(m);
    for (auto& [u, v] : edges) std::scanf("%d %d", &u, &v);
    auto matching = general_matching(n, edges);
    std::printf("%d\n", (int)matching.size());
    for (auto [u, v] : matching) std::printf("%d %d\n", u, v);
}
'''


def digest(data):
    return hashlib.sha256(data).hexdigest()


def build():
    raw = (LIB/HEADER).read_bytes()
    assert not re.search(r'#include "', raw.decode()), 'local includes are not expanded'
    source = raw.decode() + MAIN
    SOURCE.write_text(source)
    manifest = dict(problem=PROBLEM, lang='cpp17', source=SOURCE.name,
                    source_sha256=digest(source.encode()), libraries={HEADER: digest(raw)})
    (HERE/'manifest.json').write_text(json.dumps(manifest, ensure_ascii=False, indent=2)+'\n')
    print('Generated', SOURCE.name)


def brute(n, edges):
    adj = [0]*n
    for u, v in edges:
        if u != v:
            adj[u] |= 1 << v
            adj[v] |= 1 << u
    memo = {0: 0}

    def f(mask):
        if mask in memo:
            return memo[mask]
        i = (mask & -mask).bit_length()-1
        rest = mask & ~(1 << i)
        best = f(rest)
        c = adj[i] & rest
        while c:
            low = c & -c
            best = max(best, 1+f(rest & ~low))
            c &= c-1
        memo[mask] = best
        return best
    return f((1 << n)-1)


def check(n, edges, out, want=None):
    tokens = out.split()
    k = int(tokens[0])
    assert len(tokens) == 1+2*k, 'output length'
    edge_set = {frozenset(e) for e in edges}
    used = set()
    for i in range(k):
        u, v = int(tokens[1+2*i]), int(tokens[2+2*i])
        assert frozenset((u, v)) in edge_set and u != v, f'not an edge: {u} {v}'
        assert u not in used and v not in used, 'vertex used twice'
        used |= {u, v}
    if want is not None:
        assert k == want, f'size {k}, want {want}'
    return k


def local():
    manifest = json.loads((HERE/'manifest.json').read_text())
    assert digest(SOURCE.read_bytes()) == manifest['source_sha256'], 'run build first'
    rng = random.Random(20261113)
    with tempfile.TemporaryDirectory() as tmp:
        exe = Path(tmp)/'sol'
        subprocess.run(['g++-14', '-std=c++17', '-O2', str(SOURCE), '-o', str(exe)], check=True)

        def run(n, edges):
            text = f'{n} {len(edges)}\n' + ''.join(f'{u} {v}\n' for u, v in edges)
            start = time.perf_counter()
            out = subprocess.run([str(exe)], input=text, capture_output=True, text=True, check=True).stdout
            return out, time.perf_counter()-start

        cases = 0
        for _ in range(2000):
            n = rng.randint(1, 14)
            p = rng.uniform(0.05, 0.9)
            edges = [(i, j) if rng.random() < .5 else (j, i)
                     for i in range(n) for j in range(i+1, n) if rng.random() < p]
            rng.shuffle(edges)
            out, _ = run(n, edges)
            check(n, edges, out, brute(n, edges))
            cases += 1
        big = []
        for n, p in [(500, 1.0), (500, 0.5), (500, 0.01), (500, 0.004), (499, 1.0), (1, 0.0)]:
            edges = [(i, j) for i in range(n) for j in range(i+1, n) if rng.random() < p]
            rng.shuffle(edges)
            out, sec = run(n, edges)
            k = check(n, edges, out, n//2 if p == 1.0 else None)
            big.append(f'n={n} m={len(edges)} |M|={k} {sec:.3f}s')
            cases += 1
        print(f'local: {cases} cases OK (small ones match the exact answer)')
        for line in big:
            print('  ', line)


def request(path, payload=None):
    data = None if payload is None else json.dumps(payload).encode()
    req = urllib.request.Request(API+path, data=data, headers={
        'Content-Type': 'application/json', 'User-Agent': 'katu2ou-graph-verification/1.0'})
    with urllib.request.urlopen(req, timeout=40) as response:
        return json.load(response)


def now():
    return datetime.now(timezone.utc).isoformat()


def save(records):
    temp = RESULT.with_suffix('.tmp')
    temp.write_text(json.dumps(records, ensure_ascii=False, indent=2)+'\n')
    temp.replace(RESULT)


def submit():
    manifest = json.loads((HERE/'manifest.json').read_text())
    assert digest(SOURCE.read_bytes()) == manifest['source_sha256'], 'run build first'
    for name, sha in manifest['libraries'].items():
        assert digest((LIB/name).read_bytes()) == sha, name+' changed after build'
    records = json.loads(RESULT.read_text()) if RESULT.exists() else []
    previous = [r for r in records if r['source_sha256'] == manifest['source_sha256']]
    if previous:
        record = previous[-1]
        if 'id' not in record:
            raise SystemExit('An earlier POST has an unknown outcome; inspect online-results.json first.')
    else:
        record = dict(manifest, started_at=now(), status='SUBMITTING', anonymous=True)
        records.append(record)
        save(records)
        try:
            answer = request('/submit', dict(problem=PROBLEM, lang=manifest['lang'],
                                             source=SOURCE.read_text(), tle_knockout=True))
        except Exception as exc:
            record.update(status='SUBMISSION_UNKNOWN', error=str(exc))
            save(records)
            raise
        record.update(id=answer['id'], status='WJ',
                      url=f"https://judge.yosupo.jp/submission/{answer['id']}")
        save(records)
        print('SUBMITTED', record['url'], flush=True)
    (HERE/'judge').mkdir(exist_ok=True)
    while record['status'] not in FINAL:
        time.sleep(5)
        try:
            result = request(f"/submissions/{record['id']}")
        except Exception as exc:
            print('POLL_RETRY', exc, flush=True)
            continue
        assert digest(result['source'].encode()) == record['source_sha256'], 'server source differs'
        record.update(source_verified=True, overview=result['overview'],
                      status=result['overview']['status'], checked_at=now())
        (HERE/'judge'/f"{record['id']}.json").write_text(
            json.dumps(result, ensure_ascii=False, indent=2)+'\n')
        save(records)
    print('RESULT', record['status'], record['url'], flush=True)


if __name__ == '__main__':
    modes = {'build': build, 'local': local, 'submit': submit}
    if len(sys.argv) != 2 or sys.argv[1] not in modes:
        raise SystemExit(__doc__)
    modes[sys.argv[1]]()
