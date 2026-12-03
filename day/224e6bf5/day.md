# --- Day 3: Foggy Forest ---

See full puzzle description at [Advent of code 2026 day 3](https://adventofcode.com/2026/day/3).

We are to count squares!

We get a grid with trees on it.

And we are to count all occurrences where four trees are located in the corner of an imagined square.

I went for counting trees that are located att the upper left corner of such a square.

```cpp
bool is_upper_left_corner(Grid const& grid,Vec pos) {
    bool result{false};
    // std::print("\nis_upper_left_corner(){}?",pos.to_string());
    Vec dc{0,1};
    Vec dr{1,0};
    auto lower_left_corner_candidate = pos+dr;
    auto upper_right_corner_candidate = pos+dc;
    while(grid.on_grid(lower_left_corner_candidate) and grid.on_grid(upper_right_corner_candidate)) {
        if (grid.at(lower_left_corner_candidate) == '#' and grid.at(upper_right_corner_candidate) == '#') {
            // Three corners!
            Vec lower_right_corner_candidate{
                 .row=lower_left_corner_candidate.row
                ,.col = upper_right_corner_candidate.col
            };
            if (grid.at(lower_right_corner_candidate) == '#') {
                // std::print("\n\tlower right {}",lower_right_corner_candidate.to_string());
                return true;
            }
        }
        lower_left_corner_candidate = lower_left_corner_candidate+dr;
        upper_right_corner_candidate = upper_right_corner_candidate+dc;
    }
    return result;
}
```

* It walks to the right and down from a tree position.
* We walk until both those scanned positions also contains a tree.
* Then if the fourth corner is also a tree we have found a square.

This works until we get to upper left corners that is shared by several squares!