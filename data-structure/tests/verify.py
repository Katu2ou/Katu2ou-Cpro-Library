#!/usr/bin/env python3
"""data-structure/ から python3 tests/verify.py で実行する．
Library Checker の公式テストを含める場合は次のように実行する．
  python3 tests/verify.py /path/to/library-checker-problems
生成済みの in/ がなければローカルの公式ジェネレータを使う．
"""
import hashlib
import json
import os
from pathlib import Path
import shlex
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
CXX = shlex.split(os.getenv("CXX", "g++"))
FLAGS = shlex.split(os.getenv("CXXFLAGS", "-std=c++17 -O2 -Wall -Wextra -Wshadow"))


def build(tmp, name):
    exe = tmp / name
    subprocess.run([*CXX, *FLAGS, HERE / (name + ".cpp"), "-o", exe], check=True)
    return exe


def samples(exe, cases):
    for data, expected in cases:
        result = subprocess.check_output([exe], input=data, text=True)
        if result.split() != expected.split():
            raise ValueError((data, result, expected))
    print(f"{exe.name} samples {len(cases)}/{len(cases)} OK", flush=True)


def generate(tmp, root, problem, case):
    for path in (problem / "in" / case, problem / "gen" / case):
        if path.exists():
            return path.read_bytes()
    name, index = Path(case).stem.rsplit("_", 1)
    gen = tmp / ("gen-" + name)
    if not gen.exists():
        # 未生成の checkout でも ../params.h を見つけられるようにする．
        inc = tmp / "gen"
        inc.mkdir(exist_ok=True)
        if not (problem / "params.h").exists():
            import tomllib  # Python 3.11+
            params = tomllib.loads((problem / "info.toml").read_text()).get("params", {})
            (tmp / "params.h").write_text("".join(
                f"#define {key} (long long){v}\n" for key, v in params.items()))
        src = problem / "gen" / (name + ".cpp")
        subprocess.run([*CXX, "-std=c++17", "-O2", "-I", root / "common", "-I", inc,
                        src, "-o", gen], check=True)
    return subprocess.check_output([gen, str(int(index))])


def library_checker(tmp, root, exe):
    problem = root / "data_structure" / exe.name
    # 問題ごとに同名のジェネレータや params.h を分離する．
    tmp = tmp / ("checker-" + exe.name)
    tmp.mkdir()
    hashes = json.loads((problem / "hash.json").read_text())
    cases = sorted(key for key in hashes if key.endswith(".in"))
    if not cases:
        raise ValueError(f"No tests in {problem}")
    for case in cases:
        data = generate(tmp, root, problem, case)
        if hashlib.sha256(data).hexdigest() != hashes[case]:
            raise ValueError(f"Input hash mismatch for {case}")
        result = subprocess.check_output([exe], input=data, timeout=60)
        if hashlib.sha256(result).hexdigest() != hashes[Path(case).stem + ".out"]:
            raise ValueError(f"Output hash mismatch for {case}")
    print(f"Library Checker {exe.name} {len(cases)}/{len(cases)} OK", flush=True)


def main(tmp):
    subprocess.run([build(tmp, "segment-tree-beats-test")], check=True)
    subprocess.run([build(tmp, "rectangle-sum-test")], check=True)
    samples(build(tmp, "abc256-ex"), [
        ("3 5\n2 5 6\n3 1 3\n1 2 3 2\n3 1 2\n2 1 2 3\n3 1 3\n", "13 4 9"),
        ("6 11\n10 3 5 20 6 7\n3 1 6\n1 2 4 3\n3 1 3\n2 1 4 10\n3 3 6\n"
         "1 3 6 2\n2 1 4 5\n3 1 6\n2 1 3 100\n1 2 5 6\n3 1 4\n", "51 12 33 26 132"),
    ])
    exe = build(tmp, "range_chmin_chmax_add_range_sum")
    samples(exe, [("5 7\n1 2 3 4 5\n3 0 5\n2 2 4 100\n3 0 3\n0 1 3 10\n"
                   "3 2 5\n1 2 5 20\n3 0 5\n", "15 106 119 147")])
    static = build(tmp, "rectangle_sum")
    samples(static, [("5 5\n0 0 1\n3 0 10\n1 4 100\n2 2 1000\n3 2 10000\n"
                      "0 0 4 5\n0 0 4 4\n3 0 4 3\n2 0 4 3\n1 2 2 4\n",
                      "11111 11011 10010 11010 0")])
    dynamic = build(tmp, "point_add_rectangle_sum")
    samples(dynamic, [("4 5\n0 0 1\n0 2 10\n2 0 100\n2 2 1000\n"
                       "1 0 0 2 3\n1 0 0 3 3\n0 2 2 10000\n0 1 1 100000\n1 1 1 3 3\n",
                       "11 1111 111000")])
    if len(sys.argv) > 1:
        for target in (static, dynamic, exe):
            library_checker(tmp, Path(sys.argv[1]).resolve(), target)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as d:
        main(Path(d))
