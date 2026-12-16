#!/usr/bin/env python3
"""生成済みの library-checker-problems を使ってローカルで検証する．
python3 /path/to/library-checker-problems/generate.py -p min_cost_b_flow bipartitematching assignment
python3 tests/verify.py /path/to/library-checker-problems ~/ac-library
"""
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent


def verify(lc, acl, tmp, problem):
    base = lc / 'graph' / problem
    hashes = json.loads((base / 'hash.json').read_text())
    inputs = sorted(name for name in hashes if name.endswith('.in'))
    assert inputs
    exe = tmp / problem
    cmd = [os.getenv('CXX', 'g++'), '-std=c++17', '-O2', '-Wall', '-Wextra', '-Wshadow', '-I', str(acl)]
    if sys.platform == 'darwin':
        cmd.append('-Wl,-stack_size,0x4000000')  # ACL の再帰 DFS で長い増加路を通る場合
    subprocess.run([*cmd, str(HERE / (problem + '.cpp')), '-o', str(exe)], check=True)

    actual = tmp / 'actual.txt'
    for name in inputs:
        src = base / 'in' / name
        expected = base / 'out' / (src.stem + '.out')
        for path in (src, expected):
            if hashlib.sha256(path.read_bytes()).hexdigest() != hashes[path.name]:
                raise ValueError(f'hash mismatch: {path}')
        with src.open('rb') as fin, actual.open('wb') as fout:
            subprocess.run([exe], stdin=fin, stdout=fout, check=True, timeout=60)
        result = subprocess.run([base / 'checker', src, actual, expected], capture_output=True, text=True)
        if result.returncode:
            raise RuntimeError(f'{src}: {result.stdout}{result.stderr}')
    print(f'{problem}: {len(inputs)}/{len(inputs)} OK', flush=True)


if __name__ == '__main__':
    if len(sys.argv) != 3:
        raise SystemExit(__doc__)
    with tempfile.TemporaryDirectory() as tmpdir:
        for task in ('min_cost_b_flow', 'bipartitematching', 'assignment'):
            verify(Path(sys.argv[1]).resolve(), Path(sys.argv[2]).resolve(), Path(tmpdir), task)
