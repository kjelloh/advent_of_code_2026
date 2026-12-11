# --- Day 11: Sprawling Warehouse ---

Today we are to run a funny looking program to produce an integer.

See the full puzzle description here [Advent of code 2926 day 11](https://adventofcode.com/2026/day/11)

An example program shows the instructions possible.

```text
acc = acc + 48 if acc < 460
acc = 1538 - acc
acc = 2109 - acc if acc > 1055
acc = acc + 513
acc = acc + -8 if acc > 1554
acc = 3937 - acc
acc = 4773 - acc if acc > 2385
acc = acc + 1 if acc > 2380
acc = 4765 - acc if acc < 2382
acc = acc + -1 if acc < 2384
acc = 4769 - acc if acc < 2385
acc = acc + -359
```

I wonder if a list of tokens could serve as the model of each instruction?

