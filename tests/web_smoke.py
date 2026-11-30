#!/usr/bin/env python3
"""Verify that the program serves the actual branded HTML and CSS through PAPPL."""

import subprocess
import sys
import tempfile
import time
import urllib.error
import urllib.request
from pathlib import Path


def fetch(url, content_type, expected):
    with urllib.request.urlopen(url, timeout=1) as response:
        assert response.headers.get_content_type() == content_type
        assert expected in response.read()


def main(executable, web_directory):
    with tempfile.TemporaryDirectory() as work:
        output = Path(work) / "server.log"
        with output.open("wb") as stream:
            server = subprocess.Popen(
                [executable, web_directory], cwd=work, stdout=stream, stderr=subprocess.STDOUT
            )
            try:
                deadline = time.monotonic() + 15
                while server.poll() is None and time.monotonic() < deadline:
                    lines = output.read_text(encoding="utf-8", errors="replace").splitlines()
                    url = next((line for line in lines if line.startswith("http://127.0.0.1:")), "")
                    if url:
                        try:
                            fetch(url, "text/html", b"<title>VirageRIP</title>")
                            fetch(url + "virage.css", "text/css", b"prefers-color-scheme: dark")
                            return
                        except (urllib.error.URLError, TimeoutError):
                            pass
                    time.sleep(0.1)
                raise RuntimeError(
                    f"PAPPL server exit status: {server.poll()}\n"
                    + output.read_text(encoding="utf-8", errors="replace")
                )
            finally:
                if server.poll() is None:
                    server.terminate()
                    try:
                        server.wait(timeout=5)
                    except subprocess.TimeoutExpired:
                        server.kill()
                        server.wait()


if __name__ == "__main__":
    main(*sys.argv[1:])
