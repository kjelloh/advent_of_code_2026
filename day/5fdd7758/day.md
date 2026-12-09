# --- Day 9: Peaceful Parlor ---

Oh my!

We are to PARTIALLY repair a damaged PCB. And then calculate how long it would take to print the replacement.

See the full puzzle description [Advent of code 2026 day 9](https://adventofcode.com/2026/day/9).

Let's look at the example.

```text
  0123456
0 ...#..
1 ......
2 F...F.
3 L..7..
4 ......
5 ...#..
```

What are the rules?

* Every tile shall be an obstruction '#' or a trace "|-F7LJ" (horizontal, vertical, corners)
* Every '.' is a damaged trace and should be repaired.
* Each tile is connected to two other tiles (no T-shapes)
    * So we are to determine the tile that repairs a '.'
* But there seems to be tiles we are not able to determine?

The best we can do is supposed to be:

```text
  0123456
0 F-7#F7
1 L.....
2 F..JF.
3 L..7..
4 F.....
5 L-J#LJ
```

