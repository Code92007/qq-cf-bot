import importlib.util
import unittest
from pathlib import Path

from qq_cf_bot.submission_provenance import SubmissionProvenance


class SubmissionProvenanceTest(unittest.TestCase):
    def test_registry_matches_recorded_reports_including_failed_validation_runs(self):
        script = Path(__file__).resolve().parents[1] / 'scripts/build_validation_submissions.py'
        spec = importlib.util.spec_from_file_location('build_validation_submissions', script)
        builder = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(builder)
        expected = builder.build()['submissions']
        provenance = SubmissionProvenance()
        self.assertEqual(list(provenance.records.values()), expected)
        self.assertGreaterEqual(len(expected), 90)
        for sid in ('3452286', '3452996', '3453035', '3453081', '3453111'):
            self.assertIsNotNone(provenance.validation('qoj', sid))
        self.assertEqual(provenance.validation('qoj', '3614330')['problem_key'], 'qoj:23663')
        self.assertEqual(provenance.validation('qoj', '3614482')['problem_key'], 'qoj:25409')
        self.assertIsNone(provenance.validation('codeforces', '3452272'))
        self.assertIsNone(provenance.validation('qoj', '99999999'))
