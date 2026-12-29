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


def slow3d(a, b, c):
    """Every P-position of an a x b x c block, straight from the rules. A position is its set of cubes."""
    seen = {}
    def losing(cubes):                                    # for whoever has to bite
        if cubes not in seen:
            seen[cubes] = len(cubes) == 1 or not any(
                losing(frozenset(q for q in cubes if any(i < j for i, j in zip(q, p)))) for p in cubes if any(p))
        return seen[cubes]
    def every(cubes):                                     # all positions, by biting outer corners off
        todo, found = [cubes], {cubes}
        while todo:
            now = todo.pop()
            for p in now:
                if any(p) and not any(q != p and all(i >= j for i, j in zip(q, p)) for q in now):
                    left = now - {p}
                    if left not in found: found.add(left); todo.append(left)
        return found
    block = frozenset((x, y, z) for x in range(a) for y in range(b) for z in range(c))
    out = set()
    for cubes in every(block):
        if losing(cubes): out.add(bytes(sum((x, y, z) in cubes for z in range(c)) for x in range(a) for y in range(b)))
    return out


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
            for extra in ([], ['-', 18, 0.0005, a], ['-', 18, 0.001, a, 0.001, b])[:3 if w < 18 else 1]:   # 18x18 with so little memory takes many minutes on a Mac
                r = json.loads(run(w, h, 2, *extra)[-1])
                assert (r['p_positions'], r['set_hash']) == (count, digest), (w, h, extra, r)
                spill += bool(extra)
    blocks = [(2,2,2),(2,3,3),(3,2,4),(3,3,3),(1,5,6),(2,2,5),(5,2,2),(4,3,2)]
    with tempfile.TemporaryDirectory() as tmp:
        for i, (a, b, c) in enumerate(blocks):
            want = slow3d(a, b, c); n = a * b
            for depth in '2', '3', '4':
                path = os.path.join(tmp, f'{i}-{depth}.bin')
                run(f'{a}x{b}x{c}', '--workers', 3, '--out', path, '--depth', depth)
                raw = open(path, 'rb').read(); got = [raw[j:j+n] for j in range(0, len(raw), n)]
                assert len(got) == len(want) and set(got) == want, (a, b, c, depth)
    known = {(4,4,4): 19675, (5,5,5): 10946601}
    for shape, count in known.items():
        r = json.loads(run('x'.join(map(str, shape)))[-1])
        assert r['p_positions'] == count, shape
        assert r['without_turned_copies'] == {19675: 3477, 10946601: 1829771}[count], shape
    # the three methods have to agree: the winning bites, the totals, and a hash of the whole set
    same = 0
    for size in '7x2', '40x3', '30x4', '5x18', '25x6', '20x7', '18x8', '14x9', '12x10':
        seen = []
        for method in 'sieve', 'rows', 'layers':
            *lines, last = run(size, '--openings', '--method', method); r = json.loads(last)
            seen.append((lines, r['p_positions'], r.get('set_hash')))
        assert seen[0] == seen[1] and seen[0][:2] == seen[2][:2], size
        same += 1
    long = {}                                                 # past what the sieve can do, rows against layers
    for method in 'rows', 'layers':
        *lines, last = run('90x5', '--openings', '--method', method); long[method] = lines, json.loads(last)['p_positions']
    assert long['rows'] == long['layers']
    for size in '59x5', '62x6':                       # words of more than 63 symbols, sieve against rows
        seen = []
        for method in 'sieve', 'rows':
            *lines, last = run(size, '--openings', '--method', method); seen.append((lines, json.loads(last)['p_positions']))
        assert seen[0] == seen[1], size
    # a block turned another way has the same bites, turned
    a, b = run('2x3x7', '--openings')[:-1], run('7x3x2', '--openings', '--depth', 2)[:-1]
    turn = lambda line: [tuple(reversed(x.strip('()').replace('x', ',').split(','))) for x in line.split()]
    assert sorted((t[0], sorted(t[1:])) for t in map(turn, b)) == sorted((x[0], sorted(x[1:])) for x in ([tuple(y.strip('()').replace('x', ',').split(',')) for y in l.split()] for l in a))
    print(f'ok: {done} position sets, {len(SHAPES)} opening tables, {len(KNOWN)} known totals, {spill} runs with a scratch file, {len(blocks)} 3D blocks, {same} boards solved by all three methods')


if __name__ == '__main__':
    main()
