
import pytest

from bridge import analyze_responses


def test_bridge_identical_responses():
    result = analyze_responses(200, 1500, 200, 1500)

    assert result["status_matches"] is True
    assert result["size_matches"] is True


def test_bridge_different_responses():
    result = analyze_responses(403, 100, 200, 500)

    assert result["status_matches"] is False
    assert result["size_difference"] == 400


def test_bridge_requires_manual_review():
    result = analyze_responses(200, 1000, 200, 1200)

    assert result["requires_manual_review"] is True
