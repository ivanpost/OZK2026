"""Local compile helpers; no upload, no downloads, no board access."""
from pathlib import Path
import os
import shutil
import subprocess

ROOT = Path(__file__).resolve().parents[1]
PACKAGES = Path.home() / '.platformio/packages'
LIBRARIES = Path(os.environ.get('FANUC_LIBRARIES', ROOT.parent / 'MegaPi_Gcode/.tools/libraries'))


def tool(name):
    candidate = shutil.which(name) or PACKAGES / 'toolchain-atmelavr/bin' / (name + ('.exe' if os.name == 'nt' else ''))
    if not Path(candidate).exists():
        raise SystemExit(f'{name} not found; add AVR tools to PATH')
    return str(candidate)


def run(args):
    subprocess.run([str(x) for x in args], check=True)


def node():
    found = shutil.which('node')
    if found:
        return found
    candidates = sorted(Path('C:/Program Files/WindowsApps').glob(
        'OpenAI.CodexPrimaryRuntime*/dependencies/node/bin/node.exe'))
    if not candidates:
        raise SystemExit('Node.js not found; add it to PATH')
    return str(candidates[-1])
