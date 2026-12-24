"""Build the exact-run exclusion list from the recorded editorial judge reports."""
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1] / 'src/qq_cf_bot/catalog'


def build():
    catalog = json.loads((ROOT / 'regionals.json').read_text())
    problems = {p['id']: p for c in catalog['contests'] for p in c['problems']}
    records = {}

    def add(contest, letter, row, source):
        sid = str(row['submission_id'])
        pid = contest + ':' + letter
        key = 'qoj:' + str(problems[pid]['qoj_id'])
        record = {'platform': 'qoj', 'submission_id': sid, 'problem_key': key,
                  'problem_id': pid, 'purpose': 'editorial_validation', 'reports': []}
        old = records.setdefault(sid, record)
        assert old['problem_key'] == key, sid
        if source not in old['reports']:
            old['reports'].append(source)

    for name in ('regional_nanjing_2026_code_validation.json',
                 'regional_2026_online_validation.json',
                 'regional_three_sites_2026_online_validation.json',
                 'regional_editorial_validation_xiamen_2026.json',
                 'regional_2026_completion_online_validation_20261208.json',
                 'regional_editorial_validation_shanghai_2026.json'):
        report = json.loads((ROOT / name).read_text())
        contests = report.get('contests') or {report.get('contest') or report['contest_id']: report['online']}
        for contest, rows in contests.items():
            for letter, row in rows.items():
                add(contest, letter, row, name)
        for row in report.get('history', []):
            add(row.get('contest') or report['contest'], row['letter'], row, name)
    return {'schema_version': 1, 'description': 'Exact QOJ runs submitted by Codex to validate editorials; retained as records, excluded from personal practice progress.',
            'submissions': [records[sid] for sid in sorted(records, key=int)]}


if __name__ == '__main__':
    result = build()
    (ROOT / 'editorial_validation_submissions.json').write_text(
        json.dumps(result, ensure_ascii=False, indent=2) + '\n', encoding='utf-8')
    print(f"Recorded {len(result['submissions'])} editorial validation submissions.")
