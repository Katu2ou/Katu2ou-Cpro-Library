#!/usr/bin/env python3
"""convex/ で python3 tests/verify.py を実行する．
Library Checker の公式テストも使う場合は生成後にディレクトリを指定する．
  python3 /path/to/library-checker-problems/generate.py -p min_plus_convolution_convex_arbitrary min_plus_convolution_convex_convex
  python3 tests/verify.py /path/to/library-checker-problems
  python3 /path/to/library-checker-problems/generate.py -p line_add_get_min segment_add_get_min
  python3 tests/verify.py /path/to/library-checker-problems --cht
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


def build(tmp, name):
    exe = tmp / name
    flags = shlex.split(os.getenv("CXXFLAGS", "-std=c++17 -O2 -Wall -Wextra -Wshadow"))
    subprocess.run([os.getenv("CXX", "g++"), *flags, str(HERE / (name + ".cpp")),
                    "-o", str(exe)], check=True)
    return exe


def atcoder(tmp, name, samples):
    exe = build(tmp, name)
    for data, expected in samples:
        answer = subprocess.check_output([exe], input=data, text=True).strip()
        if answer != expected:
            raise ValueError((data, answer, expected))
    print(f"AtCoder {name}: {len(samples)}/{len(samples)} OK", flush=True)


def library_checker(tmp, root, cht_only=False):
    if cht_only:
        tasks = [("data_structure", name, name)
                 for name in ("line_add_get_min", "segment_add_get_min")]
    else:
        tasks = [("convolution", name, "min-plus") for name in
                 ("min_plus_convolution_convex_arbitrary", "min_plus_convolution_convex_convex")]
    for category, name, source in tasks:
        base = root / category / name
        if not (tmp / source).exists():
            build(tmp, source)
        exe = tmp / source
        hashes = json.loads((base / "hash.json").read_text())
        cases = sorted(key for key in hashes if key.endswith(".in"))
        if not cases:
            raise ValueError(f"No tests in {base}")
        for case in cases:
            src = base / "in" / case
            expected = base / "out" / (src.stem + ".out")
            for path in (src, expected):
                if hashlib.sha256(path.read_bytes()).hexdigest() != hashes[path.name]:
                    raise ValueError(f"hash mismatch: {path}")
            actual = tmp / "actual.txt"
            with src.open("rb") as fin, actual.open("wb") as fout:
                subprocess.run([exe], stdin=fin, stdout=fout, check=True, timeout=60)
            res = subprocess.run([base / "checker", src, actual, expected],
                                 capture_output=True, text=True)
            if res.returncode:
                raise RuntimeError(f"{case}: {res.stdout}{res.stderr}")
        print(f"{name}: {len(cases)}/{len(cases)} OK", flush=True)


if __name__ == "__main__":
    if len(sys.argv) > 3 or (len(sys.argv) == 3 and sys.argv[2] != "--cht"):
        raise SystemExit(__doc__)
    with tempfile.TemporaryDirectory() as folder:
        work = Path(folder)
        if len(sys.argv) == 3:
            library_checker(work, Path(sys.argv[1]).resolve(), cht_only=True)
            sys.exit(0)
        subprocess.run([build(work, "convex-test")], check=True)
        subprocess.run([build(work, "monge-d-edge-test")], check=True)
        subprocess.run([build(work, "slope-trick-test")], check=True)
        subprocess.run([build(work, "monotone-cht-test")], check=True)
        subprocess.run([build(work, "cht-test")], check=True)
        frog_samples = [
            ("5 6\n1 2 3 4 5\n", "20"),
            ("2 1000000000000\n500000 1000000\n", "1250000000000"),
            ("8 5\n1 3 4 5 10 11 12 13\n", "62"),
        ]
        atcoder(work, "dp-z", frog_samples)
        atcoder(work, "dp-z-cht", frog_samples)
        # 区間の端にしか重みがない場合も含め，出力前に選択位置を検証する．
        atcoder(work, "abc355-g", [
            ("5 2\n1 1 1 1 1\n", "3"),
            ("5 1\n0 0 1 0 0\n", "0"),
            ("1 1\n100\n", "0"),
            ("8 4\n5 0 0 0 0 0 0 6\n", "0"),
            ("6 3\n1 9 2 8 4 7\n", "7"),
            ("50000 1\n" + "2 " * 49999 + "2\n", "1250000000"),
        ])
        atcoder(work, "abc289-g", [
            ("5 4\n100 200 300 400 500\n120 370 470 80\n", "1280 2350 2850 1140"),
            ("4 4\n0 2 10 2\n13 13 0 4\n", "52 52 10 18"),
            ("12 15\n16 592 222 983 729 338 747 61 451 815 838 281\n"
             "406 319 305 519 317 590 507 946 365 5 673 478 340 176 2\n",
             "6280 5466 5382 7410 5454 8120 7290 11680 5870 3670 8950 7000 5620 4608 3655"),
            ("5 5\n" + (" ".join(["1000000000"] * 5) + "\n") * 2,
             " ".join(["10000000000"] * 5)),
        ])
        atcoder(work, "abc127-f", [
            ("4\n1 4 2\n2\n1 1 -8\n2\n", "4 2\n1 -3"),
            ("4\n" + "1 -1000000000 1000000000\n" * 3 + "2\n", "-1000000000 3000000000"),
        ])
        atcoder(work, "abc217-h", [
            ("3\n1 0 3\n3 1 0\n4 0 6\n", "7"),
            ("3\n1 0 1\n6 1 1\n8 0 -1\n", "0"),
            ("5\n1 0 1000000000\n2 1 -1000000000\n3 0 1000000000\n"
             "4 1 -1000000000\n5 0 1000000000\n", "4999999997"),
        ])
        if len(sys.argv) == 2:
            library_checker(work, Path(sys.argv[1]).resolve())
