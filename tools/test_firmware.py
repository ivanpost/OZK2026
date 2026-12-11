"""Compile actual firmware against fake I/O and execute AVR code in AVR8js."""
import json
import subprocess
from avr_support import ROOT, tool, run, node

build = ROOT / '.build/tests'
build.mkdir(parents=True, exist_ok=True)
elf = build / 'firmware_tests.elf'
# Extra SRAM is for assertions and fake UART. Firmware memory is measured separately.
run([tool('avr-g++'), '-mmcu=atmega1284p', '-std=gnu++11', '-O1', '-g',
     '-Wall', '-Wextra', '-Werror', '-ffunction-sections', '-fdata-sections',
     '-I' + str(ROOT / 'tests/mocks'), '-I' + str(ROOT / 'Fanuc2026'),
     ROOT / 'tests/firmware_tests.cpp', ROOT / 'Fanuc2026/Command.cpp',
     ROOT / 'Fanuc2026/Kinematics.cpp', '-Wl,--gc-sections', '-lm', '-o', elf])
binary = build / 'firmware_tests.bin'
run([tool('avr-objcopy'), '-O', 'binary', elf, binary])
symbols = subprocess.check_output([tool('avr-nm'), '-n', str(elf)], text=True)
manifest = {}
for line in symbols.splitlines():
    parts = line.split()
    if len(parts) == 3 and parts[2] in ('test_checks', 'test_failures', 'test_first_failure', 'tests_done'):
        manifest[parts[2]] = int(parts[0], 16) & 0xffff
manifest_file = build / 'symbols.json'
manifest_file.write_text(json.dumps(manifest))
run([node(), ROOT / 'tools/run_avr_tests.cjs', binary, manifest_file])
