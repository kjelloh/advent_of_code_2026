# --- Day 10: Icy Expanse ---

Today I wrote the cpp-file from scratch.

I wanted to be bothered ONLY with teh code I actually need to solve the puzzle.

So my initial parse was really short.

```cpp
#include <print>
#include <fstream>

#include "in_to_string.cpp"
#include "string_to_lines.cpp"
#include "to_sections_view.cpp"

int main(int argc,char* argv[]) {
    std::ifstream in{argv[1]};
    auto s = in_to_string(in);
    auto lines = string_to_lines(s);
    auto sections = to_sections_view(lines);

    std::vector<std::string> region{};
    for (auto const& row : sections[0]) {
        region.push_back(std::string(row));

    }

    std::vector<std::pair<int,int>> shelters{};
    std::vector<std::pair<int,int>> robots{};
    for (uint r=0;r<region.size();++r) {
        for (uint c=0;c<region[0].size();++c) {
            if (region[r][c] == '@') shelters.push_back(std::make_pair(r,c));
            if (region[r][c] == 'S') robots.push_back(std::make_pair(r,c));
        }
    }
    std::print("\n{} {}",shelters,robots);

    return 0;
}
```

NICE!

Now to the hard part. How do I find the shortest path for each robot to its nearest shelter?