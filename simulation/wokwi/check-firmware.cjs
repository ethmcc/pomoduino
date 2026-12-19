const assert = require('node:assert/strict');
const fs = require('node:fs');
const {
  CPU, avrInstruction, AVRIOPort, portBConfig, portDConfig,
  AVRTimer, timer0Config, timer1Config, timer2Config,
} = require('avr8js');

const flash = new Uint16Array(16384);
const bytes = new Uint8Array(flash.buffer);
for (const line of fs.readFileSync(process.argv[2], 'utf8').trim().split(/\r?\n/)) {
  const fields = Buffer.from(line.slice(1), 'hex');
  if (fields[3] === 0) bytes.set(fields.subarray(4, 4 + fields[0]), fields.readUInt16BE(1));
}
const expectedFullCells = Number(process.argv[3] ?? 15);
const cpu = new CPU(flash);
const portB = new AVRIOPort(cpu, portBConfig);
const portD = new AVRIOPort(cpu, portDConfig);
for (const config of [timer0Config, timer1Config, timer2Config]) new AVRTimer(cpu, config);

const ddram = new Uint8Array(128).fill(32);
const cgram = new Uint8Array(64);
const edges = [];
let fourBit = false;
let highNibble = null;
let address = 0;
let custom = false;
portB.addListener((value, previous) => {
  // E is Uno D8 (PB0); DB4..DB7 are D9..D12 (PB1..PB4).
  if (!(previous & 1) || (value & 1)) return;
  const nibble = (value >> 1) & 15;
  if (!fourBit) {
    if (nibble === 2) fourBit = true;
    return;
  }
  if (highNibble === null) {
    highNibble = nibble;
    return;
  }
  const byte = highNibble * 16 + nibble;
  highNibble = null;
  // RS is Uno D7 (PD7). R/W is tied to ground.
  if (cpu.data[portDConfig.PORT] & 128) {
    (custom ? cgram : ddram)[address] = byte;
    address = (address + 1) & (custom ? 63 : 127);
  } else if (byte & 128) {
    custom = false;
    address = byte & 127;
  } else if (byte & 64) {
    custom = true;
    address = byte & 63;
  } else if (byte === 1) {
    ddram.fill(32);
    address = 0;
    custom = false;
  }
});
portD.addListener((value, previous) => {
  if ((value ^ previous) & 8) edges.push({cycle: cpu.cycles, level: (value >> 3) & 1});
});
portD.setPin(2, true);

function run(ms) {
  const end = cpu.cycles + ms * 16000;
  while (cpu.cycles < end) {
    avrInstruction(cpu);
    cpu.tick();
  }
}

function press() {
  portD.setPin(2, false);
  run(30);
  portD.setPin(2, true);
  run(50);
}

function line(row) {
  return ddram.slice(row * 64, row * 64 + 16);
}

function expectDisplay(label, tomatoes, bottom) {
  const top = [...Buffer.from('Pomodoro'), ...Array.from({length: tomatoes}, () => [6, 7]).flat()];
  assert.deepEqual([...line(0)], [...top, ...Array(16-top.length).fill(32)]);
  if (bottom) assert.equal(Buffer.from(line(1)).toString().trim(), bottom);
  console.log(label, [...line(0)], [...line(1)]);
}

run(100);
expectDisplay('Idle', 0, 'Push to start');
assert.deepEqual([...cgram.slice(48)], [3,7,9,16,16,16,8,7,0,28,18,1,1,1,2,28]);
for (let i = 0; i < 6; i++) {
  assert.deepEqual([...cgram.slice(i*8,i*8+8)], Array(8).fill(32 - (32 >> i)));
}

for (let count = 1; count <= 4; count++) {
  const before = edges.length;
  press();
  expectDisplay('Work starts', count-1);
  assert.equal([...line(1)].filter(c => c === 5).length, expectedFullCells);
  run(150000);
  assert.ok([...line(1)].filter(c => c === 5).length < 10);
  if (count === 1) {
    press();
    expectDisplay('Restart clears no tomatoes', 0);
    assert.equal([...line(1)].filter(c => c === 5).length, expectedFullCells);
    assert.equal(edges.length, before);
    run(150000);
  }
  run(152500);
  expectDisplay('Completion '+count, count, count === 4 ? 'Long break!' : 'Short break!');
  const pulseEdges = edges.slice(before);
  assert.equal(pulseEdges.length, count === 4 ? 10 : 6);
  const ms = pulseEdges.slice(1).map((edge, index) => {
    assert.equal(edge.level, index % 2);
    const duration = (edge.cycle - pulseEdges[index].cycle) / 16000;
    assert.ok(Math.abs(duration - 64) < 0.1);
    return +duration.toFixed(4);
  });
  console.log('D3 edge spacing (ms):', ms.join(', '));
}

press();
run(1300);
expectDisplay('Long-break reset', 0, 'Push to start');
press();
expectDisplay('Next set starts', 0);
console.log('PASS');
