#!/usr/bin/env python3
"""Check ./chomp against a slow solver that shares none of its code, plus known totals.

Run `make check` from the repository root.
"""
import json, os, struct, subprocess, tempfile

SHAPES = [(1,1),(1,7),(7,1),(2,2),(2,5),(3,4),(4,3),(5,5),(6,6),(8,8),(9,9),
          (4,14),(14,4),(3,25),(25,3),(6,12),(12,6)]
KNOWN = {(14,14): (256366, '0e14f3ef5fc478ff'), (16,16): (3317972, '77d4b0ba28b3fadb'),
         (18,18): (37993832, '24ee3c6df4cac97e')}


def boards(width, height, prefix=()):
    """Row lengths, bottom to top, in an order that puts every bite before its board."""
    if len(prefix) == height:
        yield prefix
        return
    for n in range((prefix[-1] if prefix else width) + 1):
        yield from boards(width, height, prefix + (n,))


def bites(rows):
    for r, length in enumerate(rows):
        for c in range(length):
            if r or c:                                    # never the poison
                yield rows[:r] + tuple(min(n, c) for n in rows[r:])


def slow(width, height):
    p = set()
    for rows in boards(width, height):
        if rows[0] and not any(b in p for b in bites(rows)):
            p.add(rows)
    return p


def key(rows):
    """Outline from the top: 1 for each new column, 0 for each row."""
    word, last = '', 0
    for n in reversed([n for n in rows if n]):
        word += '1' * (n - last) + '0'
        last = n
    return int(word, 2)


def run(*args):
    out = subprocess.run(['./chomp', *map(str, args)], check=True, capture_output=True, text=True).stdout
    return out.splitlines()


def main():
    done = 0
    with tempfile.TemporaryDirectory() as tmp:
        for w, h in SHAPES:
            want = slow(w, h)
            keys = {key(rows) for rows in want}
            for workers in (1, 2, 5):
                for block in (12, 13, 16, 24):
                    path = os.path.join(tmp, f'{w}-{h}-{workers}-{block}')
                    run(w, h, workers, path, block)
                    got = [k for k, in struct.iter_unpack('<Q', open(path, 'rb').read())]
                    assert len(got) == len(keys) and set(got) == keys, (w, h, workers, block)
                    done += 1
            # openings: every bite of a full rectangle that leaves a P-position
            expected = {}
            for W in range(2, w + 1):
                for H in range(2, h + 1):
                    full = (W,) * H + (0,) * (h - H)
                    found = [(c + 1, r + 1) for r in range(H) for c in range(W) if (r or c)
                             and full[:r] + tuple(min(n, c) for n in full[r:]) in want]
                    expected[f'{W}x{H}'] = sorted(found)
            got = {}
            for line in run(w, h, 2, 'openings')[:-1]:
                name, *moves = line.split()
                got[name] = sorted(tuple(map(int, m[1:-1].split(','))) for m in moves)
            assert got == expected, ('openings', w, h)
        spill = 0
        for (w, h), (count, digest) in KNOWN.items():
            a, b = os.path.join(tmp, 'a'), os.path.join(tmp, 'b')
            # all in memory, then with a scratch file, then with two
            for extra in ([], ['-', 18, 0.0005, a], ['-', 18, 0.001, a, 0.001, b]):
                r = json.loads(run(w, h, 2, *extra)[-1])
                assert (r['p_positions'], r['set_hash']) == (count, digest), (w, h, extra, r)
                spill += bool(extra)
    print(f'ok: {done} position sets, {len(SHAPES)} opening tables, {len(KNOWN)} known totals, {spill} runs with a scratch file')


if __name__ == '__main__':
    main()
