"""Look a board up in a sorted catalog: is it a winning position, and if not, which bites win?

usage: python3 lookup.py CATALOG.bin ROW [ROW ...]
ROWs are the row lengths from the bottom (poisoned) row up, longest first: 5 3 2
"""
import struct, sys


def key(rows):
    """Walk the edge from the top row down: 1 = one column right, 0 = one row down."""
    word, col = 0, 0
    for r in reversed(rows):
        word = (word << (r - col) | (1 << (r - col)) - 1) << 1
        col = r
    return word


class Catalog:
    def __init__(self, path):
        self.f = open(path, 'rb')
        magic, self.n, self.last, self.w, self.h = struct.unpack('<8sQQII', self.f.read(32))
        if magic != b'CHOMPP02':
            raise SystemExit('not a sorted catalog (run ./catalog on it first)')

    def __contains__(self, k):
        lo, hi = 0, self.n
        while lo < hi:
            mid = (lo + hi) // 2
            self.f.seek(32 + 8 * mid)
            v, = struct.unpack('<Q', self.f.read(8))
            if v == k:
                return True
            lo, hi = (mid + 1, hi) if v < k else (lo, mid)
        return False


def bites(rows):
    for r in range(len(rows)):
        for c in range(rows[r]):
            if r or c:
                yield (c + 1, r + 1), [x for x in rows[:r] + [min(x, c) for x in rows[r:]] if x]


def main():
    if len(sys.argv) < 3:
        raise SystemExit(__doc__)
    cat, rows = Catalog(sys.argv[1]), [int(x) for x in sys.argv[2:]]
    if min(rows) < 1 or rows != sorted(rows, reverse=True):
        raise SystemExit('give row lengths from the bottom up, longest first')
    if rows[0] > cat.w or len(rows) > cat.h:
        raise SystemExit(f'this catalog covers boards up to {cat.w}x{cat.h}')
    if key(rows) in cat:
        print('Winning position: leave this for your opponent.')
    else:
        wins = [b for b, left in bites(rows) if key(left) in cat]
        print('Not a winning position. Bite (column,row) to win:', ' '.join('(%d,%d)' % b for b in wins))


if __name__ == '__main__':
    main()
