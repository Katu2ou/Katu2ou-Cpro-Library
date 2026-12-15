#!/usr/bin/env python3
"""Yosupo Judge に匿名で提出する．同じ問題の再提出は行わない．

python3 verification/submit.py                 # 既存の提出の判定取得のみ
python3 verification/submit.py --send name ... # 指定した問題の検証済みソースを公開提出
"""
import argparse
from datetime import datetime, timezone
import fcntl
import hashlib
import json
from pathlib import Path
import time
import urllib.request

HERE = Path(__file__).resolve().parent
RESULT = HERE / 'online.json'
API = 'https://v3.api.judge.yosupo.jp'
FINAL = {'AC', 'WA', 'RE', 'TLE', 'MLE', 'CE', 'OLE', 'IE', 'PE', 'FAIL', 'ICE'}
NAMES = {p['name'] for p in json.loads((HERE / 'problems.json').read_text())['problems']}


def request(path, data=None):
    body = json.dumps(data).encode() if data is not None else None
    req = urllib.request.Request(API + path, data=body, headers={
        'Content-Type': 'application/json', 'User-Agent': 'katu2ou-library-verification/1.0'})
    with urllib.request.urlopen(req, timeout=60) as stream:
        return json.load(stream)


def save():
    tmp = RESULT.with_suffix('.tmp')
    tmp.write_text(json.dumps(records, indent=2, sort_keys=True) + '\n')
    tmp.replace(RESULT)


def read_source(name):
    if name not in NAMES:
        raise ValueError(name)
    test = json.loads((HERE / 'local.json').read_text())[name]
    src = HERE.parent / (name + '.cpp')
    if src.is_symlink() or not test['cases'] or test['problem'] != name:
        raise ValueError(name)
    source = src.read_bytes()
    if hashlib.sha256(source).hexdigest() != test['sha256']:
        raise ValueError('Run check.py again for ' + name)
    return test, source.decode()


def send(name):
    if name in records:
        return
    test, source = read_source(name)
    item = records[name] = dict(status='UNKNOWN', sha256=test['sha256'], lang=test['lang'],
                                anonymous=True, started_at=datetime.now(timezone.utc).isoformat())
    # 通信が途切れた場合にも，同じ問題を自動で再送しない．
    save()
    try:
        response = request('/submit', dict(problem=name, lang=test['lang'], source=source,
                                            tle_knockout=True))
        sid = int(response['id'])
    except Exception as exc:
        item['error'] = str(exc)
        save()
        raise
    item.update(id=sid, url=f'https://judge.yosupo.jp/submission/{sid}', status='WJ')
    save()
    print('SUBMITTED', name, item['url'], flush=True)


def poll(name):
    item = records[name]
    try:
        answer = request('/submissions/' + str(item['id']))
    except Exception as exc:
        print('POLL_RETRY', name, str(exc), flush=True)
        return
    overview = answer['overview']
    if (overview['problem_name'] != name or overview['id'] != item['id'] or
            hashlib.sha256(answer['source'].encode()).hexdigest() != item['sha256']):
        raise RuntimeError('Source or problem mismatch: ' + name)
    item.update(status=overview['status'], source_verified=True)
    if item['status'].upper() in FINAL:
        item.update(time=overview['time'], memory=overview['memory'],
                    cases=len(answer.get('case_results', [])))
        print(item['status'], name, item['url'], flush=True)
    save()


def run():
    while True:
        pending = [k for k, r in records.items() if 'id' in r and r['status'].upper() not in FINAL]
        queue = [k for k in args.send if k not in records]
        if args.queue:
            for name, sha in json.loads(args.queue.read_text()).items():
                if name not in records and name not in queue and read_source(name)[0]['sha256'] == sha:
                    queue.append(name)
        if queue and len(pending) < 2:
            send(queue[0])
        elif not pending:
            break
        time.sleep(6)
        for name in pending:
            poll(name)
    print('Recorded', len(records), 'problems', flush=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--send', nargs='+', default=[])
    parser.add_argument('--queue', type=Path, help='承認済みの問題 ID と SHA-256 の JSON')
    args = parser.parse_args()
    with (HERE / '.lock').open('a') as lock:
        fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
        records = json.loads(RESULT.read_text()) if RESULT.exists() else {}
        run()
