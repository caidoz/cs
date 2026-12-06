"""Fork a QA account and expire its already-paid construction receipt for cold-boot QA."""
import argparse
import hashlib
from pathlib import Path
import shutil
import struct
import sys
import zlib

root = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(root / 'server/tools'))
from split_dump import parse

p = argparse.ArgumentParser(description=__doc__)
p.add_argument('source', type=Path)
p.add_argument('destination', type=Path)
args = p.parse_args()
source, destination = args.source.resolve(), args.destination.resolve()
assert source.is_relative_to(root / 'output') and destination.is_relative_to(root / 'output')
assert source != destination and not destination.exists(), 'Use a new isolated destination'
path = source / 'serverdb.dat'
data = path.read_bytes()
digest = hashlib.sha256(data).hexdigest()
_, tables = parse(path)
cols, rows = next((cols, rows) for name, cols, rows in tables if name == 'player_flag')
kind, index, value = (cols.index(name) for name in ('flag_kind', 'flag_idx', 'value'))
entries = [row.split('\t') for row in rows]
receipt = bytearray(44)  # CastleConstruction::State, explicit packed wire layout.
for row in entries:
    if int(row[kind]) == 16:
        receipt[int(row[index])] = int(row[value])
state = struct.unpack('<6i2qi', receipt)
assert state[0] == 1 and state[1] in (1, 2) and state[8] == 0, 'Requires an uncommitted paid room/turret receipt'
duration = state[7] - state[6]
assert state[5] > 0 and 0 < duration <= 7 * 86400
# Game epoch is platform-adjusted. Small positive timestamps are safely past
# without changing the game clock, balances, materials, ownership or paid quote.
struct.pack_into('<qq', receipt, 24, 1, 1 + duration)
for row in entries:
    if int(row[kind]) == 16:
        row[value] = str(receipt[int(row[index])])
lines = data.decode('utf-8').splitlines()
at = lines.index('#table\tplayer_flag')
lines[at + 3:at + 3 + len(rows)] = ['\t'.join(row) for row in entries]
end = next(i for i, line in enumerate(lines) if line.startswith('#end'))
body = '\n'.join(lines[:end]) + '\n'
shutil.copytree(source, destination)
output = destination / 'serverdb.dat'
output.write_bytes((body + '#end\t%08x\n' % (zlib.crc32(body.encode()) & 0xffffffff)).encode())
parse(output)
assert hashlib.sha256(path.read_bytes()).hexdigest() == digest
print('FIXTURE expires only an existing paid receipt in:', destination)
print('PASS source account unchanged; no resources, gear or levels granted')
