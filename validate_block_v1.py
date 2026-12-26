#!/usr/bin/env python3
"""Compare the solver with the independent row model. Run next to validate_forward_v1.py."""
import os, struct, subprocess, sys, tempfile
from validate_forward_v1 import reference
solver = os.path.abspath(sys.argv[1]); checks = 0
SHAPES = [(1,1),(1,7),(7,1),(2,2),(2,5),(3,4),(4,3),(5,5),(6,6),(8,8),(9,9),(4,14),(14,4),(3,25),(25,3),(6,12),(12,6)]
with tempfile.TemporaryDirectory() as d:
    for w, h in SHAPES:
        want = reference(w, h)
        for workers in (1, 2, 5):
            for block in (12, 13, 16, 24):
                f = os.path.join(d, f'{w}-{h}-{workers}-{block}')
                subprocess.run([solver, str(w), str(h), str(workers), f, str(block)], check=True, stdout=subprocess.PIPE)
                got = [x[0] for x in struct.iter_unpack('<Q', open(f, 'rb').read())]
                if len(got) != len(set(got)) or set(got) != want:
                    sys.exit(f'MISMATCH {w}x{h} workers={workers} block={block}')
                checks += 1
print(f'passed: {checks} exact comparisons')
