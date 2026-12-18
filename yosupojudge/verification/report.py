#!/usr/bin/env python3
"""検証記録をソースと照合し，問題へのリンクと提出結果を README.md にまとめる．"""
# [関数の引数と返り値]
# read(name) はこのディレクトリの JSON ファイル name を読み，辞書などの Python の値に変換して返す．
# without_function_notes(code) はソースのバイト列から冒頭の関数解説だけを除いたバイト列を返す．
#   解説がなければ元の code を返す．ローカル検証時・提出時のハッシュとの照合に使う．
# render() は全解答と検証記録を照合し，(README の本文, 全問の AC とソースの一致を確認できたか) を返す．
#   記録に矛盾があるときは ValueError を送出する．

import argparse
from collections import Counter
import hashlib
import json
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
JUDGE = 'https://judge.yosupo.jp'
CATEGORIES = {
    'sample': 'サンプル',
    'data_structure': 'データ構造',
    'graph': 'グラフ',
    'tree': '木',
    'string': '文字列',
    'geo': '幾何',
    'number_theory': '整数論',
    'big_integer': '多倍長整数',
    'convolution': '畳み込み',
    'polynomial': '多項式と形式的冪級数',
    'set_power_series': '集合冪級数',
    'linear_algebra': '線形代数',
    'enumerative_combinatorics': '数え上げ',
    'other': 'その他',
}


def read(name):
    return json.loads((HERE / name).read_text())


def without_function_notes(code):
    header, sep, body = code.partition(b'*/')
    prefix, marker, notes = header.partition('\n    [関数の引数と返り値]\n'.encode())
    if not code.startswith(b'/*') or not sep or not marker:
        return code
    # 行継続でコメント境界が変わり得る場合は，元のファイル全体をそのまま照合する．
    if b'\\' in notes or b'??/' in notes:
        return code
    return prefix + sep + body


