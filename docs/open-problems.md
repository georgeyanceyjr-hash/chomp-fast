# Open problems in Chomp

Questions nobody has answered yet, with links to where they are asked.

**Winning bites**
- **What wins on a 1001×1003 board?** Ekhad and Zeilberger promise a $500 donation to the OEIS for the answer. [Their challenge](https://sites.math.rutgers.edu/~zeilberg/mamarim/mamarimhtml/chompc.html)
- **Is there another triple?** 42×10 is the only flat board known with three winning first bites. In 3D they are [much more common](https://georgeyanceyjr-hash.github.io/chomp-fast/doubles-3d.html). Nobody knows where the next one is, or whether there are infinitely many. [Padhi, section 4.7](https://arxiv.org/abs/2608.11290)
- **Do doubles like to sit side by side?** 29×7 and 30×7 are both doubles, and so are 22×8 and 23×8. On our grid it [looks like luck](https://georgeyanceyjr-hash.github.io/chomp-fast/patterns.html), but nobody has proved it. [Padhi, section 4.7](https://arxiv.org/abs/2608.11290)
- **Can a board with 4 or 5 rows be a double?** There are none up to 12,000 columns with 4 rows, or 1,600 columns with 5. This one comes from [our grid](https://georgeyanceyjr-hash.github.io/chomp-fast/grid.html).

**Three and four rows**
- **Is there a fast way to tell who wins with three rows?** Zeilberger calls this the "BIG PROBLEM". [Chomp, recurrences and chaos(?)](https://sites.math.rutgers.edu/~zeilberg/mamarim/mamarimPDF/byrnes.pdf)
- **Why do three-row winning bites always land in the same two places?** On long boards the bite is about 59% of the way along in row 2, or about 71% in row 3. Nobody has proved that it stays that way. [Brouwer and others, sections 8.4 and 8.6](https://emis.univie.ac.at/journals/INTEGERS/papers/fg7/fg7.pdf)
- **What shapes do four-row P-positions take?** They seem to fall into two families, and nobody knows a rule for which one comes next. [Garg, sections 4.7 and 8](https://arxiv.org/abs/2604.25952)

**Bigger questions**
- **Who wins 3D Chomp on a block that goes on forever in all three directions?** David Gale asked this one. [Unsolved problems in combinatorial games, D1](https://library.slmath.org/books/Book71/files/GONC6-04.pdf)
- **Can a computer always find a winning bite quickly, however big the board?** [Soltys and Wilson](https://www.researchgate.net/publication/220543585_On_the_Complexity_of_Computing_Winning_Strategies_for_Finite_Poset_Games)

**Answered**
- **Is there always just one winning first bite?** No. Ken Thompson and M. Beeler found the first double, 10×8, in the 1970s. [Brouwer's page](https://aeb.win.tue.nl/games/chomp.html)
- **Can a board with 3 rows be a double?** No. It always has exactly one winning first bite. [Sheiner, 2026](https://arxiv.org/abs/2605.23837)
- **Can three first bites win?** Yes, on 42×10. [Padhi, 2026](https://arxiv.org/abs/2608.11290)
- **Does biting off only the far corner always lose, with three or more rows and columns?** Gale thought so ([Brouwer and others, section 7.2](https://emis.univie.ac.at/journals/INTEGERS/papers/fg7/fg7.pdf)). It doesn't: that bite wins on [11×6](https://georgeyanceyjr-hash.github.io/chomp-fast/grid.html#11x6), [15×6](https://georgeyanceyjr-hash.github.io/chomp-fast/grid.html#15x6) and [27×6](https://georgeyanceyjr-hash.github.io/chomp-fast/grid.html#27x6). We know of no others.

Know one we've missed, or solved one? Email [george.yanceyjr@gmail.com](mailto:george.yanceyjr@gmail.com?subject=Chomp) or [open an issue](https://github.com/georgeyanceyjr-hash/chomp-fast/issues/new).
