#!/usr/bin/env python3
"""weighted-general-matching.cpp の Library Checker (general_weighted_matching) 検証。

python3 verify.py build    提出コード submission.cpp と manifest.json を生成
python3 verify.py local    提出コードを手元でコンパイルし、自作の入力で出力を検査
                           (小さい入力は bitmask DP、大きい入力は networkx.max_weight_matching と比較。
                            networkx が無ければ大きい入力は妥当性だけを見る)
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
HEADER = 'weighted-general-matching.cpp'
PROBLEM = 'general_weighted_matching'
API = 'https://v3.api.judge.yosupo.jp'
FINAL = {'AC', 'WA', 'RE', 'TLE', 'MLE', 'CE', 'OLE', 'IE'}
RESULT = HERE/'online-results.json'
SOURCE = HERE/'submission.cpp'

MAIN = r'''
#include <cstdio>
int main() {
    int n, m;
    if (std::scanf("%d %d", &n, &m) != 2) return 0;
    std::vector<std::tuple<int, int, long long>> edges(m);
    for (auto& [u, v, w] : edges) std::scanf("%d %d %lld", &u, &v, &w);
    auto [weight, matching] = weighted_general_matching(n, edges);
    std::printf("%d %lld\n", (int)matching.size(), weight);
    for (auto [u, v, w] : matching) std::printf("%d %d\n", u, v);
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
    w = {}
    for u, v, x in edges:
        w[(u, v)] = w[(v, u)] = x
    best = [0]*(1 << n)
    for mask in range(1, 1 << n):
        i = (mask & -mask).bit_length()-1
        rest = mask & ~(1 << i)
        b = best[rest]
        for j in range(i+1, n):
            if rest >> j & 1 and (i, j) in w:
                b = max(b, w[(i, j)]+best[rest & ~(1 << j)])
        best[mask] = b
    return best[(1 << n)-1]


def check(n, edges, out):
    tokens = out.split()
    k, total = int(tokens[0]), int(tokens[1])
    assert len(tokens) == 2+2*k, 'output length'
    weight = {}
    for u, v, x in edges:
        weight[frozenset((u, v))] = x
    used, s = set(), 0
    for i in range(k):
        u, v = int(tokens[2+2*i]), int(tokens[3+2*i])
        key = frozenset((u, v))
        assert key in weight and u != v, f'not an edge: {u} {v}'
        assert u not in used and v not in used, 'vertex used twice'
        used |= {u, v}
        s += weight[key]
    assert s == total, f'reported weight {total} but edges sum to {s}'
    return k, total


def random_graph(rng, n, p, hi):
    edges = []
    for i in range(n):
        for j in range(i+1, n):
            if rng.random() < p:
                u, v = (i, j) if rng.random() < .5 else (j, i)
                edges.append((u, v, rng.randint(1, hi)))
    rng.shuffle(edges)
    return edges


def local():
    manifest = json.loads((HERE/'manifest.json').read_text())
    assert digest(SOURCE.read_bytes()) == manifest['source_sha256'], 'run build first'
    try:
        import networkx as nx
    except ImportError:
        nx = None
    rng = random.Random(20261113)
    with tempfile.TemporaryDirectory() as tmp:
        exe = Path(tmp)/'sol'
        subprocess.run(['g++-14', '-std=c++17', '-O2', str(SOURCE), '-o', str(exe)], check=True)

        def run(n, edges):
            text = f'{n} {len(edges)}\n' + ''.join(f'{u} {v} {w}\n' for u, v, w in edges)
            start = time.perf_counter()
            out = subprocess.run([str(exe)], input=text, capture_output=True, text=True,
                                 check=True).stdout
            return out, time.perf_counter()-start

        def reference(n, edges):
            g = nx.Graph()
            g.add_nodes_from(range(n))
            g.add_weighted_edges_from(edges)
            return sum(g[u][v]['weight'] for u, v in nx.max_weight_matching(g))

        small = 0
        for _ in range(1500):
            n = rng.randint(1, 13)
            edges = random_graph(rng, n, rng.uniform(0.05, 1.0), rng.choice([1, 3, 10, 1000000]))
            out, _ = run(n, edges)
            _, total = check(n, edges, out)
            assert total == brute(n, edges), 'small case differs from brute force'
            small += 1
        print(f'local: {small} small cases match the exact answer (bitmask DP)')
        cases = [(rng.randint(20, 120), rng.uniform(0.02, 1.0), rng.choice([1, 3, 1000000]))
                 for _ in range(40)]
        cases += [(500, 1.0, 1000000), (500, 1.0, 3), (500, 0.01, 1000000), (499, 0.3, 1000000),
                  (500, 0.004, 10), (1, 0.0, 1)]
        for n, p, hi in cases:
            edges = random_graph(rng, n, p, hi)
            out, sec = run(n, edges)
            k, total = check(n, edges, out)
            if nx is not None:
                start = time.perf_counter()
                want = reference(n, edges)
                ref_sec = time.perf_counter()-start
                assert total == want, f'n={n}: got {total}, networkx {want}'
            if n >= 499 or n == 1:
                note = f'networkx {ref_sec:.1f}s' if nx is not None else 'validity only'
                print(f'   n={n} m={len(edges)} w<={hi} |M|={k} W={total} {sec:.3f}s ({note})')
        print(f'local: {len(cases)} larger cases OK',
              '(weights equal to networkx.max_weight_matching)' if nx is not None else '(validity only)')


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
