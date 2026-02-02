#!/usr/bin/env python3
import os
import subprocess
from datetime import datetime

def try_cmd(cmd):
    try:
        return subprocess.check_output(cmd, stderr=subprocess.DEVNULL).decode().strip()
    except Exception:
        return "unknown"

git_sha = try_cmd(["git", "rev-parse", "--short", "HEAD"])
compiler = os.environ.get("CC", "gcc")
now = datetime.utcnow().isoformat() + "Z"

print("#pragma once")
print(f'#define BUILD_GIT_SHA "{git_sha}"')
print(f'#define BUILD_TIME_UTC "{now}"')
print(f'#define BUILD_COMPILER "{compiler}"')