def render():
    problems = read('problems.json')['problems']
    online = read('online.json')
    names = {p['name'] for p in problems}
    if len(names) != len(problems) or set(online) - names:
        raise ValueError('Problem list mismatch')
    if {p.stem for p in ROOT.glob('*.cpp')} != names:
        raise ValueError('Unexpected or missing solution files')
    if set(p['category'] for p in problems) != set(CATEGORIES):
        raise ValueError('Category list mismatch')
    local = read('local.json')
    if set(local) != names:
        raise ValueError('Local log mismatch')
    revisions = {r['upstream'] for r in local.values()}
    if len(revisions) != 1:
        raise ValueError('Inconsistent test revisions')
    revision = revisions.pop()
    statuses = Counter()
    submission_ids = set()
    edits = read('comment_edits.json')
    updated = []
    comments = []
    for name in sorted(names):
        code = (ROOT / (name + '.cpp')).read_bytes()
        digest = hashlib.sha256(code).hexdigest()
        # 解説の追記前と追記後のどちらで検証した場合も，該当する版の全バイトを照合する．
        original = without_function_notes(code)
        original_digest = hashlib.sha256(original).hexdigest()
        test = local[name]
        if (test['problem'] != name or test['sha256'] not in (digest, original_digest)
                or test['cases'] <= 0):
            raise ValueError('Missing local verification for ' + name)
        if not code.startswith(b'/*') or (JUDGE + '/problem/' + name).encode() not in code[:2048]:
            raise ValueError('Missing header for ' + name)
        if name not in online:
            continue
        item = online[name]
        if not item['anonymous'] or item['lang'] != test['lang']:
            raise ValueError('Unexpected submission for ' + name)
        if item['sha256'] not in (digest, original_digest):
            if name in edits:
                # 冒頭のコメントだけを提出時の表記に戻し，ファイル全体のハッシュを照合する．
                header, sep, body = original.partition(b'*/')
                before = edits[name]['before'].encode()
                after = edits[name]['after'].encode()
                if not sep or header.count(after) != 1 or b'*/' in before:
                    raise ValueError('Invalid comment edit for ' + name)
                previous = header.replace(after, before, 1) + sep + body
                if hashlib.sha256(previous).hexdigest() != item['sha256']:
                    raise ValueError('Non-comment change for ' + name)
                comments.append(name)
            else:
                updated.append(name)
        statuses[item['status']] += 1
        if 'id' not in item:
            continue
        sid = item['id']
        if sid in submission_ids or item['url'] != f'{JUDGE}/submission/{sid}':
            raise ValueError('Submission ID mismatch for ' + name)
        submission_ids.add(sid)
        if item['status'] == 'AC' and not item.get('source_verified'):
            raise ValueError('Source comparison missing for ' + name)

    n = len(names)
    count = len(submission_ids)
    ac = statuses['AC']
    complete = ac == count == n and not updated and set(comments) == set(edits)
    judged = sum(r['cases'] for r in online.values() if r['status'] == 'AC')
    tests = sum(r['cases'] for r in local.values())
    full = sum(r['full'] for r in local.values())
    upstream = 'https://github.com/yosupo06/library-checker-problems/tree/' + revision
    lines = [
        '# Library Checker 解答集',
        '',
        f'[公式問題一覧](https://v3.api.judge.yosupo.jp/problems) の {n} 問を収録しています。',
        f'匿名で {count} 問に各 1 回提出し、**{ac} 問で AC** を確認しました。'
        f'AC になった提出のテストは合計 {judged:,} ケースです。',
        f'手元では全 {n} 問の公式サンプルを含む {tests:,} ケースを検証しました。'
        f'このうち {full} 問は公式の全ケースを手元でも実行しています。',
        '',
        '## 使い方',
        '',
        'ファイル名は問題 URL の末尾にある ID に `.cpp` を付けたものです。'
        'どのファイルも単体でコンパイルできます。'
        '冒頭のコメントでアルゴリズムと使い方を確認でき、末尾付近の `main` が呼び出し例になっています。',
        '',
        '```sh',
        'g++ -std=c++17 -O2 convolution_mod.cpp -o /tmp/yosupo-convolution',
        "printf '3 2\\n1 2 3\\n4 5\\n' | /tmp/yosupo-convolution",
        '```',
        '',
        'この例の出力は `4 13 22 15` です。GCC の拡張機能を使う実装があります。'
        '大きな木やグラフで深い再帰を使う場合は、実行環境のスタック上限に注意してください。',
        '',
        '## 検証記録',
        '',
        '問題名は問題文、ファイル名はソース、判定は匿名提出の詳細にリンクしています。'
        '提出後に取得したソースの SHA-256 と提出時のハッシュを照合しています。',
        '',
        '- [問題 ID と分野](verification/problems.json)',
        '- [ローカル検証の記録](verification/local.json)',
        '- [提出 ID、判定、実行時間、メモリ使用量、SHA-256](verification/online.json)',
        f'- [検証に使用した公式テストとチェッカー]({upstream})',
        '',
        '`verification/check.py` は公式問題リポジトリのパスと問題 ID を指定して実行します。'
        '問題 ID を省略すると全問が対象です。`--full` で生成ケースも含め、`--force` でキャッシュを無視できます。'
        'Python 3.12 と公式問題リポジトリの依存パッケージを使用します。',
        '',
        '```sh',
        'python3.12 verification/check.py /path/to/library-checker-problems convolution_mod --force',
        'python3.12 verification/report.py --check',
        '```',
        '',
        '`verification/submit.py` は引数なしでは判定待ちの結果だけを更新します。'
        '提出記録のある問題は再送しません。通信エラーで提出の成否が不明な場合も記録を残します。',
        '',
        '## 実装の出典',
        '',
        'katu2ou の既存実装を利用したファイルには、元のライブラリ名を記しています。'
        '外部の実装を移植したファイルには、冒頭の「移植元」に参照先とライセンスを示しています。',
        '',
        '- [suisen-cp/cp-library-cpp](https://github.com/suisen-cp/cp-library-cpp) と '
        '[AtCoder Library](https://github.com/atcoder/ac-library) は CC0-1.0 です。',
        '- [hitonanode/cplib-cpp](https://github.com/hitonanode/cplib-cpp) は MIT License です。',
        f'- [Library Checker の公開実装]({upstream}) は Apache License 2.0 です。',
        '',
    ]
    if comments:
        lines += [f'† の {len(comments)} 問は AC 後に冒頭の数式コメントの表記を直しました。'
                  '[修正記録](verification/comment_edits.json) から提出時の表記を復元し、'
                  '実装が提出時と一致することを確認しています。', '']
    if updated:
        lines += ['提出後に修正したファイルには「修正済み」と記しています。判定は提出時点のものです。', '']
    for category, label in CATEGORIES.items():
        group = sorted((p for p in problems if p['category'] == category), key=lambda p: p['name'])
        lines += [f'## {label}（{len(group)} 問）', '',
                  '| 問題 | コード | 匿名提出 |', '| --- | --- | --- |']
        for p in group:
            name = p['name']
            title = p['title'].replace('|', r'\|')
            item = online.get(name, {})
            status = item.get('status', '未提出')
            if item.get('url'):
                status = f"[{status}]({item['url']})"
            if name in comments:
                status += ' †'
            if name in updated:
                status += '（修正済み）'
            lines.append(f'| [{title}]({JUDGE}/problem/{name}) | [`{name}.cpp`]({name}.cpp) | {status} |')
        lines += ['']
    print(f'{n} sources, {tests} local cases, {count} submissions, {ac} AC')
    return '\n'.join(lines), complete


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--check', action='store_true', help='全問 AC と一覧の一致を確認する')
    args = parser.parse_args()
    document, complete = render()
    path = ROOT / 'README.md'
    if args.check:
        if not complete or path.read_text() != document:
            raise SystemExit('Missing AC, modified source, or outdated README.md')
    else:
        path.write_text(document)
