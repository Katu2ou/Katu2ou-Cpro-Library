#!/usr/bin/env python3
"""python3 tests/verify.py [--bench] [--sanitize]．CXX と CXXFLAGS で変更可．"""
import argparse
import os
from pathlib import Path
import shlex
import subprocess
import tempfile

base = Path(__file__).resolve().parent.parent
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--bench', action='store_true', help='分割マトロイド同士の交差を計測')
parser.add_argument('--sanitize', action='store_true', help='AddressSanitizer と UBSan で検査')
args = parser.parse_args()
compiler = shlex.split(os.getenv('CXX', 'clang++' if args.sanitize else 'g++'))
flags = shlex.split(os.getenv('CXXFLAGS','-std=c++17 -O2 -Wall -Wextra -Wshadow'))
if args.sanitize:
    flags += ['-O1', '-g', '-fsanitize=address,undefined', '-fno-sanitize-recover=all',
              '-fno-omit-frame-pointer']
sources = sorted(base.glob('*.cpp'))

with tempfile.TemporaryDirectory() as folder:
    tmp = Path(folder)
    for name in ['regression', 'matroid-test'] + (['benchmark'] if args.bench else []):
        exe = tmp / name
        subprocess.run([*compiler, *flags, '-I',base, base/'tests'/(name+'.cpp'), '-o',exe], check=True)
        subprocess.run([exe], check=True)
    # 各 .cpp を単独で使えることも確認．
    subprocess.run([*compiler, '-std=c++17','-fsyntax-only',*sources], check=True)
    print(f'{len(sources)} standalone files OK', flush=True)
