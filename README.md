<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/assets/logo-dark.svg">
    <img src="docs/assets/logo-light.svg" width="560" alt="chomp-fast">
  </picture>
</p>

<p align="center"><b>The winning position finder.</b><br>
Every winning position in <a href="https://en.wikipedia.org/wiki/Chomp">Chomp</a>, on every board up to 24×24.</p>

<p align="center">
  <a href="https://georgeyanceyjr-hash.github.io/chomp-fast/"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/card-grid-dark.svg"><img src="docs/assets/card-grid-light.svg" width="49%" alt="Open the grid: every known winning first bite"></picture></a>
  <a href="https://georgeyanceyjr-hash.github.io/chomp-fast/doubles.html"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/card-doubles-dark.svg"><img src="docs/assets/card-doubles-light.svg" width="49%" alt="Open the doubles: every rectangle with more than one winning first bite"></picture></a>
  <br>
  <a href="https://georgeyanceyjr-hash.github.io/chomp-fast/play.html"><picture><source media="(prefers-color-scheme: dark)" srcset="docs/assets/card-play-dark.svg"><img src="docs/assets/card-play-light.svg" width="98.5%" alt="Play Chomp against the bot or a friend"></picture></a>
</p>

<p align="center">
  <a href="https://github.com/georgeyanceyjr-hash/chomp-fast/actions/workflows/check.yml"><img src="https://github.com/georgeyanceyjr-hash/chomp-fast/actions/workflows/check.yml/badge.svg" alt="check"></a>
</p>

In Chomp, two players take turns biting a chocolate bar. Pick a square, and it goes along with everything above it and to its right.
Whoever eats the poisoned corner loses.

A **winning position** here is one you want to leave your opponent: whatever they bite, you can win. (Mathematicians call these P-positions.)
The L in the logo is one of them: on any square board, bite the violet block and you can always win.

## How fast?

| Board | Time | Winning positions |
|---|---:|---:|
| 18×18 | 0.38 s | 37,993,832 |
| 19×19 | 1.5 s | 146,561,777 |
| 20×20 | 5.5 s | 451,253,296 |
| 21×21 | 23 s | 1,825,627,339 |
| 22×22 | 1 min 25 s | 5,943,237,416 |
| 23×23 | 5 min 45 s | 21,852,642,965 |
| 24×24 | 32 min 47 s | 71,209,164,430 |

Counting only, on an Apple M4 Pro with 12 workers and 24 GB of memory. 24×24 is too big for that much memory, so it also used 28 GB of disk. [All the timings](docs/timings.md).

**About 80 times faster than our last version.** With both writing every 20×20 position to disk on the same Mac, Forward Sieve took 11 min 39 s and this took 8.6 s.

**From trial division, to the sieve of Eratosthenes, to a stamp.** Our first solvers worked like trial division: take each board and test it against
the winning positions found so far. Forward Sieve worked like Eratosthenes: take each winning position and cross out every board that leads to it.
This one builds a whole pattern of crossings-out at once and stamps it onto hundreds of boards at a time. [How it works →](docs/how-it-works.md)

## More results

- [All 46 doubles and the only triple, as text](docs/openings.md), with credits
- [Winning position counts, 1×1 to 24×24](docs/counts.md)
- Every winning position, to download:
  - [**21×21**](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v13): 1,825,627,339 positions, 4.4 GB in 3 parts
  - [**20×20**](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v11-20x20): 451,253,296 positions, 1.1 GB in one file
  - [Step by step](docs/catalogs.md): unpack one, make your own, check that it matches, look a board up
- [Every version so far](docs/history.md)
- [Chomp elsewhere](docs/related.md): papers, other solvers and open problems

The solver's sorted 20×20 output is byte-for-byte identical to the one our older solver made, and small boards are checked against a separate slow solver.

## Run it yourself

```sh
make
./chomp 20 20 12              # width, height, workers: count them
./chomp 20 20 12 out.bin      # write them all to a file
./chomp 13 13 12 openings     # every winning first bite, for every rectangle
```

You need a C++17 compiler. `make check` tests your build.

## Get in touch

Working on Chomp too? Found a new double, a mistake, or an earlier source? Email [george.yanceyjr@gmail.com](mailto:george.yanceyjr@gmail.com?subject=Chomp) or [open an issue](https://github.com/georgeyanceyjr-hash/chomp-fast/issues/new). New results are welcome, and you'll be credited.
