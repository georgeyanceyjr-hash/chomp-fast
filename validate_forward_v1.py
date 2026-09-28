#!/usr/bin/env python3
"""Independent small-board row-model comparison; generates fixtures locally."""
import argparse
import json
from pathlib import Path
import struct
import subprocess
import tempfile


def shapes(width, height):
    def visit(prefix, cap):
        if len(prefix) == height:
            yield tuple(prefix)
            return
        for x in range(cap + 1):
            yield from visit(prefix + [x], x)
    return visit([], width)


def encode(rows):
    value = last = 0
    for n in reversed(rows):
        if not n:
            continue
        delta = n - last
        value = ((value << delta) | ((1 << delta) - 1)) << 1
        last = n
    return value


def reference(width, height):
    # Rows run bottom to top; poison is at lower-left (1,1).
    # Lexicographic enumeration puts every legal child before its parent.
    p_positions = set()
    for p in shapes(width, height):
        if not p[0]:
            continue
        reaches_p = False
        for row, length in enumerate(p):
            for remaining in range(length):
                if row == 0 and remaining == 0:
                    continue  # Eating poison is not a legal safe move.
                child = p[:row] + tuple(min(x, remaining) for x in p[row:])
                if child in p_positions:
                    reaches_p = True
                    break
            if reaches_p:
                break
        if not reaches_p:
            p_positions.add(p)
    return {encode(p) for p in p_positions}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--solver', required=True, type=Path)
    parser.add_argument('--verifier', type=Path)
    args = parser.parse_args()
    solver = args.solver.resolve()
    checks = []
    with tempfile.TemporaryDirectory(prefix='forward-v1-validation-') as directory:
        root = Path(directory)
        for width, height in [(1, 1), (2, 5), (3, 4), (4, 3), (5, 5), (6, 6), (8, 8)]:
            expected = reference(width, height)
            if (width, height) == (8, 8) and len(expected) != 322:
                raise RuntimeError('Independent 8x8 reference count mismatch')
            for workers, bitmap_bytes in [(1, 64), (12, 64), (12, 536870912)]:
                name = f'{width}x{height}-{workers}-{bitmap_bytes}'
                raw = root / (name + '.bin')
                subprocess.run([str(solver), str(width), str(height), str(workers),
                                str(bitmap_bytes), str(raw)], check=True,
                               stdout=subprocess.PIPE, stderr=subprocess.PIPE)
                data = raw.read_bytes()
                if len(data) % 8:
                    raise RuntimeError(f'Truncated output: {name}')
                values = [v[0] for v in struct.iter_unpack('<Q', data)]
                if len(values) != len(set(values)) or set(values) != expected:
                    raise RuntimeError(f'Exact P-position mismatch: {name}')
                if args.verifier:
                    ref = root / (name + '.reference')
                    ordered = sorted(expected)
                    ref.write_bytes(b'CHOMPP02' + struct.pack('<QQII', len(ordered),
                                    ordered[-1], width, height) +
                                    b''.join(struct.pack('<Q', x) for x in ordered))
                    subprocess.run([str(args.verifier.resolve()), str(raw), str(ref),
                                    str(root / (name + '.chunks')), str(width),
                                    str(height), '17'], check=True, stdout=subprocess.PIPE)
                checks.append({'width': width, 'height': height, 'workers': workers,
                               'bitmap_bytes': bitmap_bytes, 'p_positions': len(values)})
    print(json.dumps({'passed': True, 'independent_row_model': True,
                      'exact_comparisons': len(checks), 'checks': checks}, indent=2))


if __name__ == '__main__':
    main()
