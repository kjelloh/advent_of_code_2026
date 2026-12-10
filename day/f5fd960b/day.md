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

* Looking at the input I see that each robot and shelter are in its own rectangle.
* And no robot seem to be able to stray off into another robots shelter?

That means we can apply a shortest-path in a maze algorithm for each robot and be sure they do not fight for the same shelter?

* I suppose that could be the change for part 2?

I went ahead and designed a 'flood fill dijkstra'.

```cpp
    // Dijkstra
    auto start = robots[0];
    auto end = shelters[0];
    std::print("\n{} -> {}",start,end);
    std::map<vec_t,std::tuple<size_t,vec_t>> tracked{}; // dijkstra pos -> distance,prev
    tracked[start] = std::make_tuple(
        std::numeric_limits<size_t>::max()
        ,vec_t{}
    );
    using state_t = std::tuple<vec_t,size_t>; // pos,distance
    std::deque<state_t> q{};
    q.push_back(std::make_tuple(start,0)); // at start traveled 0 steps
    std::set<state_t> seen{};
    std::vector<vec_t> dps {
        {-1,0} // up
        ,{0,1} // right
        ,{1,0} // down
        ,{0,-1} // left
    };
    while (q.size() > 0) {
        auto current = q.front();
        q.pop_front();

        std::print("\n{}",current);

        auto [at,distance] = current;

        // There?
        if (at == end) {
            result = distance;
            std::print("\nEND {}",current);
            break;
        }

        // Explore
        auto [x,y] = at;
        for (auto dp : dps) {
            auto [dx,dy] = dp;
            auto nx = x+dx;
            auto ny = y+dy;

            // Bounds (redundant? Bounded by '#')
            if (nx > X) continue;
            if (ny>Y) continue;
            if (nx < 0) continue;
            if (ny < 0) continue;

            auto next = std::make_pair(nx,ny);

            // obstacle
            auto ch = region[nx][ny];
            if (ch=='#') continue;


            // expand tracked
            if (not tracked.contains(next)) {
                // init
                tracked[next] = std::make_tuple(
                    std::numeric_limits<size_t>::max() 
                    ,vec_t{}
                );
            }

            // Better?
            auto& entry = tracked[next];
            auto& [best,prev] = entry;
            if (distance < best) {
                best = distance;
                prev = at;

                std::print("\n{} <- {} tracked:{}",next,at,entry);

                // Explore
                q.push_back({
                    next
                    ,distance+1
                });

            }
        }        
    }
```

