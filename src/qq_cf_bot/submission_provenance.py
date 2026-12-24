"""Identify editorial validation by exact run identity, including legacy hashes.

This module is also used by OJ Wall so progress snapshots use the same rules.
"""
import hashlib
import json
from functools import lru_cache
from pathlib import Path


class SubmissionProvenance:
    def __init__(self, path=None):
        path = path or Path(__file__).with_name('catalog') / 'editorial_validation_submissions.json'
        data = json.loads(Path(path).read_text(encoding='utf-8'))
        self.records = {(r['platform'], str(r['submission_id'])): r for r in data['submissions']}
        self.revision = hashlib.sha256(json.dumps(data, sort_keys=True, ensure_ascii=False).encode()).hexdigest()

    def validation(self, platform, remote_id):
        return self.records.get((platform, str(remote_id)))

    @lru_cache(maxsize=256)
    def fingerprints(self, platform, handle):
        # regional_evidence historically stores only this hash, not the run ID.
        return {hashlib.sha256(json.dumps([platform, handle, sid], ensure_ascii=False).encode()).hexdigest(): r
                for (oj, sid), r in self.records.items() if oj == platform}

    def evidence_validation(self, row):
        return self.fingerprints(row['platform'], row['handle']).get(row['fingerprint'])

    def annotate(self, row):
        validation = self.evidence_validation(row)
        return {**dict(row), 'purpose': 'editorial_validation' if validation else 'practice',
                'countsTowardProgress': not bool(validation),
                'submissionId': validation['submission_id'] if validation else None}
