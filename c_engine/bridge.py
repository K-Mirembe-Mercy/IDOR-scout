
import json
import subprocess
from pathlib import Path

ENGINE_DIR = Path(__file__).resolve().parent
BINARY = ENGINE_DIR / "response_analyzer"


def compile_engine():
    subprocess.run(
        ["make", "-C", str(ENGINE_DIR)],
        check=True,
        capture_output=True,
        text=True,
    )


def analyze_responses(
    control_status,
    control_bytes,
    test_status,
    test_bytes,
):
    if not BINARY.exists():
        compile_engine()

    result = subprocess.run(
        [
            str(BINARY),
            str(control_status),
            str(control_bytes),
            str(test_status),
            str(test_bytes),
        ],
        check=True,
        capture_output=True,
        text=True,
        timeout=10,
    )

    return json.loads(result.stdout)
