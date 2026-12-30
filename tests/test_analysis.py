"""Unit tests for analysis/analyze_results.py statistical helpers."""

import sys
import unittest
from pathlib import Path

import pandas as pd

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "analysis"))

import analyze_results as ar  # noqa: E402


class TestAnalyzeResults(unittest.TestCase):
    def test_ci95_edge_cases(self) -> None:
        self.assertEqual(ar.ci95(pd.Series([1.0])), 0.0)
        self.assertEqual(ar.ci95(pd.Series([5.0, 5.0, 5.0])), 0.0)
        self.assertGreater(ar.ci95(pd.Series([1.0, 2.0, 3.0, 4.0])), 0.0)

    def test_wilcoxon_all_zero_returns_one(self) -> None:
        self.assertEqual(ar.wilcoxon_signed_rank_p(pd.Series([0.0, 0.0, 0.0])), 1.0)

    def test_wilcoxon_strong_shift_is_significant(self) -> None:
        diffs = pd.Series([-2.0] * 15)
        p = ar.wilcoxon_signed_rank_p(diffs)
        self.assertLess(p, 0.001)

    def test_wilcoxon_symmetric_diffs_not_significant(self) -> None:
        diffs = pd.Series([-1.0, 1.0, -2.0, 2.0, -3.0, 3.0])
        p = ar.wilcoxon_signed_rank_p(diffs)
        self.assertAlmostEqual(p, 1.0, places=6)

    def test_policy_metadata_consistent(self) -> None:
        for pol in ar.POLICY_ORDER:
            self.assertIn(pol, ar.POLICY_LABELS)
            self.assertIn(pol, ar.COLORS)


if __name__ == "__main__":
    unittest.main()
