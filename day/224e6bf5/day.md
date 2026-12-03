# --- Day 3: Foggy Forest ---

See full puzzle description at [Advent of code 2026 day 3](https://adventofcode.com/2026/day/3).

We are to count squares!

We get a grid with trees on it.

And we are to count all occurrences where four trees are located in the corner of an imagined square.

I went for counting trees that are located att the upper left corner of such a square.

```cpp
size_t upper_left_corner_square_count(Grid const& grid,Vec pos) {
    size_t result{0};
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
                ++result;
            }
        }
        lower_left_corner_candidate = lower_left_corner_candidate+dr;
        upper_right_corner_candidate = upper_right_corner_candidate+dc;
    }
    if (result > 0) {
        std::print("\nupper_left_corner_square_count({}) = {}",pos.to_string(),result);
    }

    return result;
}

```

With the main engine locating candidates and ask for potential square counts.

```cpp
void solve_for(int part,std::istream& in) {
    auto in_str = in_to_string(in);
    std::print("\nsolve_for p{}\n{}",part,in_str);
    auto lines = string_to_lines(in_str);
    auto grid = lines_to_string_grid(lines);

    size_t result{};
    for (int64_t r=0;r<grid.row_count();++r) {
        for (int64_t c=0;c<grid.col_count();++c) {
            Vec pos{.row=r,.col=c};
            if (grid.at(pos) == '#') {
                auto candidate_count = upper_left_corner_square_count(grid,pos);
                if (candidate_count>0) {
                    result += candidate_count;
                    std::print(" acc:{}",result);
                }
            }
        }
    }

}
```
