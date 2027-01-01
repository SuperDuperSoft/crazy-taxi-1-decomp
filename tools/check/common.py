"""What the checking tools share: where the US files sit in memory, how long they are, and a safe way to write a file."""
import os
from pathlib import Path
import tempfile

BASE = 0x0C010000
SIZES = {"ct1": 1468208}


def save(path, content):
    """Write bytes to path in one step, so a stopped run leaves no half file."""
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    if path.exists() and path.read_bytes() == content:
        return
    with tempfile.NamedTemporaryFile(dir=path.parent, delete=False) as f:
        f.write(content)
    os.chmod(f.name, 0o644)
    os.replace(f.name, path)
