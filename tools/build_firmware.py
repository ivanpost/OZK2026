"""Compile only, using an installed Arduino AVR core and AVR compiler.

python tools/build_firmware.py [--clock 8000000|16000000] [--core PATH]
FANUC_LIBRARIES: folder with Servo-1.3.0 and Encoder-1.4.4.
"""
import argparse
from avr_support import ROOT, PACKAGES, LIBRARIES, tool, run

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--clock', choices=('8000000', '16000000'), default='16000000')
parser.add_argument('--core', type=str, default=str(PACKAGES / 'framework-arduino-avr'))
args = parser.parse_args()
from pathlib import Path
framework = Path(args.core)
core = framework / 'cores/arduino'
variant = framework / 'variants/sparkfun_promicro'
servo = LIBRARIES / 'Servo-1.3.0/src'
encoder = LIBRARIES / 'Encoder-1.4.4'
for path in (core, variant, servo, encoder):
    if not path.exists():
        raise SystemExit(f'Dependency missing: {path}')
build = ROOT / '.build' / ('firmware-' + args.clock)
build.mkdir(parents=True, exist_ok=True)
common = ['-mmcu=atmega32u4', '-Os', '-flto', '-ffunction-sections', '-fdata-sections',
          '-DF_CPU=' + args.clock + 'L', '-DARDUINO=10819', '-DARDUINO_AVR_PROMICRO',
          '-DARDUINO_ARCH_AVR', '-DUSB_VID=0x1B4F', '-DUSB_PID=0x9206',
          '-DUSB_PRODUCT="Fanuc2026"', '-DUSB_MANUFACTURER="Educational"']
includes = ['-I' + str(p) for p in (core, variant, servo, encoder, ROOT / 'Fanuc2026')]
sources = sorted(core.glob('*.c')) + sorted(core.glob('*.cpp')) + sorted(core.glob('*.S'))
sources += [servo / 'avr/Servo.cpp', encoder / 'Encoder.cpp']
sources += sorted((ROOT / 'Fanuc2026').glob('*.cpp')) + [ROOT / 'Fanuc2026/Fanuc2026.ino']
objects = []
for index, source in enumerate(sources):
    obj = build / f'{index}_{source.name}.o'
    cpp = source.suffix in ('.cpp', '.ino')
    flags = ['-std=gnu++11', '-fno-exceptions', '-fno-threadsafe-statics'] if cpp else ['-std=gnu11']
    if source.suffix == '.S':
        flags = ['-x', 'assembler-with-cpp']
    if source.suffix == '.ino':
        flags += ['-x', 'c++']
    if source.parent == ROOT / 'Fanuc2026':
        flags += ['-Wall', '-Wextra', '-Werror']
    run([tool('avr-g++' if cpp else 'avr-gcc'), *common, *flags, *includes, '-c', source, '-o', obj])
    objects.append(obj)
elf = build / 'Fanuc2026.elf'
run([tool('avr-g++'), *common, '-Wl,--gc-sections', *objects, '-lm', '-o', elf])
run([tool('avr-objcopy'), '-O', 'ihex', '-R', '.eeprom', elf, build / 'Fanuc2026.hex'])
run([tool('avr-size'), '-C', '--mcu=atmega32u4', elf])
print(f'Compile only: {elf}')
