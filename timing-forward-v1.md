# Forward Sieve V1 timings

Fresh runs on Apple M4 Pro (12 CPU cores, 24 GiB RAM). Forward V1 uses 12 workers and a 512 MiB bitmap. No previously computed positions are loaded.

| Board | Forward V1 | Historical V12 | Forward peak resident RAM | P-positions |
|---|---:|---:|---:|---:|
| 20×20 | **696.003788 s (11m 36s)** | 1723.214472 s (28m 43s) | 3.682 GiB | 451,253,296 |
| 21×21 | **3633.323436 s (1h 00m 33s)** | 41930.803625 s (11h 38m 51s) | 9.783 GiB | 1,825,627,339 |

Solver time includes computation and native output writing. Compilation, validation, canonical sorting and hashing are excluded. V12's totals include negligible fresh analytic input generation and its native checkpoint writing; forward output is a raw catalog without checkpoint support.

These are single runs compared with historical V12 measurements. V12 used nine workers, while forward used twelve. The earlier V12 21×21 run suffered heavy memory pressure. The observed runtime ratios (about 2.48× for 20×20 and 11.54× for 21×21) are not controlled equal-worker algorithm-only speedups.

Every position was compared against the saved validated V12 catalogs. The 21×21 comparison used bounded-memory sorted chunks and an exact merge against the entire saved reference; bounds, ordering and uniqueness passed. This is agreement with our previous computation, not an independent full21 reference. Checksums and exact measurements are in FORWARD_V1_MANIFEST.json.

No new catalogs are uploaded with this release. Existing complete 20×20 data remain in the V11 release. The 21×21 catalog is preserved locally and is not uploaded because of its size (14,605,018,744 bytes including its original header).
