# Chomp — Block Sieve V1

Block Sieve V1 has enumerated all P-positions through **22×22** (5,943,237,416). Measured on a 2-core cloud machine, counting only: **20×20 in 35s**, **21×21 in 2m 39s**, **22×22 in 16m 11s**. At 18×18 it took 2.7s, against 97.4s for Forward Sieve V1 on the same machine. Its sorted 20×20 output is byte-identical to our published catalog.

- [Block Sieve V1 source](block_sieve_v1.cpp)
- [Method, build, timings, validation and limits](README_BLOCK_V1.md)

Not yet timed on Apple silicon. There is no resume support.

---

# Chomp — Forward Sieve V1

Forward Sieve V1 has enumerated all P-positions through **21×21**. Fresh measured times on an Apple M4 Pro with 24 GiB RAM: **20×20 in 11m 36s**, **21×21 in 1h 00m 33s**, using 12 workers and a 512 MiB bitmap. Both complete catalogs match our saved validated references.

- [Forward Sieve V1 source](forward_sieve_v1.cpp)
- [Build, usage and validation instructions](README_FORWARD_V1.md)
- [Timings, hardware and comparison caveats](timing-forward-v1.md)
- [Code-only release](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/forward-v1)
- [Existing complete 20×20 data](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v11-20x20)

No additional result catalogs are uploaded with V1. The 21×21 catalog remains local because of its size. V1 is the forward-marking solver; earlier V12 remains available for its own traversal and restart features. **The fastest V1 build does not support resume.**

---

# Fast Chomp sieve — V12

V12 supports both square and rectangular computations, preserving V11's move logic and adding rectangular traversal bounds.

The **fresh 10×42 run took 12m 16s with 9 workers**, using no previous computed positions. Its **107,342,199 nonempty P-positions** and winning bites **(5,36), (7,30), (8,26)** agree with Padhi's published results. The source and reproduction instructions are published. The complete catalog and restart data are preserved locally; uploading them is deferred until a faster connection is available.

- [V12 source release (data upload pending)](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v12-10x42)
- [V12 build, validation, square/rectangle usage and restart instructions](README_V12.md)
- [Fresh timing report](timing-report-v12-10x42.md)
- [V12 manifest](10x42_V12_MANIFEST.json)
- [V11 release and complete 20×20 data: 451,253,296 P-positions](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v11-20x20)
- [V11 documentation](README_V11.md)

Padhi's published 10×42 solve took 35m 41s. Our reported time is 2.91 times shorter, but hardware, worker configurations and timing scopes differ. This is an independent reproduction of his result, not a claim to discovering the triple.

V12's square traversal and core logic match V11's; equal square speed is expected but has not been benchmarked head-to-head. Prior releases remain available. 
