#!/usr/bin/env python3
"""Library Checker の Eulerian Trail (Undirected / Directed) を検証する。

python3 verify.py build
python3 verify.py local /path/to/library-checker-problems
python3 verify.py submit   # 匿名で公開提出。同じソースは再提出しない。
"""
import hashlib
import importlib.util
import json
from pathlib import Path
import sys
import tempfile

HERE = Path(__file__).resolve().parent
LIB = HERE.parent.parent
HEADER = 'eulerian-trail.cpp'

MAIN = r'''
#include <iostream>

void print(const std::vector<int>& a) {
    for (int i = 0; i < (int)a.size(); ++i) {
        if (i) std::cout << ' ';
        std::cout << a[i];
    }
    std::cout << '\n';
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    std::cin >> t;
    while (t--) {
        int n, m;
        std::cin >> n >> m;
        std::vector<std::pair<int, int>> edges(m);
        for (auto& [u, v] : edges) std::cin >> u >> v;
        std::vector<int> ids;
        auto path = eulerian_trail(n, edges, DIRECTED, &ids);
        if (path.empty()) {
            std::cout << "No\n";
        } else {
            std::cout << "Yes\n";
            print(path);
            print(ids);
        }
    }
}
'''


def build():
    header = (LIB / HEADER).read_bytes()
    tasks = []
    for key, directed in [('undirected', 'false'), ('directed', 'true')]:
        source = header + MAIN.replace('DIRECTED', directed).encode()
        filename = key + '.cpp'
        (HERE / filename).write_bytes(source)
        tasks.append(dict(key=key, problem='eulerian_trail_' + key, lang='cpp17',
                          source=filename, source_sha256=hashlib.sha256(source).hexdigest(),
                          libraries={HEADER: hashlib.sha256(header).hexdigest()}))
    (HERE / 'manifest.json').write_text(json.dumps(tasks, indent=2) + '\n')


def module(name):
    # 公式テストの生成・判定と，提出済みソースの照合は既存のスクリプトを利用する．
    path = LIB.parent / 'fps-polynomial/tests/library-checker' / (name + '.py')
    spec = importlib.util.spec_from_file_location(name, path)
    obj = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(obj)
    obj.HERE, obj.LIB = HERE, LIB
    return obj


if __name__ == '__main__':
    if sys.argv[1:] == ['build']:
        build()
    elif len(sys.argv) == 3 and sys.argv[1] == 'local':
        with tempfile.TemporaryDirectory() as cache:
            sys.argv = [sys.argv[0], sys.argv[2], '--full', '--cache', cache]
            module('run-local').main()
    elif sys.argv[1:] == ['submit']:
        submit = module('submit')
        submit.RESULT = HERE / 'online-results.json'
        sys.argv = [sys.argv[0]]
        submit.main()
    else:
        raise SystemExit(__doc__)
