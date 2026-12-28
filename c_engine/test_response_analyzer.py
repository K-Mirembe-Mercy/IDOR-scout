
import json
import subprocess
from pathlib import Path

import pytest

ENGINE_DIR = Path(__file__).parent
BINARY = ENGINE_DIR / "response_analyzer"


@pytest.fixture(scope="module", autouse=True)
def compile_engine():
    subprocess.run(
        ["make", "-C", str(ENGINE_DIR)],
        check=True,
        capture_output=True,
        text=True,
    )


def analyze(*args):
    result = subprocess.run(
        [str(BINARY), *map(str, args)],
        capture_output=True,
        text=True,
        check=True,
    )
    return json.loads(result.stdout)


def test_identical_responses():
    result = analyze(200, 1500, 200, 1500)

    assert result["status_matches"] is True
    assert result["size_matches"] is True
    assert result["metadata_differs"] is False


def test_different_response_sizes():
    result = analyze(200, 1000, 200, 1500)

    assert result["size_matches"] is False
    assert result["size_difference"] == 500


def test_different_status_codes():
    result = analyze(403, 100, 200, 500)

    assert result["status_matches"] is False
    assert result["metadata_differs"] is True


def test_invalid_input():
    result = subprocess.run(
        [str(BINARY), "invalid", "100", "200", "300"],
        capture_output=True,
        text=True,
    )

    assert result.returncode != 0
