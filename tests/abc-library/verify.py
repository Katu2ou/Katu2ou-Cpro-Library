#!/usr/bin/env python3
"""C++17 の比較テストと，指定時のみ Library Checker の公式データを実行する．"""
from concurrent.futures import ThreadPoolExecutor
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
ACL = Path(os.environ.get("ACL", Path.home() / "ac-library")).expanduser()
SUITES = ["tree", "data", "graph", "string", "algebra", "math", "monge"]
TASKS = """tree/jump_on_tree
tree/point_set_tree_path_composite_sum_fixed_root
data_structure/staticrmq
data_structure/range_affine_point_get
graph/counting_eulerian_circuits
string/number_of_substrings
number_theory/stern_brocot_tree
number_theory/sum_of_multiplicative_function
polynomial/multipoint_evaluation_on_geometric_sequence
set_power_series/subset_convolution
set_power_series/exp_of_set_power_series
set_power_series/log_of_set_power_series
convolution/min_plus_convolution_convex_arbitrary
string/aho_corasick
data_structure/point_add_range_sum
number_theory/sum_of_floor_of_linear
number_theory/rational_approximation""".split()
MULTIPLE = ["graph/minimum_steiner_tree", "graph/minimum_spanning_tree",
            "graph/biconnected_components", "geo/manhattanmst"]
TASKS += MULTIPLE


def compile_test(tmp, name):
    exe = tmp / name
    subprocess.run([*CXX, *FLAGS, "-UNDEBUG", "-I", ACL, HERE / (name + ".cpp"), "-o", exe], check=True)
    return exe


def stack_flags():
    return ["-Wl,-stack_size,0x8000000"] if sys.platform == "darwin" else []


def prepare(tmp, root, task):
    problem = root / task
    work = tmp / problem.name
    work.mkdir(exist_ok=True)
    inc = work / "gen"
    inc.mkdir(exist_ok=True)
    hashes = json.loads((problem / "hash.json").read_text())
    inputs = {}
    for case in sorted(k for k in hashes if k.endswith(".in")):
        for src in [problem / "in" / case, problem / "gen" / case]:
            if src.exists():
                inputs[case] = src
                break
        else:
            if not (problem / "params.h").exists() and not (work / "params.h").exists():
                import tomllib
                params = tomllib.loads((problem / "info.toml").read_text()).get("params", {})
                (work / "params.h").write_text("".join(
                    f"#define {key} (long long){v}\n" for key, v in params.items()))
            base, seed = Path(case).stem.rsplit("_", 1)
            gen = work / ("gen-" + base)
            if not gen.exists():
                linker = stack_flags() if task == "tree/jump_on_tree" else []
                subprocess.run([*CXX, "-std=c++17", "-O2", *linker, "-I", root / "common", "-I", inc,
                                problem / "gen" / (base + ".cpp"), "-o", gen], check=True)
            inputs[case] = [gen, str(int(seed))]
    if not inputs:
        raise ValueError(task)
    return hashes, inputs


def generator_stack():
    # jump_on_tree の公式ジェネレータは最大 50 万頂点の鎖を再帰 DFS する．
    import resource
    soft, hard = resource.getrlimit(resource.RLIMIT_STACK)
    target = 128 << 20
    if hard != resource.RLIM_INFINITY:
        target = min(target, hard)
    if soft != resource.RLIM_INFINITY and soft < target:
        resource.setrlimit(resource.RLIMIT_STACK, (target, hard))


def official(tmp, root, task, exe):
    hashes, inputs = prepare(tmp, root, task)
    work = tmp / Path(task).name
    if task in MULTIPLE:
        for src, out in [("sol/correct.cpp", "reference"), ("checker.cpp", "judge")]:
            subprocess.run([*CXX, "-std=c++17", "-O2", *stack_flags(), "-I", root / "common",
                            "-I", work, root / task / src, "-o", work / out], check=True)
    for name, source in inputs.items():
        setup = generator_stack if task == "tree/jump_on_tree" and sys.platform == "linux" else None
        data = (source.read_bytes() if isinstance(source, Path)
                else subprocess.check_output(source, preexec_fn=setup))
        if hashlib.sha256(data).hexdigest() != hashes[name]:
            raise ValueError((task, name, "input hash"))
        output = subprocess.check_output([exe, Path(task).name], input=data, timeout=120)
        expected = hashes[Path(name).stem + ".out"]
        if task in MULTIPLE:
            # 最適解が一意でない場合は，公式解のハッシュを検査した上で公式 checker に渡す．
            setup = generator_stack if sys.platform == "linux" else None
            ref = subprocess.check_output([work / "reference"], input=data, preexec_fn=setup)
            if hashlib.sha256(ref).hexdigest() != expected:
                raise ValueError((task, name, "reference hash"))
            for path, content in [("in", data), ("out", output), ("ans", ref)]:
                (work / path).write_bytes(content)
            check = subprocess.run([work / "judge", "in", "out", "ans"], cwd=work, capture_output=True)
            if check.returncode:
                raise ValueError((task, name, check.stderr))
        elif hashlib.sha256(output).hexdigest() != expected:
            raise ValueError((task, name, "output hash", output[:100]))
    print(f"{task} {len(inputs)}/{len(inputs)} OK", flush=True)


def main(tmp):
    def run(name):
        subprocess.run([compile_test(tmp, name)], check=True)

    with ThreadPoolExecutor(2) as pool:
        list(pool.map(run, SUITES))
    if len(sys.argv) > 1:
        root = Path(sys.argv[1]).resolve()
        exe = compile_test(tmp, "checker")
        for task in TASKS:
            official(tmp, root, task, exe)


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as directory:
        main(Path(directory))
