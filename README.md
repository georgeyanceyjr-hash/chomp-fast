<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="assets/logo-dark.svg">
    <img src="assets/logo-light.svg" width="560" alt="chomp-fast">
  </picture>
</p>

<p align="center"><b>The winning position finder.</b><br>
Every winning position in <a href="https://en.wikipedia.org/wiki/Chomp">Chomp</a>, on every board up to 22×22.</p>

<p align="center">
  <a href="https://github.com/georgeyanceyjr-hash/chomp-fast/actions/workflows/check.yml"><img src="https://github.com/georgeyanceyjr-hash/chomp-fast/actions/workflows/check.yml/badge.svg" alt="check"></a>
</p>

In Chomp, two players take turns biting a chocolate bar. Pick a square, and it goes along with everything above it and to its right.
Whoever eats the poisoned corner loses.

A **winning position** here is one you want to leave your opponent: whatever they bite, you can win. (Mathematicians call these P-positions.)
The bar in the logo is one of them.

## Run it

```sh
make
./chomp 20 20 12              # width, height, workers: count them
./chomp 20 20 12 out.bin      # write them all to a file
./chomp 13 13 12 openings     # every winning first bite, for every rectangle
```

You need a C++17 compiler. `make check` tests your build.

## How fast?

| Board | Time | Winning positions |
|---|---:|---:|
| 18×18 | 2.7 s | 37,993,832 |
| 19×19 | 9.6 s | 146,561,777 |
| 20×20 | 35 s | 451,253,296 |
| 21×21 | 2 min 39 s | 1,825,627,339 |
| 22×22 | 16 min 11 s | 5,943,237,416 |

Counting only, on two cloud CPU cores (2.3 GHz Xeon). The previous version took 97 s for 18×18 on the same machine.

The trick: write a board's edge as 0s and 1s, and every bite becomes a *sort*. That lets one instruction handle hundreds of boards.
[How it works →](docs/how-it-works.md)

## Results

- **[Rectangles with more than one winning first bite](docs/openings.md)**: all 42 known doubles and the only known triple, with credits
- [Winning position counts, 1×1 to 22×22](docs/counts.md)
- [The complete 20×20 catalog](https://github.com/georgeyanceyjr-hash/chomp-fast/releases/tag/v11-20x20), 451 million positions to download
- [Every version so far](docs/history.md)
- [Chomp elsewhere](docs/related.md): papers, other solvers and open problems

The sorted 20×20 output is byte-for-byte identical to that catalog, and small boards are checked against a separate slow solver.

By George Yancey.
