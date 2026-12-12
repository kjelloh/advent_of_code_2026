# --- Day 12: Unfathomable Workshop ---

## 20261212

WOW! Todays puzzle is a mouthful ([Advent of code 2026 day 1](https://adventofcode.com/2026/day/12))

* We have an input of lines organized into sections organized into rooms with an ID and two grids
* We have a grid to navigate that is HUGE!
* Not only that, we must first generate it recursively based on the input information!

First of all. Today I promise myself to go really basic plus explore the clues EXTREMELY careful!

Sp I quickly got a first version of parsing into a model.

```cpp
int main(int argc,char * argv[]) {
    std::ifstream in{argv[1]};
    auto s = in_to_string(in);
    auto lines = string_to_lines(s);
    auto sections = to_sections_view(lines);
    using grid_t = std::vector<std::string_view>;
    using rooms_t = std::map<char,std::tuple<grid_t,grid_t>>;
    rooms_t rooms{};
    for (int i=0;i<sections.size();++i) {
        size_t room_ix = i/3;
        size_t part_ix = i%3;
        std::print("\n{}",part_ix);
        if (part_ix==0) {
            // Trust there is always three parts
            auto [_1,rt] = to_split_view(sections[i][0],' ');
            char room_id = rt[1];
            std::print("\nid:{}",room_id);
            rooms[room_id] = std::make_tuple(sections[i+1],sections[i+2]);
        }
    }
    std::print("\n{}",rooms);
    return 0;
}
```

Which seems to print a valid model for the example input?

```text
{'2': (["92299", "222t2", "222t2", "9t222", "29229"], ["##.##", "#..##", "..#..", "##..#", "##.##"]), '9': (["92229", "ttt9t", "t2ttt", "t9t29", "9tt9t"], ["##.##","###.#", "..#..", "#.###", "##.##"]), 'T': (["92tt9", "2929t", "TTt2T", "ttt29", "99t9t"], ["##.##", "##..#", "..#..", "#...#", "##.##"]), 't': (["t9tt9", "9t2tt", "t9t9t", "tt22t", "9tt29"], ["##.##", "##..#", "..#..", "#..##", "##.##"])}
```

OK. Lets see if we can correctly expand the room 'T' with the 'mondane' room of the rooms indicated.

I designed the scaffolding for the first test.

```cpp
namespace test {
    const char* expected  = R"(##.####.####.####.####.##
###.##..####..###..####.#
..#....#....#....#....#..
#.#####..##..###..###.###
##.####.####.####.####.##
##.####.####.####.####.##
#..#####.##..#####.###..#
..#....#....#....#....#..
##..##.#####..##.####..##
##.####.####.####.####.##
##.####.####.####.####.##
##..###..###..##..####..#
..#....#....#....#....#..
#...##...##..####..##...#
##.####.####.####.####.##
##.####.####.####.####.##
##..###..###..##..#####.#
..#....#....#....#....#..
#..###..###..####..##.###
##.####.####.####.####.##
##.####.####.####.####.##
###.####.###..####.###..#
..#....#....#....#....#..
#.####.####..###.####..##
##.####.####.####.####.##)";

    bool test_0(rooms_t const& rooms) {
        std::istringstream in{expected};
        auto s = in_to_string(in);
        auto expected = string_to_lines(s);
        grid_t expanded{};

        return (expanded == expected);
    }
} // test

```


