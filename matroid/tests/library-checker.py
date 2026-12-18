#!/usr/bin/env python3
"""python3.12 tests/library-checker.py /path/to/library-checker-problems [assignment|bipartitematching]
公式入力と正答のハッシュを確認し，出力の異なる最適解は公式 checker で判定する．"""
import hashlib
import json
import os
from pathlib import Path
import shlex
import subprocess
import sys
import tempfile
import time
import tomllib

HERE = Path(__file__).resolve().parent
ROOT = Path(sys.argv[1]).resolve()
CXX = shlex.split(os.environ.get('CXX', 'g++'))


def check(tmp, task):
    base = ROOT / 'graph' / task
    hashes = json.loads((base/'hash.json').read_text())
    inc = tmp / 'include'
    inc.mkdir()
    params = tomllib.loads((base/'info.toml').read_text())['params']
    (tmp/'params.h').write_text(''.join(f'#define {k} (long long){v}\n' for k,v in params.items()))

    def build(src, name):
        exe = tmp / name
        if not exe.exists():
            subprocess.run([*CXX, '-O2', '-std=c++17', '-I', ROOT/'common', '-I', inc,
                            src, '-o', exe], check=True)
        return exe

    solver = build(HERE/(task+'.cpp'), 'solve')
    ref = build(base/'sol/correct.cpp', 'ref')
    checker = build(base/'checker.cpp', 'judge')
    cases = sorted(k for k in hashes if k.endswith('.in'))
    if not cases:
        raise RuntimeError('no official cases')
    for case in cases:
        stem = Path(case).stem
        name, seed = stem.rsplit('_', 1)
        data = next((p.read_bytes() for p in (base/'in'/case,base/'gen'/case) if p.exists()), None)
        if data is None:
            gen = build(base/'gen'/(name+'.cpp'), 'gen-'+name)
            data = subprocess.check_output([gen, str(int(seed))])
        expected = subprocess.check_output([ref], input=data)
        for label,blob in ((case,data),(stem+'.out',expected)):
            if hashlib.sha256(blob).hexdigest() != hashes[label]:
                raise ValueError('hash mismatch: '+label)
        start = time.monotonic()
        actual = subprocess.check_output([solver], input=data)
        elapsed = time.monotonic()-start
        paths = [tmp/'input',tmp/'output',tmp/'answer']
        for p,blob in zip(paths,[data,actual,expected]):
            p.write_bytes(blob)
        res = subprocess.run([checker,*paths], capture_output=True, text=True)
        if res.returncode:
            raise RuntimeError(f'{case} {res.stdout} {res.stderr}')
        print(f'{task} {case} OK ({elapsed:.2f}s)',flush=True)
    print(f'{task} {len(cases)}/{len(cases)} OK',flush=True)


for task in sys.argv[2:] or ['assignment','bipartitematching']:
    with tempfile.TemporaryDirectory() as folder:
        check(Path(folder),task)
