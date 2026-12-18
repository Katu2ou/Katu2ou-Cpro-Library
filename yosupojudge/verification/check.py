#!/usr/bin/env python3
"""Compile single-file answers and check official sample cases.
python3 verification/check.py /path/to/library-checker-problems [problem ...]
Pass --full to also generate and test every official case for the selected problems.
"""
# [関数の引数と返り値]
# digest(path) は path のファイル全体の SHA-256 を 16 進文字列で返す．
# compile_cpp(source, dest, *options) は追加オプション付きで source をコンパイルして dest に保存する．
#   返り値は None．失敗時は例外を送出する．
# cases_for(obj, problem, tmp) は問題設定 obj と問題ディレクトリ problem から入力ファイルのパスを順に生成する．
#   --full 時の一時生成先は tmp．生成したファイルは次の反復で削除する．
# check(name, tmp) は問題 ID name の解答を作業用ディレクトリ tmp で検証して結果を記録する．
#   返り値は None．キャッシュが有効な場合は省略し，失敗時は例外を送出する．
# run(name) は一時ディレクトリを用意して check を呼び，正常終了なら True，例外時は False を返す．

import argparse
from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys
import threading
from tempfile import TemporaryDirectory

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
CXX = os.getenv('CXX', 'g++')
NAMES = {p['name'] for p in json.loads((HERE / 'problems.json').read_text())['problems']}


def digest(path):
    with path.open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()


def compile_cpp(source, dest, *options):
    subprocess.run([CXX, '-std=c++17', '-O2', *options, source, '-o', dest],
                   check=True, timeout=240)


def cases_for(obj, problem, tmp):
    import generate
    if not args.full:
        yield from sorted((problem / 'gen').glob('*.in'))
        return
    # 公式生成器の各シードを順に処理し，大きなケースをディスクに蓄積しない．
    generator = tmp / 'generator'
    for group in obj.config['tests']:
        source = group['name']
        if source.endswith('.cpp'):
            compile_cpp(problem / 'gen' / source, generator, '-I', upstream / 'common')
        for i in range(group['number']):
            name = generate.casename(source, i) + '.in'
            if source.endswith('.in'):
                yield problem / 'gen' / name
            elif source.endswith('.cpp'):
                case = tmp / name
                with case.open('wb') as out:
                    subprocess.run([generator, str(i)], stdout=out, check=True, timeout=180)
                yield case
                case.unlink()
            else:
                raise ValueError('Unsupported case type ' + source)


def check(name, tmp):
    import generate
    source = ROOT / (name + '.cpp')
    sha = digest(source)
    prior = results.get(name)
    cached = prior and prior['sha256'] == sha and prior['upstream'] == commit
    if cached and not args.force and (not args.full or prior['full']):
        return
    problem = upstream / folders[name]
    obj = generate.Problem(upstream, problem)
    hashes = json.loads((problem / 'hash.json').read_text())
    sol = tmp / 'sol'
    actual = tmp / 'actual'
    compile_cpp(source, sol)
    obj.generate_params_h()
    count = 0
    for case in cases_for(obj, problem, tmp):
        count += 1
        if digest(case) != hashes[case.name]:
            raise RuntimeError('input hash mismatch ' + case.name)
        out_name = case.stem + '.out'
        with case.open('rb') as inp, actual.open('wb') as out:
            subprocess.run([sol], stdin=inp, stdout=out, check=True, timeout=90)
        if digest(actual) == hashes[out_name]:
            continue
        ref, expected, checker = tmp / 'ref', tmp / 'expected', tmp / 'checker'
        if not ref.exists():
            compile_cpp(problem / 'sol/correct.cpp', ref, '-I', upstream / 'common')
        with case.open('rb') as inp, expected.open('wb') as out:
            subprocess.run([ref], stdin=inp, stdout=out, check=True, timeout=180)
        if actual.stat().st_size + expected.stat().st_size < 8_000_000:
            if actual.read_bytes().split() == expected.read_bytes().split():
                continue
        if not checker.exists():
            compile_cpp(obj.checker, checker, '-I', upstream / 'common')
        subprocess.run([checker, case, actual, expected], check=True, timeout=180)
    if count == 0 or (args.full and count != sum(k.endswith('.in') for k in hashes)):
        raise RuntimeError('Incomplete case list')
    if sha != digest(source):
        raise RuntimeError('source changed during testing')
    if not (cached and prior['full'] and not args.full):
        with log_lock:
            results[name] = dict(problem=name, sha256=sha, lang='cpp17', upstream=commit,
                                 full=args.full, cases=count)
            temp = log.with_suffix('.tmp')
            temp.write_text(json.dumps(results, indent=2, sort_keys=True) + '\n')
            temp.replace(log)
    print('PASS', name, count, flush=True)


def run(name):
    try:
        with TemporaryDirectory() as tmp:
            check(name, Path(tmp))
        return True
    except Exception as error:
        print('FAIL', name, error, flush=True)
        return False


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('upstream', type=Path)
    parser.add_argument('names', nargs='*')
    parser.add_argument('--jobs', type=int, default=2)
    parser.add_argument('--full', action='store_true')
    parser.add_argument('--force', action='store_true')
    args = parser.parse_args()
    upstream = args.upstream.resolve()
    sys.path.insert(0, str(upstream))
    folders = {p.parent.name: p.parent.relative_to(upstream) for p in upstream.glob('*/*/info.toml')}
    commit = subprocess.check_output(['git', '-C', upstream, 'rev-parse', 'HEAD'], text=True).strip()
    names = sorted(set(args.names) if args.names else {p.stem for p in ROOT.glob('*.cpp')})
    if set(names) - NAMES:
        raise SystemExit('Unknown problems: ' + str(set(names) - NAMES))
    log = HERE / 'local.json'
    results = json.loads(log.read_text()) if log.exists() else {}
    log_lock = threading.Lock()
    with ThreadPoolExecutor(args.jobs) as pool:
        passed = sum(pool.map(run, names))
    print('OK', passed, '/', len(names))
    sys.exit(passed != len(names))
