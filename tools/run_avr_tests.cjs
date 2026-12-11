// Run compiled AVR logic tests. Real ATmega32U4 I/O is replaced by tests/mocks.
const fs = require('fs');
const path = require('path');
const modulePath = process.env.FANUC_AVR8JS || path.resolve(__dirname,
  '../../MegaPi_Gcode/.tools/avr8js/package/dist/cjs/index.js');
const { CPU, avrInstruction } = require(modulePath);
const binary = fs.readFileSync(process.argv[2]);
const symbols = JSON.parse(fs.readFileSync(process.argv[3], 'utf8'));
const program = new Uint16Array(65536);
new Uint8Array(program.buffer).set(binary);
const cpu = new CPU(program, 16384);
let reached = false;
for (let n = 0; n < 400000000; ++n) {
  if (cpu.pc * 2 === symbols.tests_done) { reached = true; break; }
  avrInstruction(cpu);
  cpu.tick();
}
if (!reached) throw new Error(`Test timeout at PC=${cpu.pc * 2}`);
const read = name => cpu.dataView.getUint16(symbols[name], true);
const checks = read('test_checks'), failures = read('test_failures');
console.log(`CHECKS=${checks} FAILURES=${failures} FIRST_LINE=${read('test_first_failure')}`);
if (checks < 1000 || failures) process.exitCode = 1;
