# Rectangles with more than one winning first bite

A full rectangle almost always has exactly one winning first bite. These are all the exceptions we know of:
**45 doubles and one triple, 42×10.**

Sizes are columns × rows. Bites are (column,row), counted from the poison at (1,1). Flipped copies are listed once.
The same list is in [openings.csv](openings.csv). To see the winning bites of every solved rectangle, open the **[scrollable grid](https://georgeyanceyjr-hash.github.io/chomp-fast/)**.
For a picture of each board below, see the **[illustrated list](https://georgeyanceyjr-hash.github.io/chomp-fast/doubles.html)**.

| Rectangle | All winning first bites | First published by | Checked here |
|---|---|---|:---:|
| 13×6 | (12,4), (9,5) | Ekhad and Zeilberger, 2018 ‡ | ✓ |
| 93×6 | (52,2), (39,3) | Padhi, Aug 2026 |  |
| 29×7 | (25,6), (20,7) | Padhi, Aug 2026 | ✓ |
| 30×7 | (21,4), (20,5) | Padhi, Aug 2026 | ✓ |
| 57×7 | (42,3), (26,4) | Padhi, Aug 2026 |  |
| 143×7 | (111,5), (110,6) | Kitajima, Dec 2026 † |  |
| 10×8 | (9,4), (6,5) | Thompson and Beeler, 1970s | ✓ |
| 22×8 | (9,2), (7,3) | Padhi, Aug 2026 | ✓ |
| 23×8 | (18,7), (16,8) | Padhi, Aug 2026 | ✓ |
| 73×8 | (66,6), (57,7) | Kitajima, Dec 2026 † |  |
| 83×8 | (55,6), (48,7) | Kitajima, Dec 2026 † |  |
| 89×8 | (40,4), (35,5) | Kitajima, Dec 2026 † |  |
| 101×8 | (56,4), (54,5) | Kitajima, Dec 2026 † |  |
| 10×9 | (8,7), (5,9) | Ekhad and Zeilberger, 2018 | ✓ |
| 26×9 | (11,2), (10,4) | Padhi, Aug 2026 | ✓ |
| 14×10 | (13,5), (9,7) | Ekhad and Zeilberger, 2018 | ✓ |
| 29×10 | (16,6), (12,8) | Padhi, Aug 2026 | ✓ |
| 33×10 | (23,7), (18,9) | Padhi, Aug 2026 | ✓ |
| 35×10 | (24,7), (21,8) | Padhi, Aug 2026 | ✓ |
| **42×10** | **(36,5), (30,7), (26,8)** | Padhi, Aug 2026 | ✓ |
| 18×11 | (17,9), (16,10) | Kitajima, 2025 | ✓ |
| 20×11 | (5,3), (3,5) | Kitajima, 2025 | ✓ |
| 25×11 | (19,4), (7,6) | Kitajima, Dec 2026 † | ✓ |
| 33×11 | (18,4), (15,5) | Kitajima, Dec 2026 † | ✓ |
| 37×11 | (21,2), (9,3) | Kitajima, Dec 2026 † | ✓ |
| 54×11 | (36,6), (31,10) | Kitajima, Dec 2026 |  |
| 13×12 | (11,10), (9,11) | Ekhad and Zeilberger, 2018 | ✓ |
| 20×12 | (11,6), (4,11) | Kitajima, 2025 | ✓ |
| 24×12 | (20,8), (17,9) | Kitajima, Dec 2026 † | ✓ |
| 45×12 | (23,6), (18,8) | Kitajima, Dec 2026 † |  |
| 16×13 | (6,5), (5,11) | Kitajima, 2025 | ✓ |
| 20×13 | (19,10), (16,11) | Kitajima, 2025 | ✓ |
| 22×13 | (12,7), (9,8) | Kitajima, Dec 2026 † | ✓ |
| 26×13 | (23,10), (19,11) | Kitajima, Dec 2026 † | ✓ |
| 31×13 | (14,2), (9,4) | Kitajima, Dec 2026 † | ✓ |
| 36×13 | (24,8), (23,12) | Kitajima, Dec 2026 | ✓ |
| 16×14 | (12,3), (10,9) | Kitajima, 2025 | ✓ |
| 23×14 | (14,6), (12,7) | Kitajima, Dec 2026 † | ✓ |
| 29×15 | (25,10), (17,14) | Kitajima, Dec 2026 † | ✓ |
| 30×15 | (10,5), (9,6) | Kitajima, Dec 2026 † | ✓ |
| 33×16 | (8,4), (7,9) | **The chomp-fast project, Dec 2026** | ✓ |
| 23×17 | (21,10), (14,11) | Kitajima, Dec 2026 † | ✓ |
| 22×19 | (14,7), (10,8) | Kitajima, Dec 2026 † | ✓ |
| 24×19 | (21,15), (14,17) | Kitajima, Dec 2026 | ✓ |
| 27×19 | (11,8), (6,13) | **The chomp-fast project, Dec 2026** | ✓ |
| 23×22 | (17,13), (16,16) | **The chomp-fast project, Dec 2026** | ✓ |

† Also found independently in the chomp-fast project.<br>
‡ [Science News](https://www.sciencenews.org/article/chaotic-chomp) said in 2006 that 13×6 has two winning first bites, without giving them or naming who found them.<br>
✓ Recomputed with this solver, with the same answer.

"First published" means the earliest public source we could find. If we have missed one, please email [george.yanceyjr@gmail.com](mailto:george.yanceyjr@gmail.com?subject=Chomp) or [open an issue](https://github.com/georgeyanceyjr-hash/chomp-fast/issues/new).

### How credit works

A rectangle is credited to whoever first **published its winning bites**, or a table they can be read straight from. Saying it was solved is not enough, and the results have to be online where anyone can check them now. The only exceptions are the historical sources: Schuh, Gale, *Winning Ways*, and Thompson and Beeler. If older results turn up again and can be checked, we'll update the credit.

- **Brouwer.** The 2005 paper by Brouwer, Horváth, Molnár-Sáska and Szabó says the three-row boards were solved, but does not list the bites. The credit is for the full lists on [Andries Brouwer's Chomp page](https://aeb.win.tue.nl/games/chomp.html), in files dated December 2004.
- **Garg.** Four rows up to 500 columns come from his [April 2026 data](https://doi.org/10.5281/zenodo.19543929). He announced results up to 3000 columns in May 2026 and published that data on 17 December. Kitajima had listed the bites up to 1000 columns on 3 December.
- **O'Gorman.** Kevin O'Gorman [solved every board up to 16×16 in 2013](https://doi.org/10.3233/ICG-2013-36104). The article does not list the bites. It says the solutions were on his website, which is no longer online, so they cannot be checked and are not credited here.
- **The historical sources.** We have not seen all of the originals. These credits rest on what later papers say about them.

## New: 27×19, 33×16 and 23×22

27×19 has two winning first bites, (11,8) and (6,13). We found it on 26 December 2026 while filling in the grid, and could not find it published anywhere.
Two separate runs, on 27×20 and 29×19, gave the same answer.

33×16 has two winning first bites, (8,4) and (7,9). We found it the same day, and could not find it published anywhere.
Two more runs gave the same answer, one with a different block size and one solving the board the other way round (16×33).

23×22 has two winning first bites, (17,13) and (16,16). We found it the same day while solving 23×23, and could not find it published anywhere.
It was confirmed on a second computer with a different processor and build, solving the board the other way round (22×23).

## Who is credited

| Who | Boards on the grid | In the table above |
|---|---:|---:|
| [Frederik Schuh, 1952](https://aeb.win.tue.nl/games/chomp.html) | every board with one or two rows, and every square |  |
| [Ken Thompson and M. Beeler, 1970s](https://aeb.win.tue.nl/games/chomp.html) | 1 | 1 |
| [David Gale, 1974](https://doi.org/10.2307/2319446) | 99 |  |
| [Elwyn Berlekamp, John Conway and Richard Guy, *Winning Ways*, 1982](https://en.wikipedia.org/wiki/Winning_Ways_for_Your_Mathematical_Plays) | 11 |  |
| [Doron Zeilberger, 2001](https://sites.math.rutgers.edu/~zeilberg/mamarim/mamarimhtml/chomp.html) | 83 |  |
| [Andries Brouwer, 2004](https://aeb.win.tue.nl/games/chomp.html) | 817 |  |
| [Shalosh B. Ekhad and Doron Zeilberger, 2018](https://sites.math.rutgers.edu/~zeilberg/mamarim/mamarimhtml/chompc.html) | 43 | 4 |
| [Taichi Kitajima, 2025](https://github.com/Kitatai/chomp-memoized-search) | 79 | 6 |
| [Arnav Garg, April 2026](https://doi.org/10.5281/zenodo.19543929) | 480 |  |
| [Jaideep Sai Padhi, August 2026](https://arxiv.org/abs/2608.11290) | 410 | 11, with the triple |
| [Taichi Kitajima, December 2026](https://github.com/Kitatai/chomp-forward-sieve) | 1,041 | 21 |
| [The chomp-fast project, December 2026](https://github.com/georgeyanceyjr-hash/chomp-fast) | 40 | 3 |

## How far has this solver looked?

Every rectangle that fits in 300×4, 51×5, 50×6, 49×7, 48×8, 47×9, 46×10, 45×11, 44×12, 43×13, 39×14, 33×17, 31×18, 29×19, 27×20, 24×24, either way up. Where it overlaps with Kitajima's survey, every answer agrees.
These 40 sizes we could not find published before: 41–43 columns by 13 rows; 37–39, 41–42 columns by 14 rows; 33 columns by 15 rows; 30–33 columns by 16 rows; 28–33 columns by 17 rows; 26–31 columns by 18 rows; 25–29 columns by 19 rows; 23–27 columns by 20 rows; 23–24 columns by 21 rows; 23–24 columns by 22 rows; 24 columns by 23 rows.

Squares always have exactly one, (2,2). That is a theorem, not a search result.

## Make this list yourself

```sh
./chomp 42 10 12 openings 30 | awk 'NF>2'
```

This solves every rectangle up to 42 columns by 10 rows, using 12 workers. `openings` prints the winning first bites of each one,
and `30` is a speed setting that suits long thin boards. The `awk` part hides every rectangle with only one winning bite, so only the exceptions are left.
