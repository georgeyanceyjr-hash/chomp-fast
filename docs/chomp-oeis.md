# Chomp OEIS

Lists of numbers from Chomp in the [On-Line Encyclopedia of Integer Sequences](https://oeis.org), with the first numbers in each. A [Grundy value](https://en.wikipedia.org/wiki/Sprague%E2%80%93Grundy_theorem) of 0 means a P-position.

**Three rows**
- [A029899](https://oeis.org/A029899): How many P-positions have up to three rows and n columns. *Submitted by Fred Lunnon, 1999. More by Sean A. Irvine, 2020. Starts at n = 0.* 0, 1, 3, 5, 7, 10, 13, 17, 20, 25, 29, 33, 39, 44, 51, 56, 62, 70, 76, 85, 92, 100, 110, 121, 129, 137
- [A029900](https://oeis.org/A029900): The widths where the winning first bite is in row 2. *Submitted by Fred Lunnon. More by Sean A. Irvine, 2020.* 1, 3, 4, 6, 8, 10, 11, 13, 15, 16, 18, 20, 21, 24, 25, 27, 28, 30, 32, 34, 35, 37, 39, 40, 42, 44
- [A029901](https://oeis.org/A029901): The widths where the winning first bite is in row 3. *Submitted by Fred Lunnon. More by Sean A. Irvine, 2020.* 2, 5, 7, 9, 12, 14, 17, 19, 22, 23, 26, 29, 31, 33, 36, 38, 41, 43, 46, 47, 50, 52, 55, 58, 61, 62
- [A029902](https://oeis.org/A029902): The winning column on each board in A029901, minus one. *Submitted by Fred Lunnon. More by Sean A. Irvine, 2020.* 1, 3, 4, 6, 8, 10, 12, 13, 15, 16, 18, 20, 21, 23, 25, 27, 29, 30, 32, 33, 35, 37, 39, 41, 43, 44
- [A029905](https://oeis.org/A029905): The shortest rows where one gap repeats forever. *Submitted by Fred Lunnon.* 0, 2, 5, 7, 9, 11, 14, 17, 19, 22, 24, 26, 28, 31, 34, 36, 38, 40, 42, 45
- [A029903](https://oeis.org/A029903): The gap between the two longer rows that repeats forever, for each shortest row in A029905. *Submitted by Fred Lunnon, 1999.* 1, 2, 4, 5, 6, 7, 9, 11, 12, 14, 15, 16, 17, 19, 21, 22, 23, 24, 25, 27
- [A029904](https://oeis.org/A029904): Where each of those gaps starts to repeat. *Submitted by Fred Lunnon.* 0, 2, 7, 10, 12, 19, 20, 24, 27, 31, 34, 36, 39, 44, 48, 50, 56, 60, 63, 63

**Four and five rows**
- [A395126](https://oeis.org/A395126): Four rows: the shortest row of every P-position, listed in order. *Submitted by Arnav Garg, 2026.* 0, 0, 0, 1, 0, 0, 1, 1, 0, 0, 1, 0, 2, 0, 2, 0, 2, 0, 0, 0, 2, 0, 2, 0, 2, 3
- [A152004](https://oeis.org/A152004): Four rows: every p where rows of p, p, r, r make a P-position. *Submitted by Csaba Beretka, 2008.* 3, 5, 7, 10, 13, 14, 24, 27, 30, 31, 33, 37, 39, 42, 46, 49, 51, 56, 59, 62, 66, 69, 71, 74, 76, 77
- [A152001](https://oeis.org/A152001): Five rows: every p where rows of p, r, r, r, r make a P-position. *Submitted by Csaba Beretka, 2008.* 1, 5, 7, 10, 14, 15, 18, 22, 25, 27, 31, 33, 35, 38, 42, 43, 48, 50, 53, 57, 59, 61, 67, 68, 71, 74
- [A152002](https://oeis.org/A152002): Five rows: every p where rows of p, p, r, r, r make a P-position. *Submitted by Csaba Beretka, 2008.* 4, 6, 9, 20, 24, 28, 29, 34, 36, 39, 47, 54, 60, 65, 69, 70, 72, 76, 77, 80, 84, 88, 91, 92, 95, 96
- [A152003](https://oeis.org/A152003): Five rows: every r where rows of p, p, p, r, r make a P-position. *Submitted by Csaba Beretka, 2008.* 2, 9, 12, 16, 21, 23, 25, 28, 31, 36, 39, 40, 43, 44, 51, 56, 57, 58, 59, 65, 66, 69, 79, 82, 84, 87

**Positions by size**
- [A112470](https://oeis.org/A112470): How many P-positions have n squares. *Submitted by Henry Bottomley, 2005. More by Timothy Herchen, 2021. Starts at n = 0.* 0, 1, 0, 1, 0, 3, 0, 3, 2, 5, 2, 3, 10, 9, 10, 9, 14, 17, 14, 23, 42, 45, 28, 55, 74, 67
- [A112471](https://oeis.org/A112471): How many N-positions have n squares. *Submitted by Henry Bottomley, 2005. Starts at n = 0.* 1, 0, 2, 2, 5, 4, 11, 12, 20, 25, 40, 53, 67, 92, 125, 167, 217, 280, 371, 467, 585, 747, 974, 1200, 1501, 1891
- [A112472](https://oeis.org/A112472): How many N-positions have n squares and exactly one winning bite. *Submitted by Henry Bottomley, 2005. Starts at n = 1.* 0, 2, 2, 5, 4, 10, 10, 18, 21, 28, 44, 56, 70, 85, 115, 150, 185, 250, 317, 384, 472, 589, 757, 931, 1139, 1416
- [A112473](https://oeis.org/A112473): How many N-positions have n squares and two or more winning bites. *Submitted by Henry Bottomley, 2005. Starts at n = 1.* 0, 0, 0, 0, 0, 1, 2, 2, 4, 12, 9, 11, 22, 40, 52, 67, 95, 121, 150, 201, 275, 385, 443, 570, 752, 924
- [A284686](https://oeis.org/A284686): All the winning bites on every position with n squares, added up. *Submitted by Thomas J Wolf, 2017. Starts at n = 1.* 0, 2, 2, 5, 4, 13, 14, 22, 31, 54, 65, 79, 122, 177, 239, 311, 402, 531, 653, 831, 1103, 1480, 1776, 2231, 2879, 3554

**Grundy values**
- [A069001](https://oeis.org/A069001): The Grundy value of a 3×n board. *Submitted by Michael Zahniser, 2002. More by Karl W. Heuer. Starts at n = 1.* 2, 4, 5, 9, 11, 12, 13, 16, 19, 21, 24, 26, 28, 31, 32, 35, 36, 39, 42, 41, 44, 46, 50, 52, 55, 56
- [A225366](https://oeis.org/A225366): The Grundy value of an n×n board. *Submitted by Patrick Devlin, 2013. More by Andrew Howroyd, 2026. Starts at n = 1.* 0, 2, 5, 6, 6, 13, 20, 13, 20, 19, 23, 41, 33, 29
- [A401278](https://oeis.org/A401278): How many positions have n squares, split up by Grundy value. The first number in each row is A112470. *Submitted by Andrew Howroyd, 2026.* 1, 0, 2, 1, 0, 2, 0, 0, 1, 4, 3, 0, 2, 0, 2, 0, 3, 0, 0, 4, 4, 3, 0, 0, 4, 2
- [A284687](https://oeis.org/A284687): How many positions have n squares and Grundy value 1. *Submitted by Thomas J Wolf, 2017. Starts at n = 1.* 0, 2, 0, 0, 0, 3, 0, 2, 4, 4, 8, 9, 8, 11, 16, 12, 38, 24, 36, 37, 54, 65, 72, 106, 100, 156
- [A284688](https://oeis.org/A284688): How many positions have n squares and Grundy value 2. *Submitted by Thomas J Wolf, 2017. Starts at n = 1.* 0, 0, 2, 1, 2, 0, 0, 0, 2, 2, 8, 2, 19, 0, 16, 16, 25, 14, 50, 30, 74, 64, 115, 62, 123, 120
- [A284689](https://oeis.org/A284689): How many positions have n squares and Grundy value 3. *Submitted by Thomas J Wolf, 2017. Starts at n = 1.* 0, 0, 0, 4, 0, 0, 4, 0, 4, 0, 6, 6, 8, 8, 8, 10, 15, 26, 17, 34, 39, 32, 73, 54, 99, 68
- [A284690](https://oeis.org/A284690): How many positions have n squares and Grundy value 4. *Submitted by Thomas J Wolf, 2017. Starts at n = 1.* 0, 0, 0, 0, 2, 4, 2, 2, 2, 0, 7, 4, 0, 14, 7, 18, 4, 28, 16, 30, 44, 65, 50, 83, 100, 174
- [A284692](https://oeis.org/A284692): How many positions have n squares and Grundy value 5. *Submitted by Thomas J Wolf, 2017. Starts at n = 1.* 0, 0, 0, 0, 0, 4, 2, 2, 5, 10, 4, 2, 9, 6, 2, 4, 18, 21, 8, 44, 26, 67, 54, 83, 96, 142
- [A284693](https://oeis.org/A284693): How many positions have n squares and Grundy value 6. *Submitted by Thomas J Wolf, 2017. Starts at n = 1.* 0, 0, 0, 0, 0, 0, 4, 4, 6, 4, 0, 10, 2, 18, 10, 13, 14, 18, 26, 25, 30, 41, 70, 72, 97, 85
- [A284780](https://oeis.org/A284780): How many positions have n squares and Grundy value 7. *Submitted by Thomas J Wolf, 2017. Starts at n = 1.* 0, 0, 0, 0, 0, 0, 0, 10, 0, 8, 6, 4, 10, 2, 14, 22, 14, 24, 30, 24, 30, 46, 56, 75, 64, 114
- [A284781](https://oeis.org/A284781): How many positions have n squares and Grundy value 8. *Submitted by Thomas J Wolf, 2017. Starts at n = 1.* 0, 0, 0, 0, 0, 0, 0, 0, 2, 8, 8, 8, 8, 14, 20, 22, 22, 24, 26, 20, 34, 34, 62, 50, 60, 67
- [A284782](https://oeis.org/A284782): How many positions have n squares and Grundy value 9. *Submitted by Thomas J Wolf, 2017. Starts at n = 1.* 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 2, 10, 12, 12, 20, 10, 24, 32, 44, 31, 38, 58, 66, 68, 82, 84
- [A284784](https://oeis.org/A284784): How many positions have n squares and Grundy value 10. *Submitted by Thomas J Wolf, 2017. Starts at n = 1.* 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 4, 10, 20, 18, 18, 22, 22, 46, 28, 54, 60, 58, 74, 90, 86
- [A284965](https://oeis.org/A284965): The same as A284687, counting only shapes that are their own mirror image. *Submitted by Thomas J Wolf, 2017. Starts at n = 1.* 0, 0, 0, 0, 0, 1, 0, 2, 0, 2, 0, 3, 0, 3, 0, 4, 0, 4, 0, 5, 0, 5, 0, 6, 0, 6

Know one we’ve missed? Email [george.yanceyjr@gmail.com](mailto:george.yanceyjr@gmail.com?subject=Chomp) or [open an issue](https://github.com/georgeyanceyjr-hash/chomp-fast/issues/new). The numbers come from the OEIS, under [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/).
