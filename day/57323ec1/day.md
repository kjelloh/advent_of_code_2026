# --- Day 7: Lava Flows ---

Full puzzle description at [Advent of code 2026 day 7](https://adventofcode.com/2026/day/7).

We are to locate a 'shovel' given a list of location descriptions.

```text
A is at 10606,13707
B is +17,-161 from A
C is -91,+60 from D
E is at 10379,13888
G is +0,-0 from H
SHOVEL is between F and C
F is at 9960,13817
D is between E and B
```

So the puzzle seems to be to expand our search space by 'filling in the blanks' until the 'blanks' we need to locate the shovel is known. 

The puzzle warns us that 'there are a lot of extra unrelated instructions'

Does this mean we should start at the shovel and work backwards?

* Then we avoid filling in 'blanks' that does not help us?

The real input uses text as location names.

```text
...
HKKD is between BRF and HWQR
SKPSCW is at 20512,17353
...
```

What type of 'blanks' do we have?

* We have exact locations 'aaa is at xxx,yyy'
* We have translation locations 'aaa is +/- from bbb' 
* We have relative locations 'aaa is between bbb and ccc'

How do we parse this?

* Can we simplify by looking for a telling in the input?
* 'is at' tells us the form 'label ... fix position'
* 'is' and 'from' tells us the form 'label ... translation vector ... label'
* 'is between' tells us the form 'aaa ... bbb and ccc' 