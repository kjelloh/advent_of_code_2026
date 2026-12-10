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

I now realize I have no protection against back tracking!

* I am not using seen yet.
* Here I often gets confused.
* Where do I update seen?
* Where do I check seen?

So it should be simple. I don't know why I so often get this wrong?

* We are to identify the situation that we know we do not need to revisit a position.
* This is when we have 'sucked out' all information we need form it.
* Can we do this already when we pop the current from the queue?

    * No! We need to keep it out of seen until we have checked if it is already in there.
    * So we need to process the position up until we know to explore its neighbors?

* Now the point where I get confused is that I have two options where to check for 'seen'

    * One is before we go ahead and explore neighbors
    * The other is before we push a neighbor for exploration.
    * To mee these seems to be the same situation?
    * But I have had trouble with this.

* So is there a difference in behavior if I check for seen on current or on next?

AHA! I did it AGAIN!

* I thought this was the thing to do after 'there?'

```cpp

        // There?
        // ...

        // seen?
        if (seen.contains(current)) continue;
        seen.insert(current);
```

* Problem is that I made seen look for 'same state'
* And I chose state as both distance and position.
* ANd as traveled distance goes up I WILL backtrack (longer and longer traveled)

The correct thing to do is to only check for 'visited' position!

```cpp
    std::set<vec_t> visited{};
    // ...
    // while

        // There?
        // ...

        // visited?
        if (visited.contains(at)) continue;
        visited.insert(at);
```

GREAT! Now I think I understand this! And our log shows no back tracking

```text
(5, 5) -> (1, 1)
((5, 5), 0)
(5, 4) <- (5, 5) tracked:(0, (5, 5))
((5, 4), 1)
(5, 5) <- (5, 4) tracked:(1, (5, 4))
(5, 3) <- (5, 4) tracked:(1, (5, 4))
((5, 5), 2)
((5, 3), 2)
(5, 2) <- (5, 3) tracked:(2, (5, 3))
((5, 2), 3)
(5, 1) <- (5, 2) tracked:(3, (5, 2))
((5, 1), 4)
(4, 1) <- (5, 1) tracked:(4, (5, 1))
((4, 1), 5)
(3, 1) <- (4, 1) tracked:(5, (4, 1))
((3, 1), 6)
(2, 1) <- (3, 1) tracked:(6, (3, 1))
(3, 2) <- (3, 1) tracked:(6, (3, 1))
((2, 1), 7)
(1, 1) <- (2, 1) tracked:(7, (2, 1))
((3, 2), 7)
(3, 3) <- (3, 2) tracked:(7, (3, 2))
((1, 1), 8)
END ((1, 1), 8)
```

No the task was to aggregate up this solution for one robot.

* I made lambda solve_robot for what I had and called to to aggregate over robots and shelters

```cpp
        size_t result{};

        for (int i=0;i<robots.size();++i) {
            auto start = robots[i];
            auto end = shelters[i];
            auto best = solve_robot(start,end);
            result += best;
            std::print("\nbest:{} -> result:{}",best,result);

        }

        std::print("\n\nresult:{}",result);
```

* I made lambda solve_region for the code that solved for all robots and looped over input regions.

```cpp
    std::vector<size_t> results{};

    for (auto const& section : sections) {
        results.push_back(solve_region(section));
    }

    auto answer = std::accumulate(
         results.begin()
        ,results.end()
        ,size_t{1}
        ,[](auto acc, auto x){
            acc *= x;
            return acc;
        }
    );

    std::print("\n\nanswer:{}",answer);

```

And this worked for part 1! GREAT!

I like my new approach to solving these puzzles.

* No premature fancy architecture or type-design.
* Vanilla C++ containers makes std::print work on them out-of-the-box!