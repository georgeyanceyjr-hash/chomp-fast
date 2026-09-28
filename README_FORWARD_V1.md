# Forward Sieve V1

A forward-marking C++ Chomp sieve that has enumerated all nonempty P-positions through **21×21**. Poison is at the lower left. Starting with the next unmarked position, the solver identifies a P-position and marks larger positions that can reach it in one legal non-poison move as N-positions. Combinatorial rank orders every such extension after its source. Segmented bitmaps bound bitmap memory; retained P-positions mark later segments in parallel before sequential discovery resumes.

V12 is like trial division; the forward sieve is like the Sieve of Eratosthenes.

## Build and run

```sh
clang++ -O3 -march=native -DNDEBUG -pthread -std=c++17 forward_sieve_v1.cpp -o forward_sieve_v1
./forward_sieve_v1 20 20 12 536870912 new-20x20.raw.bin
./forward_sieve_v1 21 21 12 536870912 new-21x21.raw.bin
```

Run one computation at a time. Arguments are width, height, workers, bitmap bytes, and output path. Use a **new output filename**: the executable truncates an existing output path. No seed or earlier catalog is required. `-march=native` targets the machine compiling it; omit it for a more generic build. The tested build is Apple Clang on Apple silicon.

The tested configuration is **12 workers and a 512 MiB bitmap**. Total memory also includes retained P-position sources: measured peak RAM was 3.682 GiB at 20×20 and 9.783 GiB at 21×21. The executable supports height at most 32, width+height at most 63, and at most 539 billion ranked states. The last guard permits 21×21 and rejects 22×22; fitting the encoding is not a promise that a run fits RAM.

This fastest build has **no checkpoint/resume support**. An interruption requires a fresh run. A separate checkpoint prototype passed full19 stop/resume comparison but is not included in this timing or release. Local benchmark supervisors enforced a 16 GiB process-group RSS ceiling, macOS warning/critical memory-pressure stop and a disk-free floor; the standalone executable does not include that supervisor. Watch memory and disk use when running standalone.

## Output and verification

Output is headerless little-endian 64-bit boundary encodings, in combinatorial-rank order, **not numeric order**. A nonzero row profile is encoded from top to bottom by appending newly encountered columns as one bits and each row as a zero bit. No empty position is included. The 20×20 raw output is 3,610,026,368 bytes; 21×21 is 14,605,018,712 bytes.

Run the independent small-board row-model checks:

```sh
python3 validate_forward_v1.py --solver ./forward_sieve_v1
```

To compare a complete raw output with a saved numerically sorted `CHOMPP02` catalog:

```sh
clang++ -O3 -std=c++17 verify_forward_catalog.cpp -o verify_forward_catalog
./verify_forward_catalog new-20x20.raw.bin reference-20x20.bin new-temp-directory 20 20 16777216
```

The verifier uses bounded memory (128 MiB sorting chunks plus merge buffers) but requires temporary disk space approximately equal to the raw catalog. Its temporary directory must not exist. It compares every position and checks bounds and uniqueness. Only its verified temporary chunks are deleted on success. It does not download the reference.

## Measurements and existing data

- Fresh **20×20: 11m 36s**; **21×21: 1h 00m 33s**.
- [Timing scope and historical V12 comparison](timing-forward-v1.md).
- [Source provenance, counts and checksums](FORWARD_V1_MANIFEST.json).
- [Existing complete 20×20 data and restart bundle](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v11-20x20).
- [Earlier V12 source and rectangular solver documentation](README_V12.md).

This is a **code-only release**. No new position lists, catalogs or restart data are uploaded. The full21 catalog is not uploaded because of its size. Previous releases remain available. Earlier V4 results are not asserted to be validated.
