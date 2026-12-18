# --- Day 12: Unfathomable Workshop ---

## 20261218

I now took the time and refactored for a final solution.

```cpp
// DFS - Compress room with id at required level to a traced_t.
traced_t to_traced(size_t S,char id,size_t level,rooms_t const& rooms, seen_t& seen) {
    traced_t result{};

    if (seen.contains({id,level})) {
        return seen.at({id,level});
    }

    auto const& [recursive,mundane] = rooms.at(id);

    if (level==0) {
        // trace single mundane
        std::print("\nmundane:{}",mundane);
        for (auto trace : "-|JL7F") {
            if (auto maybe_best = to_shortest_path(trace,mundane)) {
                result[trace] = maybe_best.value();
            }
        }
        std::print("\n'{}' {}",id,result);
    }
    else {
        // expand to grid-of-traced
        grid_of_traced_t grid_of_traced(
             S
            ,std::vector<traced_t>(S,traced_t{})
        );
        for (uint r=0;r<S;++r) {
            for (uint c=0;c<S;++c) {
                char id = recursive[r][c];
                grid_of_traced[r][c] = to_traced(S,id,level-1,rooms,seen); // recurse
            }
        }

        // Then compress it to a new traced

        // try all six possible traces
        for (char trace : TRACES) {            
            if (auto maybe_best = to_shortest_path(S,trace,grid_of_traced)) {
                result[trace] = maybe_best.value(); // insert trace option
            }
        } // for trace

    } // else recursive

    seen[{id,level}] = result;
    std::print("\nto_traced {}:'{}' seen:{} -> traced:{}",level,id,seen.size(),result);

    return result;
} // to_traced

```

And the final result now reads quite well.

```cpp
size_t p1(rooms_t const& rooms) {
    size_t S = std::get<0>(rooms.at('T')).size(); // awkward, but this is the scaling factor / room side size
    seen_t seen{};
    auto traced = to_traced(S,'T',9,rooms,seen);
    if (traced.contains('-')) return traced['-'];
    else throw std::runtime_error("Found no solution");;
}

int main(int argc,char * argv[]) {
    std::ifstream in{argv[1]};
    auto s = in_to_string(in);
    auto lines = string_to_lines(s);
    auto sections = to_sections_view(lines);
    rooms_t rooms{};
    for (int i=0;i<sections.size();++i) {
        size_t room_ix = i/3;
        size_t part_ix = i%3;
        if (part_ix==0) {
            // Trust there is always three parts
            auto [_1,rt] = to_split_view(sections[i][0],' ');
            char room_id = rt[1];
            rooms[room_id] = std::make_tuple(
                 to_string_grid(sections[i+1])
                ,to_string_grid(sections[i+2])
            );
        }
    }
    std::print("\np1:{}",p1(rooms));
    return 0;
}
``` 

## 20261217

I now think I know how to tackle 'stepping to next' on the grid-of-traced.

* I like to model my dijkstra as iterating over potential steps.

    * So I want a to_step function to help med get the steps possible given current 'at' position.

* Then I like to 'take the step' by applying it to where I am.

    * So I want a to_next that take current 'at' position and the step and returns next position.

* Now, for dijkstra we also need the cost of the step so we can update our tracked frontier with the lowest known cost.

    * So the to_next should return both next position and the cost for that option.

To help me think (break down the problem) I first introduced dummy version.

```cpp
    int to_steps() {
        return 0;
    }

    int to_nexts() {
        return 0;
    }
```

This allowed me to write dummy calls in the dijkstra explore section.

Well, OK, already here I discovered my dummies needed to return something iterable - DUH!

```cpp
    std::vector<int> to_steps() {
        return {};
    }

    std::vector<int> to_nexts() {
        return {};
    }
```

And AGAIN, i get reminded how my brain latches on to generalize instead of just saying what needs to be said!

* I need one to_steps to return iterable steps but a to_next returns a single next!

```cpp
    std::vector<int> to_steps() {
        return {};
    }

    int to_next() {
        return 0;
    }
```

Because then my call site can be written to 'tell the story' in a clear way.

```cpp
    for (auto step : to_steps()) {
        auto candidate = to_next();

    }
```

Now next we need the scaffolding to pick next that represent a shorter path next.

* How do I want to express that?

So for dijkstra I need to be able to lookup the tracked for next position.

```cpp
    auto [next_pos] = candidate;
    auto& [best,prev] = tracked[next_pos];
```

Which means to_next must return at least a tuple with the next position.

```cpp
     using pos_t = std::tuple<size_t,size_t,RoomEdge>; // position r,c and edge
    std::tuple<pos_t> to_next() {
        return {};
    }
```

OK, so only dummy code so far. But the architecture and data flow is emerging.

Now next my dijkstra needs to update tracked.

* Now as we expand as we go we must ensure an entry exist and then update it.

So I with naming next as 'next' (to mirror 'current') we can expand tracked.

```cpp
    if (not tracked.contains(next)) {
        // init
        tracked[next] = std::make_tuple(
            std::numeric_limits<size_t>::max() 
            ,pos_t{}
        );
    }
```

And then apply the dijkstra 'better?' update operation.

Now I spotted a naming problem!

* The different steps ends in a next position with a step specific cost.
* So I need a way to name the candidate position and cost.

I think candidate_next and candidate_cost are good names?

```cpp
    auto [candidate_next,candidate_cost] = candidate;
```

Now I could explain the dijkstra 'better?' in a good way I think?

```cpp
    // Better?
    auto& entry = tracked[candidate_next];
    auto& [tracked_cost,prev] = entry; // refs for in-place mutation below
    if (candidate_cost < tracked_cost) {
        tracked_cost = candidate_cost; // mutate ref
        prev = at; // mutate ref
    }
```

Now this is now not yet fully correct!

* The candidate step cost is just for the step.
* The actual cost to reach the destination after the step needs to add to current distance.
* So maybe 'cost' is good for the step by 'distance' is good for the accumulated quantity?

I made the code calculate a 'candidate_best' and used it to implement 'better?'

```cpp
    // Better?
    auto& tracked_next = tracked[candidate_next];
    auto& [tracked_best,tracked_prev] = tracked_next; // refs for in-place mutation below
    auto candidate_best = distance + candidate_cost;
    if (candidate_best < tracked_best) {
        tracked_best = candidate_best; // mutate ref
        tracked_prev = at; // mutate ref
    }
```

I think this now reads like I like it to read to express what Dijkstra-stuff we are doing?

This is PAIN!

* But that is how you learn, is it not?
* And this WORKS I think (I AM getting towards a solution I can trust to work)?

I now want to attend to the missing 'pick next best' of Dijsktra.

* We now push candidates with different distances.
* And Dijkstra works based on always picking the current best unexplored position.
* And for now we do NOT do that.
* We just pop the current front.

What we can try is to use the C++ [std::priority_queue](https://cppreference.com/cpp/container/priority_queue)?

* The C++ example shows we need to provide three types to std::priority_queue template.

    * The element type (our state_t)
    * The container type (new type unvisited_t) 
    * And the type of the comparator function (we get the lamda type with decltype(...))

    ```cpp
        using state_t = std::tuple<pos_t,size_t>;
        using unvisited_t = std::vector<state_t>;
        auto shortest_distance = [](state_t lhs,state_t rhs){
            auto [lhs_pos,lhs_dist] = lhs;
            auto [ros_pos,rhs_dist] = rhs;
            return lhs_dist < rhs_dist;
        };
        std::priority_queue<state_t,unvisited_t,decltype(shortest_distance)> q(shortest_distance);
    ```

Kind of makes sense (although I had some second guessing trying to provide less but nothing but this worked)

Now we can go back to filling in the gaps of the Dijkstra explore part.

First I made a helper for trace -> edge,edge and applied to the try-traces loop.

```cpp
            auto to_pipe = [](char trace) -> std::tuple<RoomEdge,RoomEdge> {
                switch(trace) {
                    case '-': return {'L','R'}; // left to right
                    case '|': return {'T','B'}; // top to bottom
                    case 'J': return {'L','T'}; // left to top
                    case 'L': return {'T','R'}; // top to right
                    case '7': return {'L','B'}; // left to bottom
                    case 'F': return {'B','R'}; // bottom to right
                }; // switch trace
                throw std::runtime_error(std::format("Unknown trace '{}'",trace));
            };

            // try all six possible traces
            for (char trace : "-|JL7F") {
                // Dijkstra for trace

                auto [entry_edge,exit_edge] = to_pipe(trace);
                
```

Now I caught a bug! My helper throws! WHY?

* Well, the 'for (char trace : "-|JL7F")' loops over the character in the string.
* This INCLUDES the NULL TERMINATOR!!

*Sigh* (That is C/C++ for you)?

I fixed it by being explicit.

```cpp
    const auto TRACES = {'-','|','J','L','7','F'};

    for (char trace : TRACES) {
        // Dijkstra for trace

        auto [entry_edge,exit_edge] = to_pipe(trace);
        // ...
    
```

I could not help myself to clean up the end predicate.

```cpp
    // There?
    if (    (edge == exit_edge)
        and (      (exit_edge == 'R' and c == S-1)  // right
                or (exit_edge == 'B' and r == S-1)  // bottom
                or (exit_edge == 'L' and c == 0)    // left
                or (exit_edge == 'T' and r == 0)    /* top */ )    ){

        result[trace] = distance;
        std::print("\nEND:{}",at);                                                
        break; // Dijkstra, bfs = first END is the best we can do
    }
```

* The overall condition is that edge is exit_edge.
* Then detection of specific edge is a separate expression ladder.

I now took the plunge and made the start position in the middle of the entry edge.

* DARN! I had a bug here!

    * My start position on the grid was NOT even on the entry edge!
    * I always started on grid 0,0.

    ```cpp
        pos_t start_pos{0,0,entry_edge};
    ```

    * But I should start at least on the entry edge!

I now fixed so I always start on the middle of the entry edge.

```cpp
    auto to_grid_start = [](size_t S,RoomEdge edge) -> vec_t {
        switch(edge) {
            case 'L': return {(S-1)/2,0}; 
            case 'R': return {(S-1)/2,S-1}; 
            case 'T': return {0,(S-1)/2}; 
            case 'B': return {S-1,(S-1)/2}; 
        }; // switch trace
        throw std::runtime_error(std::format("Unknown edge '{}'",edge));

    };
    auto [start_r,start_c] = to_grid_start(S,entry_edge);
    pos_t start_pos{start_r,start_c,entry_edge};

```

IT JUST NEVER END - DOES IT????!!

Now I got github pages build error!

* It was the Jekyll web site generator 'liquid' phase that faulted on double '{' in cpp code.
* The liquid (tool,phase?) interpret double '{' as a variable!
* The solution is to enclose the whole section with raw,endraw clauses.

*SIGH!* Everything is so FRAGILE and OVER ENGINEERED (And does NOT COMPOSE!)

I now asked chatGPT to bug-check my code.

* I added actually queuing the next better candidate (which I already new was missing)

```cpp
    // Better?
    // ...
    if (candidate_best < tracked_best) {
        // ...
        q.push({candidate_next,candidate_best});

    }
```

* But then AI also spotted I needed to skip queued candidates that later turns out to be worse

    * We can at one stage push candidates we think is better
    * But then later push better ones
    * So we need to interrogate our popped current to dismiss those.

```cpp
    // Stale?
    if (auto [tracked_best,tracked_prev] = tracked.at(at); distance != tracked_best) {
        // Skip, this candidate has gone stale.
        // Dijstra is designed to always explore from tracked best position so far.
        // So a popped candidate that differs was once best but is no longer (stale)
        // I imagine we could skip all distance > tracked_best?
        // But the 'no equal' is supposedly (chatGPT) the semantically more accurate predicate?
        continue;
    }
```

So now we have a design that so far may become a correct dijkstra!

A side note.

* We can debug this algorithm by studying the expanded example?
* The expanded room in the middle of the left edge is room 'T'

```text
##.##
##..#
..#..
#...#
##.##
```

* And we already have generated the traced for 'T'.

```text
'T' {'-': 6, '7': 4, 'F': 4, 'J': 8, 'L': 4, '|': 6}
```

* Which means we expect all these to be pushed as candidates.

```text
1 ((2, 0, 'L'), 0)
1 ((3, 0, 'B'), 4) // '7': 4
1 ((2, 1, 'R'), 6) // '-': 6
1 ((1, 0, 'T'), 8) // 'J': 8
```

AHA! I now remember I have also realized that I must always explore both current and adjacent traced!

* This is because I can get to an edge on current from which a new edge on the same traced can be reached!

    * So it is possible to say go from left to upper (but not left to right).
    * But it IS possible to go top to right?

NO! This is NOT true.

* If there is a trace A -> B and B -> C.
* THEN, it is always true that there is a trace A -> C?!
* But maybe I need to explore them separately?

    * Can it be better to go A -> B -> C (two steps)
    * Than to go A -> C (one step)?
    * NO! If C lays on the shortest path, then going there in one step must be better?
    * Best case is A -> B -> C is at least one step more than A -> C directly?

It is truly obvious how my brain never had to deal with this stuff during my software development carrier?

OK, we actually have this option for room 'T'?

```text
      C             'T' {'-': 6, '7': 4, 'F': 4, 'J': 8, 'L': 4, '|': 6}
    ##.##           A -> B = 6
    ##..#           B -> C = 4
  A ..#.. B         A -> B -> C = 10
    #...#           A -> C = 8 (less that 10!)
    ##.##
      D
```

OK, Gaining understanding and grasping the algorithm and problem domain.

What is next?

* Stepping?
* next?

I started with to_next as I imagined this would back-track back to what is required for the step type?

```cpp
    state_t to_next(pos_t at,step_t step) {
        return {};
    }

    // ...

    // Dijkstra explore
    auto candidate = to_next(at,step);
    auto [candidate_next,candidate_cost] = candidate;
```

* It seems that to_next of course returns tye next state.
* But then I am a little off in that I so far had it return the step cost, not the end distance?

I adjusted so to_next now returns the full next state.

* This caused me to tweak the variables and their names for the 'better?' mechanism.

```cpp
    // Explore
    auto traced = grid_of_traced[r][c];
    for (auto step : to_steps()) {

        auto candidate = to_next(at,step);
        auto [candidate_pos,candidate_distance] = candidate;

        // tracked?
        if (not tracked.contains(candidate_pos)) {
            // init
            tracked[candidate_pos] = std::make_tuple(
                std::numeric_limits<size_t>::max() 
                ,pos_t{}
            );
        } // if not tracked

        // Better?
        auto& tracked_next = tracked[candidate_pos];
        auto& [tracked_best,tracked_prev] = tracked_next; // refs for in-place mutation below
        if (candidate_distance < tracked_best) {
            tracked_best = candidate_distance; // mutate ref
            tracked_prev = at; // mutate ref

            q.push(candidate);

        } // if better

    } // for steps

```

* Now to_next return is split into candidate_pos and candidate_distance.
* And if candidate distance is better than tracked best we can update tracked and push candidate.

This seems to converge quite nicely to clear reading code?

So what is to_next todo now?

I decided to make to_next always step into the adjacent traced.

{% raw %}
```cpp
    state_t to_next(state_t current,step_t step) {
        auto [at,distance] = current;
        auto const& [r,c,edge] = at;
        auto [cost,exit_edge] = step;
        auto target_distance = distance + cost + 1; // +1 to enter adjacent traced
        auto target_r = r;
        auto target_c = c;
        auto target_edge = edge;
        switch(exit_edge) {
            case 'L' : 
                target_edge = 'R';
                ++target_c;
                break;
            case 'T' : 
                target_edge = 'B';
                ++target_r;
                break;
            case 'R' : 
                target_edge = 'L';
                --target_c;
                break;
            case 'B' : 
                target_edge = 'T';
                --target_r;
                break;
        }
        return {{target_r,target_c,target_edge},target_distance};
    }
```
{% endraw %}

* We now see the dge is actually directed.
* So left-to-right is of course different from right-to-left.
* But our design is at least able to pick that up!

For this to work we introduce a dependency that to_steps only returns VALID steps.

So this is getting overwhelming now (late afternoon). But I came up with a to_steps.

```cpp
    using step_t = std::tuple<size_t,RoomEdge>; // step cost,end edge
    std::vector<step_t> to_steps(pos_t at, traced_t const& traced) {
        std::vector<step_t> result{};
        // Which trace is possible from at?
        auto [r,c,edge] = at;
        for (auto [trace,cost] : traced) {
            auto [lhs,rhs] = to_pipe(trace);
            if (edge == lhs) result.push_back({cost,rhs});
            else if (edge == rhs) result.push_back({cost,lhs});
        }
        return result;
    }
```

* With the to_pipe it basically boiled dow to se if eny edge matches.
* And if so define the possible step top end at the other edge with the traced cost.

Now my code produces a segment fault.

* This is because I have no guards against going off-grid!

```cpp
    // Explore
    auto traced = grid_of_traced[r][c];
    for (auto step : to_steps(at,traced)) {

        auto candidate = to_next(current,step);
        auto [candidate_pos,candidate_distance] = candidate;

        // Valid?
        auto [nr,nc,ne] = candidate_pos;
        if (nr < 0) continue;
        if (nr > S-1) continue;
        if (nc < 0) continue;
        if (nc > S-1) continue;

```

Now the algorithm actually ends (but finds only path left-to-bottom '7)?

```text
1 -:L -> R?
1 ((2, 0, 'L'), 0)
1 ((3, 0, 'B'), 9)
1 ((3, 1, 'R'), 14)
1 ((4, 1, 'B'), 19)
1 ((1, 0, 'T'), 5)
1 ((1, 1, 'R'), 10)
1 |:T -> B?
1 ((0, 2, 'T'), 0)
1 ((0, 1, 'L'), 5)
1 ((1, 1, 'B'), 10)
1 J:L -> T?
1 ((2, 0, 'L'), 0)
1 ((3, 0, 'B'), 9)
1 ((3, 1, 'R'), 14)
1 ((4, 1, 'B'), 19)
1 ((1, 0, 'T'), 5)
1 ((1, 1, 'R'), 10)
1 L:T -> R?
1 ((0, 2, 'T'), 0)
1 ((0, 1, 'L'), 5)
1 ((1, 1, 'B'), 10)
1 7:L -> B?
1 ((2, 0, 'L'), 0)
1 ((3, 0, 'B'), 9)
1 ((3, 1, 'R'), 14)
1 ((4, 1, 'B'), 19)
END:(4, 1, 'B')
1 F:B -> R?
1 ((4, 2, 'B'), 0)
1 ((4, 3, 'R'), 5)
traced:{'7': 19}
```

So how do we debug this?

* Can we follow the path on the example grid?
* We are in effect navigating the room 'T' recursive mode room.

```text
92tt9
2929t
TTt2T
ttt29
99t9t

##.## ##.## ##.## ##.## ##.##
###.# #..## ##..# ##..# ###.#
..#.. ..#.. ..#.. ..#.. ..#..
#.### ##..# #..## #..## #.###
##.## ##.## ##.## ##.## ##.##

##.## ##.## ##.## ##.## ##.##   '2' {'F': 4, 'J': 4}
#..## ###.# #..## ###.# ##..#   'T' {'-': 6, '7': 4, 'F': 4, 'J': 8, 'L': 4, '|': 6}
..#.. ..#.. ..#.. ..#.. ..#..   't' {'7': 4, 'L': 4}   
##..# #.### ##..# #.### #..##
##.## ##.## ##.## ##.## ##.##

##.## ##.## ##.## ##.## ##.##
##..# ##..# ##..# #..## ##..#
SO#OO OO#OO OO#.. ..#OO OO#OO   T:-,T:-,t:7,t:L,2:J,2:F,T:-
#OOO# #OOO# #OO## ##OO# #OOO#   6+  6+  4+  4+  4+  4+  6    = 34
##.## ##.## ##O## ##O## ##.##     +1   +1  +1  +1  +1  +1    = 6
                                                            ------ 
##.## ##.## ##O## ##O## ##.##                                 40
##..# ##..# ##OO# #OO## ###.#
..#.. ..#.. ..#OO OO#.. ..#..
#..## #..## #..## ##..# #.###
##.## ##.## ##.## ##.## ##.##

##.## ##.## ##.## ##.## ##.##
###.# ###.# ##..# ###.# ##..#
..#.. ..#.. ..#.. ..#.. ..#..
#.### #.### #..## #.### #..##
##.## ##.## ##.## ##.## ##.##
```

* We see by the way that there are NO path left-to-bottom!
* So our navigation IS wrong!

OK, so yes I can trace with room name instead of coordinates.

Here I consulted AI to help me spot my exit detection problem.

* For now I travel ONLY between 'entry edges'!
* But the 'END' condition is that we reached required 'exit edge'!

Now AI suggested I moved the END detection to the explore part.

* There we have the loop over possible steps.
* And a step is a cost to an exit_edge!
* So it could work as a place to detect if the step would take us to the required exit edge?

But them how do I terminate the dijkstra loop?

* If I break there I only break the exploration.
* And Dijkstra would continue to process any still queued candidates.

Now maybe that is just an inconvenience?

I moved the end condition to apply to the step.

* But my algorithm fails to explore the options correctly?

```text
1 -:L -> R?
1 ((2, 0, 'L'), 0) push:((1, 0, 'T'), 5) push:((3, 0, 'B'), 9)
```

* At 2,0 we have a 'T' which should allow steps also to 2,1,L?
* 'step:(6, 'R')' does NOT result in a push?
* Logging shows it produced 'candidate:((2, 18446744073709551615, 'L'), 7)'
* DARN! Is row and column unsigned?!!
* YES!

```cpp
    using pos_t = std::tuple<size_t,size_t,RoomEdge>; // position r,c and edge
```

WHY am I doing this over and over?

* Now I get 'candidate:((2, -1, 'L'), 7)'
* But column should increment?

YES, I DID it AGAIN (mirrored all expressions)!

```cpp
        switch(exit_edge) {
            case 'L' : 
                target_edge = 'R';
                ++target_c;
                break;
            case 'T' : 
                target_edge = 'B';
                ++target_r;
                break;
            case 'R' : 
                target_edge = 'L';
                --target_c;
                break;
            case 'B' : 
                target_edge = 'T';
                --target_r;
                break;
        } // switch exit_edge

```

At first I now thought this do not work?

* But in fact we CAN determine adjacent edge and the direction of it based on exit edge only!
* If we exit to the left, then the adjacent edge is further to the left (DECREMENT column!)
* ALL row,column expression are REVERSED!

NOW my code produces the right distance left to right for first recursion!!

AND! It also now produces correct result for example all eight recursions AND for the full input!

## 20261216

I am slowly wrapping my head around this problem.

* But BOY - recursion is NOT my strong suite!
* And before I can imagine the algorithm in my head visually I can't write it.
* And before I have named the things that goes into the algorithm I also can't write it.

But now I have gotten so far as to realize I can compress each room into a 'traced'.

* So traced is just a map from a trace and its length through a room.
* With that we can compress a grid of 'traced' into a new traced.

Now we need a way to define where we are on a grid of traced rooms.

* We now travel between edges between rooms.
* Or rather, we travel between entry edges of rooms.
* And we take a short-cut by choosing a trace trough adjacent rooms.
* And we end end up at an exit edge of a room.

OK, so do we have what we need to explore traces through a grid of traced rooms?

* Our 'traced' tells us what traces entry-edge-to-exit-edge exists.
* So we know where such traces start and where they end.
* So what we need is to know at what edge we 'are'?

So a position that can work is a grid row and column and an entry edge?

* Now edges are always between traced rooms.
* So if we only care about what entry edge we are at, we can be an left,right,upper or lower edge?

Lazy me can't help to imagine we could get away with only travel between left an d upper edges?

* This works well if we exit at a lower or right edge?
    * Then we always have one step into next room upper or left edge?
* But if we exit at left or upper edge.
    * The the corresponding entry edge is adjacent traced right or bottom edge.
    * If we only can be 'at' left or upper edge this is in one way ok.
    * But it becomes awkward to enter upper or left traced through its right or lower edge.
    * We have an asymmetry!

So it seem we need to travel from any entry to any exit edges of the traced on the grid?

* So we need a position that pairs the position on the grid of our traced plus the entry edge?

I fleshed out an initila design that I think I will need for the search of bets path through a grid of 'traced'?

```cpp
    using traced_t = std::map<char,size_t>; // Compressed room into possible trace -> distance

    using pos_t = std::tuple<vec_t,GridEdge>; // position r,c and edge

    using state_t = int; // dummy state so far
    using seen_t = std::set<state_t>;

    traced_t get_traced(char id,size_t level,seen_t& seen) {
        traced_t result{};
        return result;
    }
```

* So I failed to figure out the 'state' I need to track during search?
* We need the state to be able to memoize information we already have computed.
* We have a limited set of rooms.
    * Four in the example and 
* AHA! We already developed something closed to what we need in

    ```cpp         
        using traceds_t = std::map<char,traced_t>; // lookup id -> traced 
    ```

    * It contains lookups like: '2' possible:[('F', 4), ('J', 4)]

* But we need to also distinguish on what 'level' teh traced belongs?
* So we can imagine a state that maps a pair id,level to its 'traced'?

```cpp
    using seen_t = std::map<std::tuple<char,size_t>,state_t>; // lookup id,level -> traced_t
```

Now maybe I can use this to guide and optimize the best-path search?

* I can memoize a traced for and id on a level when I compute it?
* OH! But I can not prevent back-tracking with it!

So I also need a 'seen' that can detect if I am 'back' at a 'position' I already explored?

* Now I imagine my search will be a dijkstra?
* In this way I can explore from a 'frontier' of currently shortest-to-here positions?
* This means my dijkstra table must track a position and current-shortest distance there?
* And this we need only as a scratchpad while compressing a grid-of-traced to a traced.

I wonder is we need a 'seen' cross levels?

* As of how I currently understand this problem, NO.
* On each 'level' of expansion we only have 36 (input) or Four (example) rooms to compress into a traced.
* So we need to memoize these to reduce computation on that level grid-to-traced.
* But I fail to see I may ever get some other 'same' computations?
* That would be something like level M: id_x -> traced and id_y: somehow resulting in the same traced?
    * OK, I cant rule that out?
    * But then I already reduce an SxS (5x5 vd 19x19) grid to four vs 36 computations (example vs real input)
    * And that is enough for now?

OK. so with a Dijkstra being a bfs we need no 'seen' other that the dijktra tracked table?

```cpp
    using traced_t = std::map<char,size_t>; // Compressed room into possible trace -> distance
    traced_t get_traced(char id,size_t level) {
        traced_t result{};
        using pos_t = std::tuple<vec_t,GridEdge>; // position r,c and edge
        using state_t = traced_t;
        return result;
    }
```

DARN! NO! This does NOT work!

* As we are recursing with a function the memoization cant be in a local seen.
* Such a 'seen' will NOT survive between multiple calls from parent 'level'.
* So it seems we have no choice but to keep a reference to a 'top seen' for all levels to share?

Ok, lets try that.

Now I get confused AGAIN!

* I imagined a test to check that I get a recursed 'T' to contain a trace left-to-right of length 40.

```cpp
        size_t S = std::get<0>(rooms.at('T')).size(); // awkward, but this is the scaling factor / room side size
        seen_t seen{};

        auto traced = to_traced(S,'T',1,rooms,seen);
        std::print("\ntraced:{}",traced);
```

With my first attempt at to_traced.

```cpp
    traced_t to_traced(size_t S,char id,size_t level,rooms_t const& rooms, seen_t& seen) {
        traced_t result{};
        using pos_t = std::tuple<vec_t,GridEdge>; // position r,c and edge
        using traceds_grid = std::vector<std::vector<traced_t>>; // grid of traced_t

        std::print("\nto_traced {}:{} seen:{}",id,level,seen.size());

        if (seen.contains({id,level})) {
            return seen.at({id,level});
        }
        seen[{id,level}]; // init

        if (level==0) {
           // trace bottom level mundane
            for (auto const& [id,rm] : rooms) {
                auto const& [recursive,mundane] = rm;

                for (auto trace : "-|JL7F") {
                    if (auto maybe_best = to_shortest_path(trace,mundane)) {
                        seen[{id,level}][trace] = maybe_best.value();
                    }
                }
            }
            std::print("\nseen[{},{}]",id,level,seen[{id,level}]);
        }
        else {
            // expand by recursive then compress to traced SxS grid
            traceds_grid expanded(
                 S
                ,std::vector<traced_t>(S,traced_t{})
            );
            auto const& [recursive,_] = rooms.at(id);
            for (uint r=0;r<S;++r) {
                for (uint c=0;c<S;++c) {
                    char id = recursive[r][c];
                    expanded[r][c] = to_traced(S,id,level-1,rooms,seen); // recurse
                }
            }

            if (level==1) {
                std::print("\nexpanded:{}",expanded);
            }
        }

        return result;
    }
```

But I get an empty result.

```text

to_traced T:1 seen:0
to_traced 9:0 seen:1
seen[9,0]
to_traced 2:0 seen:5
to_traced t:0 seen:5
to_traced t:0 seen:5
to_traced 9:0 seen:5
to_traced 2:0 seen:5
to_traced 9:0 seen:5
to_traced 2:0 seen:5
to_traced 9:0 seen:5
to_traced t:0 seen:5
to_traced T:0 seen:5
to_traced T:0 seen:5
to_traced t:0 seen:5
to_traced 2:0 seen:5
to_traced T:0 seen:5
to_traced t:0 seen:5
to_traced t:0 seen:5
to_traced t:0 seen:5
to_traced 2:0 seen:5
to_traced 9:0 seen:5
to_traced 9:0 seen:5
to_traced 9:0 seen:5
to_traced t:0 seen:5
to_traced 9:0 seen:5
to_traced t:0 seen:5
expanded:[[{}, {'F': 4, 'J': 4}, {'7': 4, 'L': 4}, {'7': 4, 'L': 4}, {}], [{'F': 4, 'J': 4}, {}, {'F': 4, 'J': 4}, {}, {'7': 4, 'L': 4}], [{'-': 6, '7': 4, 'F': 4, 'J': 8, 'L': 4, '|': 6}, {'-': 6, '7': 4, 'F': 4, 'J': 8, 'L': 4, '|': 6}, {'7': 4, 'L': 4}, {'F': 4, 'J': 4}, {'-': 6, '7': 4, 'F': 4, 'J': 8, 'L': 4, '|': 6}], [{'7': 4, 'L': 4}, {'7': 4, 'L': 4}, {'7': 4, 'L': 4}, {'F': 4, 'J': 4}, {}], [{}, {}, {'7': 4, 'L': 4}, {}, {'7': 4, 'L': 4}]]
traced:{}

```

* Also, I think I have somehow failed to get the recursion correct to to_traced can work also on level 0?

```cpp
        auto traced = to_traced(S,'T',0,rooms,seen);
        std::print("\ntraced:{}",traced);
```

* But now I get an empty seen?

```text
to_traced T:0 seen:0
seen[T,0]
traced:{}
```

WAIT! I have gotten my level 0 incorrect.

* At level 0 we are to trace a single mundane room (not all mundane rooms)

    * Although it should not hurt (still, I want my code to be true to its semantics)

So the first bug was NOT actually printing seen entry.

```cpp
    // actually print seen entry!
    std::print("\nseen['{}',{}] = {}",id,level,seen[{id,level}]);
```

The second bug was that my to_traced did NOT set result!

* I made level 0 create result in-place

```cpp
            for (auto trace : "-|JL7F") {
                if (auto maybe_best = to_shortest_path(trace,mundane)) {
                    std::print("\n!{}:{} {}:{}",id,level,trace,maybe_best.value());
                    result[trace] = maybe_best.value();
                }
            }
```

* And also update seen just before return

```cpp
        seen[{id,level}] = result;
        return result;
```

Now, next is to actually implement the dijkstra on a grid-of-traced!

```cpp
        else {
            // level > 0 (expand recursive room 'id' to grid-of-traced, then compress it to new traced)

            // first expand
            traceds_grid expanded(
                 S
                ,std::vector<traced_t>(S,traced_t{})
            );
            for (uint r=0;r<S;++r) {
                for (uint c=0;c<S;++c) {
                    char id = recursive[r][c];
                    expanded[r][c] = to_traced(S,id,level-1,rooms,seen); // recurse
                }
            }

            if (level==1) {
                std::print("\nexpanded:{}",expanded);
            }

            // Then compress it to a new traced
            // TODO: Dijkstra on expanded
        }
```

So that we can test against example.

```cpp
        auto traced = to_traced(S,'T',1,rooms,seen);
        return traced.contains('-') and (traced['-'] == 40);
```

I now introduced the code to find all possible traces through a grid-of-traced.

* But I am disappointed at all the boiler plate? 

```cpp
            for (char trace : "-|JL7F") {
                // Dijkstra for trace
                RoomEdge entry_edge{};
                RoomEdge exit_edge{};
                switch(trace) {
                    case '-': 
                        entry_edge = RoomEdge::Left;
                        exit_edge = RoomEdge::Right;
                        break;
                    case '|': 
                        entry_edge = RoomEdge::Upper;
                        exit_edge = RoomEdge::Bottom;
                        break;
                    case 'J': 
                        entry_edge = RoomEdge::Left;
                        exit_edge = RoomEdge::Upper;
                        break;
                    case 'L': 
                        entry_edge = RoomEdge::Upper;
                        exit_edge = RoomEdge::Right;
                        break;
                    case '7': 
                        entry_edge = RoomEdge::Left;
                        exit_edge = RoomEdge::Bottom;
                        break;
                    case 'F': 
                        entry_edge = RoomEdge::Bottom;
                        exit_edge = RoomEdge::Right;
                        break;
                }; // switch trace
                std::map<pos_t,std::tuple<size_t,pos_t>> tracked{}; // pos -> distance, prev
                using state_t = std::tuple<pos_t,size_t>;
                std::deque<state_t> q{};
            }
```

* Is there a better way to model where to start and where to end?
* I have seen youtube videos of others solutions and I saw nothing like this?

This happens to me OFTEN!

* I somehow design code that is cumbersome?
* Like here where I need to search edge-to-edge
* Still pick an actual start position and detect an end position.

What it I first gather all entries?

* NO! I actually have NO entries anymore!
* I model current room as a 'traced'.

AHA! I have not yet checked if expanded rooms allign!

* I kind-of assumed I could compress an expanded room into a traced without keeping track of start end end positions!
* It makes sense shortest path starts and ends on the middle of an edge?
* All mundane rooms have only a middle entry on each side.
* And for searching on grid-of-traced to work the implied actual grid must have expanded rooms entries to line up!

Do they?

* Or do I need to add something to the model of traced to ensure the start-end positions line up with adjacent traced?

You know what? I think I will assume they line up.

* I should be able to add a separate 'check-if-aligned' later if I seem to need to?

DARN! How do we detect the end?

* We have row,column,edge to indicate what traced we ar 'at'.
* And we we a grid with SxS such traced.
* This means we have an offset between 'where we are' and where the 'outside' of the grid is?
* When we are at column S-1 we have the last column of traced still to travel!
* So we must then be able to explore also the traces through the traced in column (and row) S-1.

Or am I thinking wrong here?

* AHA! I can be at eny edge of a traced.
* So I am at the 'end' if I am at column S-a AND right edge.

    * The same goes for row 0 edge upper, row S-1 edge bottom.

Now I encountered another situation where I fail to see why my code does not do what I think it does?

* The std::print does not compile?

```cpp
    auto const& [at,distance] = current;
    auto [r,c,edge] = at;

    // There?
    if (    (c == S-1 and edge == RoomEdge::Right)
            or (r == S-1 and edge == RoomEdge::Bottom)
            or (c == 0 and edge == RoomEdge::Left)
            or (r == 0 and edge == RoomEdge::Upper)) {

        std::print("\nEND:{}",at);

    }

```

DARN! It was my enum RoomEdge!

I could add a formatter?

```cpp
enum class RoomEdge {
    Undefined
    ,Left
    ,Upper
    ,Right
    ,Bottom
    ,Unknown
}; // RoomEdge
template<>
struct std::formatter<RoomEdge> : std::formatter<int> {
    auto format(RoomEdge e, auto& ctx) const {
        return std::formatter<int>::format(std::to_underlying(e), ctx);
    }
};
```

YES, that works.

But I think I can just be less 'fancy' and use single char from "LRTB" (left,right,top.bottom)?

WHY do I STILL not know my C++?

* I changed RoomEdge to char.

```cpp
using RoomEdge = char;
```

* I still have my to_shortest_path overload.

```cpp
size_t to_shortest_path(size_t S,vec_t start,grid_t const& grid,RoomEdge exit_edge) {
    // ...
```

* But now the compiler no longer finds it for my updated calls

```cpp
            case '|': candidate = to_shortest_path(S,'T',grid,'B');break;

    // /Users/kjell-olovhogdahl/Documents/GitHub/advent_of_code_2026/src/day_12.cpp:324:35: error: no matching function for call to 'to_shortest_path'
    //   324 |             case '|': candidate = to_shortest_path(S,'T',grid,'B');break;
    //       |                                   ^~~~~~~~~~~~~~~~
    // /Users/kjell-olovhogdahl/Documents/GitHub/advent_of_code_2026/src/day_12.cpp:319:27: note: candidate function not viable: requires 2 arguments, but 4 were provided            
```

WHY!

OH DEAR!

* The call site was inside namespace test.
* When RoomEdge was my user type the compiler considered the outer namespace where it was defined.
* And thus it saw and found the outer namespace to_shortest_path.
* But when I changed to_shortest_path to take built in type char this dod NOT happen.
* So my outer namespace to_shortest_path was NOT seen nor considered or found by the compiler!

The solution can be to bring in the to_shortest_path.

```cpp
            using ::to_shortest_path; // Make compiler see outer namespace overload!
            case '|': candidate = to_shortest_path(S,'T',grid,'B');break;

```

YES. Now I can continue!

Now we have to figure out how to explore adjacent traced?

{% raw %}
```cpp
    // Explore
    for (auto dp : std::vector<vec_t>{{0,1},{1,0},{0,-1},{-1,0}}) {
        auto [dr,dc] = dp;
        auto nr = r+dr;
        auto nc = c+dc;

        if (nr > S-1) continue;
        if (nc > S-1) continue;
        if (nr<0) continue;
        if (nc<0) continue;

        auto adjacent_traced = expanded[nr][nc];
        for (auto possible : adjacent_traced) {

            auto [candidate_trace,candidate_distance] = possible;


        }

    }
```
{% endraw %}

* But we have to be careful?
* For each edge we can only go to the adjacent traced of that edge!
* So if we are at 'R' (right) edge, we can only explore r,c+1!
    * And for edge 'L' we can only explore r,c-1
    * ...

Now question is if Dijkstra tracked prevent us from back-tracking?

* It should as we only go back to same position if we find shorter path there?
* So we are safe to push such 'next' if they are better!

So in this case we only have four alternatives so we can just as well find them with a switch?

WAIT!

* We are to explore the traced we ARE AT!
* NOT the adjacent one!

Maybe somthing like this?

```cpp
    // Explore CURRENT traced to see what next edge we can reach (and to what cost)
    switch (edge) {
        case 'L': break; // At left (can travel '-' to 'R','J' to 'T','7' to 'B')
        case 'R': break; // At right (can travel '-' to 'L', 'L' to 'R','F' to 'B')
        case 'T': break; // At top (can travel '|' to 'B', 'J' to 'L', 'L' to 'R') 
        case 'B': break; // At bottom (can travel '|' to 'T', '7' to 'L', 'F' to 'R')
    }
```

You know what? I am starting to HATE this puzzle?!!

* So DARN convoluted?

OK, now I have eaten and gained some energy.

* It annoys me that the parts does not 'compose'?
* Do I model the problem in an inefficient way?
* I think I have seen a youtube video with a Claude code solution.
* I did not (nor the the presenter) red the code.
* But in python it was quite short?
* I saw nothing about switching on edge and choosing direction?

Ok, I no better idea for now so I just have to carefully to the stepping curren to next.

* If we are current at a row and column and an entry edge.
* We are to pick candidates to travel the traced at our position.
* We can be at any od the four side.
* And for each side we can travel to any of the other three other sides.
* The distance to the exist side is given by the traced we traveled.
* We then take one more step to end up at the adjacent side of the next traced.

This seems like a log of figuring out to get it correct?

OK, this is just HORRIBLE!!

```cpp
    // Explore CURRENT traced to see what next edge we can reach (and to what cost)
    auto traced = expanded[r][c];
    switch (edge) {
        case 'L': {
            // At left (can travel '-','J' and '7')
            if (traced.contains('-')) {
                pos_t next_pos{r,c+1,'L'}; // left of right traced
                state_t next{next_pos,distance+traced['-']+1};
                q.push_front(next);
            }
            else if (traced.contains('J')) {
                pos_t next_pos{r-1,c,'B'}; // bottom ov traced above
                state_t next{next_pos,distance+traced['J']+1};
                q.push_front(next);
            }
            else if (traced.contains('7')) {
                pos_t next_pos{r-1,c,'T'}; // top of traced below 
                state_t next{next_pos,distance+traced['7']+1};
                q.push_front(next);
            }
        }
        break;
        case 'R': 
            // At right (can travel '-', 'L' or 'F')
            if (traced.contains('-')) {
                pos_t next_pos{r,c-1,'R'}; // Right of left traced
                state_t next{next_pos,distance+traced['-']+1};
                q.push_front(next);
            }
            else if (traced.contains('L')) {
                pos_t next_pos{r-1,c,'B'}; // bottom ov above
                state_t next{next_pos,distance+traced['J']+1};
                q.push_front(next);
            }
            else if (traced.contains('F')) {
                pos_t next_pos{r+1,c,'T'}; // top of below
                state_t next{next_pos,distance+traced['F']+1};
                q.push_front(next);
            }
            break;
        case 'T': 
            // At top (can travel '|' , 'J' , 'L' ) 
            if (traced.contains('|')) {
                pos_t next_pos{r+1,c,'T'}; // top of traced below
                state_t next{next_pos,distance+traced['|']+1};
                q.push_front(next);
            }
            else if (traced.contains('J')) {
                pos_t next_pos{r,c-1,'R'}; // right of left traced
                state_t next{next_pos,distance+traced['J']+1};
                q.push_front(next);
            }
            else if (traced.contains('L')) {
                pos_t next_pos{r,c+1,'L'}; // left or right traced
                state_t next{next_pos,distance+traced['L']+1};
                q.push_front(next);
            }
            break;
        case 'B': 
            // At bottom (can travel '|', '7', 'F')
            if (traced.contains('|')) {
                pos_t next_pos{r-1,c,'B'}; // bottom of traced above
                state_t next{next_pos,distance+traced['|']+1};
                q.push_front(next);
            }
            else if (traced.contains('7')) {
                pos_t next_pos{r,c-1,'R'}; // right of left traced
                state_t next{next_pos,distance+traced['7']+1};
                q.push_front(next);
            }
            else if (traced.contains('F')) {
                pos_t next_pos{r,c+1,'L'}; // left or right traced
                state_t next{next_pos,distance+traced['F']+1};
                q.push_front(next);
            }
            break;
    }

```

I have SUPER LOW confidence I can get that mess correct?!

And YES - I already have a bug.

* I need three separate ifs for each case!
* All three traces can be possible to explore!

I think I just have to design my code better to ensure I make to hard-to-find bugs in this crucial part of the code!

WAIT again!

* We assume to find traces between middle points on also on expanded room?
* Otherwise we do not get the nice (and simpler) alignment of compressed grid-of-traced to single traced.
* Does this mean we should start our dijkstra at the middle traced?
* And end only on middle traced on any of the other three edges?

This puzzle just gets slipping out of my hands?

* I just fail to get a grip on it?!!

You know what?

* I can first implement Dijkstra edge-to-edge and try all entry edge entries.
* And see how many paths we cna find to any ot the other edges.
* It will then show if the example have any paths that does not go center to center edge-to-edge?

## 20261215

I have now slept on it and got some insights (I think)

* I want a way to model the notion of entry-to-exit-side.
* I imagine I need this to explore a path from left to right of the expanded room.
* Each known room can be explored by entering one side and exit another.
* And we can determine best path for enter-to-exit-side for each mundane room.
* From that we can 'expand' to determine best path enter-to-exit-side of expanded room.

From solution videos I got inspired to use a single character to denote enter-exit-side pair.

Maybe we can re-use the letters from a previous puzzle (the one with the PCB repairs)?

* It was [day 9](https://adventofcode.com/2026/day/9)

    * | is a vertical trace. It connects to the tiles above and below it.
    * - is a horizontal trace. It connects to its left and right.
    * F connects to the tile below it and the tile to the right.
    * 7 connects to the tile below it and the tile to the left.
    * L connects to the tile above it and the tile to the right.
    * J connects to the tile above it and the tile to the left.

* "|-F7LJ"

So I want my existing algorithm that explores a grid for bets paths enter-to-exit side to return a found path with the determined shortest distance?

* So I have a naming problem?
* What is the 'trace' paired with the distance?
* Is it a 'trace'?

OK. I really have a very low confidence in me getting my code refactoring right. So I implemented a test_4 to generate the possible paths and their best distances using existing code (so it got a bit bloated).

```cpp
    bool test_4(rooms_t const& rooms) {
        using best_trace_t = std::tuple<char,size_t>; // trace -> shortest distance

        for (auto const& [id,rm] : rooms) {
            std::vector<best_trace_t> possible{};

            auto const& [recursive,mundane] = rm;
            auto grid = mundane;
            size_t S = grid.size();
            auto NO_PATH = std::numeric_limits<size_t>::max();
            for (auto trace : "|-F7LJ") {
                switch (trace) {
                    case '|': {
                        auto bub = to_shortest_path(S,GridEdge::Upper,grid,GridEdge::Bottom);
                        if (bub != NO_PATH) possible.push_back(best_trace_t{trace,bub});
                    }
                    break;
                    case '-': {
                        auto blr = to_shortest_path(S,GridEdge::Left,grid,GridEdge::Right);                        
                        if (blr != NO_PATH) possible.push_back(best_trace_t{trace,blr});
                    }
                    break;
                    case 'F': {
                        auto bbr = to_shortest_path(S,GridEdge::Bottom,grid,GridEdge::Right);                        
                        if (bbr != NO_PATH) possible.push_back(best_trace_t{trace,bbr});
                    }
                    break;
                    case '7': {
                        auto blb = to_shortest_path(S,GridEdge::Left,grid,GridEdge::Bottom);                        
                        if (blb != NO_PATH) possible.push_back(best_trace_t{trace,blb});
                    }
                    break;
                    case 'L': {
                        auto bur = to_shortest_path(S,GridEdge::Upper,grid,GridEdge::Right);                        
                        if (bur != NO_PATH) possible.push_back(best_trace_t{trace,bur});
                    }
                    break;
                    case 'J': {
                        auto blu = to_shortest_path(S,GridEdge::Left,grid,GridEdge::Upper);                        
                        if (blu != NO_PATH) possible.push_back(best_trace_t{trace,blu});
                    }
                    break;

                } // switch trace

            } // for trace
            std::print("\n'{}' possible:{}",id,possible);

        } // for rooms


        return false;
    } // test_4

```

* Still, It seems to work and I get a more condensed result out.

    ```text
    '2' possible:[('F', 4), ('J', 4)]
    '9' possible:[]
    'T' possible:[('|', 6), ('-', 6), ('F', 4), ('7', 4), ('L', 4), ('J', 8)]
    't' possible:[('7', 4), ('L', 4)]
    ```

    * '2' ok
    * '9' all blocked ok
    * 'T' ok
    * 't' ok

For my real input I now get some insights.

```text
'2' possible:[('J', 34)]
'9' possible:[('-', 30)]
'B' possible:[('|', 30), ('F', 30), ('L', 34)]
'C' possible:[('|', 34), ('F', 26), ('L', 38)]
'D' possible:[('7', 34)]
'F' possible:[('L', 30)]
'G' possible:[('|', 42), ('-', 38), ('F', 38), ('7', 30), ('L', 34), ('J', 42)]
'H' possible:[('-', 34), ('F', 38), ('7', 42)]
'J' possible:[('F', 34)]
'K' possible:[('F', 30)]
'M' possible:[('|', 34)]
'N' possible:[('7', 30)]
'P' possible:[('|', 30), ('7', 30), ('J', 30)]
'Q' possible:[('-', 26), ('L', 38), ('J', 30)]
'R' possible:[('F', 30)]
'S' possible:[('|', 26), ('-', 30), ('F', 26), ('7', 30), ('L', 26), ('J', 26)]
'T' possible:[('-', 30)]
'V' possible:[]
'W' possible:[('J', 30)]
'b' possible:[('-', 26), ('L', 26), ('J', 30)]
'c' possible:[]
'd' possible:[('|', 26), ('7', 34), ('J', 30)]
'f' possible:[('-', 34)]
'g' possible:[('L', 30)]
'h' possible:[('7', 38)]
'j' possible:[('J', 30)]
'k' possible:[('|', 42), ('-', 30), ('F', 26), ('7', 38), ('L', 34), ('J', 38)]
'm' possible:[]
'n' possible:[('|', 30)]
'p' possible:[('-', 34), ('F', 42), ('7', 30)]
'q' possible:[('|', 34), ('7', 34), ('J', 30)]
'r' possible:[('-', 30), ('F', 26), ('7', 34)]
's' possible:[('L', 30)]
't' possible:[('|', 34), ('F', 30), ('L', 34)]
'v' possible:[('|', 30)]
'w' possible:[('-', 26), ('L', 30), ('J', 26)]
```

We are getting there?! Now what about the first recursive-to-mundane expansion?

* Now I carefully took the next step and examined all possible traces though first 'zoomed' rooms.

    * This is basically the last step room recursive -> mundane

    ```cpp
            for (auto const& [id,rm] : rooms) {
                std::vector<best_trace_t> possible{};
                auto const& [recursive,mundane] = rm;
                size_t S = recursive.size();

                auto current = recursive;            
                auto next = to_expanded(S,rooms,current,ExpandTo::Mundane);
                current = next;

                for (auto trace : "|-JL7F") {
                    if (auto maybe_best = to_shortest_path(trace,current)) {
                        possible.push_back(best_trace_t{trace,maybe_best.value()});
                    }
                }
                std::print("\n'{}' {}",id,possible);
            }
    ```

    * I can at least confirm we still get 40 steps across on 'T' (as in example)

    ```text
    '2' [('J', 24), ('F', 24)]
    '9' []
    'T' [('-', 40)]
    't' [('L', 24), ('7', 24)]    
    ```

WOW! My Dijkstra is SUPER SLOWon the real input! These are on 19^2 = 361 x 361 squares.

```text
'2' [('J', 1008)]
'9' [('-', 1346)]
'B' [('|', 954), ('L', 926), ('F', 920)]
'C' [('|', 880), ('L', 1116), ('F', 958)]
'D' [('7', 1098)]
'F' [('L', 1012)]
'G' [('|', 1098), ('-', 942), ('J', 892), ('L', 1028), ('7', 1012), ('F', 1082)]
'H' [('-', 984), ('7', 892), ('F', 912)]
'J' [('F', 964)]
'K' [('F', 1148)]
'M' [('|', 954)]
'N' [('7', 918)]
'P' [('|', 900), ('J', 1016), ('7', 880)]
'Q' [('-', 1058), ('J', 836), ('L', 1042)]
'R' [('F', 1126)]
'S' [('|', 1066), ('-', 872), ('J', 1034), ('L', 1000), ('7', 876), ('F', 904)]
'T' [('-', 1240)]
'V' []
'W' [('J', 946)]
'b' [('-', 832), ('J', 898), ('L', 1080)]
'c' []
'd' [('|', 938), ('J', 856), ('7', 864)]
'f' [('-', 1000)]
'g' [('L', 1090)]
'h' [('7', 926)]
'j' [('J', 962)]
'k' [('|', 938), ('-', 1024), ('J', 1040), ('L', 1016), ('7', 946), ('F', 918)]
'm' []
'n' [('|', 988)]
'p' [('-', 992), ('7', 1020), ('F', 876)]
'q' [('|', 1102), ('J', 1128), ('7', 1074)]
'r' [('-', 970), ('7', 940), ('F', 1134)]
's' [('L', 1004)]
't' [('|', 938), ('L', 930), ('F', 876)]
'v' [('|', 938)]
'w' [('-', 868), ('J', 1070), ('L', 848)]
```

I suppose I could now make my path-finder more efficient?

* I could search for all possible best paths at once?
    * For now I apply a single dijktsra on each entry on each side left,upper,bottom separately.
* On the other hand, I have a hunch I really only need to apply it to mundane rooms?
    * For each expansion I can explore rooms as black-boxes with known traces and length?

So next step is to implement a best-path that takes a model of found traces through each room?

* It seems we now create a grid of rooms with known traces?
* We are then to implement a shortest-path through those rooms?
* The next is now to extend current position with the available traces though adjacent rooms?
* It seems we now actually HAVE a model of back-box-rooms in ANY state of expansion?

But my brain STILL fails to grasp the recursion!

* What is the 'id' of the black-box-room?
    * Is it the id of the id -> mundane expansion step?

Can we see the recursive pattern if we examine the expansion steps we have studied so far?

* level 1: id -> mundane gives us the traces through mundane room with id.
* level 2: id -> recursive -> mundane

NO! My head hurts!

Let's wet our appetite by implementing search of a grid of black-box-rooms from bottom mundane traces?

So lets begin carefully?

* I decided to use 'traced' as the model of a room as its possible traces through it.

* For the expanded example we know the best path for the trace '-' (left to right) is 40 steps.

```cpp
    bool test_6(rooms_t const& rooms) {
        using traced_t = std::map<char,size_t>; // map trace -> distance
        traced_t next{};
        return (next.contains('-') and next['-'] == 40);
    }
```

So now we can try to implement a search algorithm that fins all traces on a grid of smaller 'traced'?

* NO! I still get confused! Too many conflicting dimensions?
* And I think I fails to write the program as long as I can't 'talk' about the algorithm.
* And to be able to talk about the algorithm I need to have invented the terms and what types to represent those terms?

I think I need to start by creating the 'traced' for each mundane room?

* Is this a special case?
* I crated it as 'base_traceds' for now.

```cpp
        using traced_t = std::map<char,size_t>; // map trace -> distance
        using traceds_t = std::map<char,traced_t>; // lookup id -> traced

        // first recursive from room 'T' recursive
        auto const& [T_recursive,T_mundane] = rooms.at('T');
        size_t S = std::get<0>(rooms.at('T')).size(); // awkward, but this is the scaling factor / room side size

        traceds_t base_traceds{};
        {
            // First init all traced for the mundane rooms
            for (auto const& [id,rm] : rooms) {
                auto const& [recursive,mundane] = rm;

                auto& traced = base_traceds[id]; // create and get ref to mutate in-place
                for (auto trace : "-|JL7F") {
                    if (auto maybe_best = to_shortest_path(trace,mundane)) {
                        traced[trace] = maybe_best.value();
                    }
                }
            }
            std::print("\n0:{}",base_traceds);
        }

        using traceds_grid = std::vector<std::vector<traced_t>>; // grid of traced_t

        // ??

        traced_t next{};

        return (next.contains('-') and next['-'] == 40);

```

* It seems to output something I can use?

```text
0:{'2': {'F': 4, 'J': 4}, '9': {}, 'T': {'-': 6, '7': 4, 'F': 4, 'J': 8, 'L': 4, '|': 6}, 't': {'7': 4, 'L': 4}}
```

* I can now expand room 'T' recursive map into a grid of traced_t?

I now have some still missing pieces to this puzzle.

* I need to expand each id in room 'T' recursive map and create an traceds_grid?

    * Now 'traceds_grid' is not a good name as it kind-of sounds like a grid of traceds.
    * But it is a grid of traced_t.
    * But traced_grid_t sounds like a 'traced grid'.
    * DARN! How complicated can it be?

Anyhow, what shall I call the expanded grid?

* First I think this is still a special case?

    * We are expanding and id to a traced.
    * But in the next iteration we are to expand a grid of traced?
    * But where did the id's go?

My brain STILL does not 'see' how the recursion happens?

* First we 'lift' a mundane room to a 'traced'.
* Then we expand an id on a recursive map to a 'lifted' mundane room.
* But these operations seems to go in opposite directions?
* A 'lift' shrinks a room to a traced.
* But 'expand' turns and 'id' to a 'traced'.

I can't afford to drill down from the top. Because then I will have created a super-huge grid before I even get to the traced mundane room at the bottom.

* So I need to somehow back-track bottom up?
* I fell I should be able to identify this back-tracking from the example?
* If we can figure out how we back-track to the 'T' room recursive room?
* But a traced room does NOT KNOW what recursive room needs it?
* I can image I am at level 0 recursive room.
* Then I can expand it to a grid of 'traced' by looking them up in my base_traceds.
* But then to turn the new grid-of-traceds I need to apply THE SEARCH!!
* It is THE SEARCH that allows me to compress THE WHOLE GRID to a new traced!

OK, so I now understand the search-to-traced step.

* But how do I apply the cerated traced fo the next hight up recursion?
* What is the connection between level 1 and level 0 of expanding the recursive map?

So there must be some form of top-down drilling to follow the id->id->id down the expansions?

* Maybe we can make it check for the top-level to ask for the traced for an id?
* The question could be get_traced(id,level-1)?
* The get_traced can now look up the recursive map for room id and expand it to a grid of traced.
* This in turn results in a call to get_traced(id´,level-2)?

So get_traced is in fact recursive?

* And the terminating condition is level==0 in which case it can just return the base_traceds[id]?

## 20261214

GREAT! My approach is working now.

Next is to design a shortest-path that we can throw at our expanded showroom.

And we already know a flood-fill Dijkstra works for this. So now we have to implement it yet again.

First I compressed the expand algorithm to a helper function.

```cpp
enum class ExpandTo {
    Unknown
    ,Recursive
    ,Mundane
    ,Undefined
}; // ExpandTo

grid_t to_expanded(size_t S,rooms_t const& rooms,grid_t const& current,ExpandTo to) {
    grid_t next{};
    for (uint r=0;r<current.size();++r) {
        auto const& row = current[r];
        // Init S rows for each current row
        for (uint i=0;i<S;++i) next.push_back(row_t{});
        // Expand row id -> grid
        for (auto const& id : row) {
            auto const& [recursive,mundane] = rooms.at(id);
            for (uint i=0;i<S;++i) {
                if (to == ExpandTo::Recursive) next[r*S+i] += recursive[i];
                else next[r*S+i] += mundane[i];;
            }
        }
    }
    return next;
}
```

And used it in test of generating first and second example ok.

Now tome to implement Dijkstra-on-grid again.

{% raw %}
```cpp
            // Dijkstra
            {
                std::map<vec_t,std::tuple<size_t,vec_t>> tracked{}; // Dijkstra pos -> distance,prev
                using state_t = std::tuple<vec_t,size_t>; // pos,distance
                std::set<state_t> seen{};
                std::deque<state_t> q{};
                tracked[start] = std::make_tuple(
                     0
                    ,vec_t{}
                );
                q.push_front(std::make_tuple(start,0));
                while (q.size()>0) {
                    state_t current = q.front();
                    q.pop_front();

                    auto [at,traveled] = current;

                    if (traveled >= best) continue;

                    if (seen.contains(current)) continue;
                    seen.insert(current);

                    std::print("\n{}",current);

                    auto [r,c] = at;

                    // There?
                    if (c == S-1) {
                        best = std::min(best,traveled);
                        std::print("\nthere:{} best:{}",current,best);
                    }

                    // explore
                    for (auto dp : std::vector<vec_t>{{0,1},{1,0},{0,-1},{-1,0}}) {
                        auto [dr,dc] = dp;
                        auto nr = r + dr;
                        auto nc = c + dc;

                        if (nr > S) continue;
                        if (nc > S) continue;
                        if (nr < 0) continue;
                        if (nc < 0) continue;

                        if (grid[nr][nc] == '#') continue;

                        vec_t next{nr,nc};

                        // Tracked?
                        if (not tracked.contains(next)) {
                            tracked[next] = {std::numeric_limits<size_t>::max(),at};
                        }

                        // Better?
                        auto& [td,prev] = tracked[next]; // ref to tracked distance, prev
                        if (traveled+1 < td) {
                            // new better
                            td = traveled+1;
                            prev = at;

                            q.push_front(std::make_tuple(
                                 next
                                ,traveled+1
                            ));
                        }
                    }

                } // while q
                std::print(" -> seen:{}",seen.size());
            } // dijkstra

```
{% endraw %}

I am still not satisfied with my design.

* Being a dijkstra I do not need seen?
* And being a dijkstra I can actually terminate when I am at the end?

    * A Dijkstra always filter out worse steps in a bfs.
    * So those on q are always the best path to the stated position.
    * Thus, when we reach end, this IS a best path
    * There may be other equally good but we do not care?
    * Or do we for our puzzle?
    * We should register all possible best path alternative?

 Anyhow, maybe it is good enough for now?

 Now what is next?

 * We know what rooms we have!
 * So what options do we have to travel rooms in the best way?
 * Also, what options do we have to travel expanded rooms?

 Let's begin by finding out what paths through our rooms exists?

 * For my example I got

    ```text
    '2' LU:18446744073709551615 LR:18446744073709551615 LB:18446744073709551615 UR:18446744073709551615 UB:18446744073709551615
    '9' LU:18446744073709551615 LR:18446744073709551615 LB:18446744073709551615 UR:18446744073709551615 UB:18446744073709551615
    'T' LU:18446744073709551615 LR:6 LB:18446744073709551615 UR:4 UB:18446744073709551615
    't' LU:18446744073709551615 LR:7 LB:18446744073709551615 UR:4 UB:18446744073709551615
    ```

    * A visual inspection shows only diagonals exists.
    * But I have a bug. Room 2 have paths LU and BR

So I had missed to implement all applicable start edges and exit edges in helper functions.

I then traced what I thought was a bug for room 9.

* But room 9 IS blocked (A diagonal +r,+c does NOT count as a valid step)!

* For my example rooms I now get.

    ```text
    '2' LU:4 LR:18446744073709551615 LB:18446744073709551615 UR:18446744073709551615 UB:18446744073709551615 BR:3
    '9' LU:18446744073709551615 LR:18446744073709551615 LB:18446744073709551615 UR:18446744073709551615 UB:18446744073709551615 BR:3
    'T' LU:8 LR:6 LB:4 UR:4 UB:6 BR:3
    't' LU:13 LR:7 LB:4 UR:4 UB:7 BR:3    
    ```

    * '2' LU and BR ok
    * '9'  ALL shall be blocked!
    * 'T' all OK.
    * 't' ONLY LB and UR OK!

* It turned out I filtered out-of-bounds on '>' count. The correct is '>=' count (S)

    ```cpp
        // index 0..S-1 allowed!
        if (nr >= S) continue;
        if (nc >= S) continue;
        if (nr < 0) continue;
        if (nc < 0) continue;

    ```

    * Now I get.

    ```text
    '2' LU:4 LR:18446744073709551615 LB:18446744073709551615 UR:18446744073709551615 UB:18446744073709551615 BR:4
    '9' LU:18446744073709551615 LR:18446744073709551615 LB:18446744073709551615 UR:18446744073709551615 UB:18446744073709551615 BR:18446744073709551615
    'T' LU:8 LR:6 LB:4 UR:4 UB:6 BR:4
    't' LU:18446744073709551615 LR:18446744073709551615 LB:4 UR:4 UB:18446744073709551615 BR:18446744073709551615
    ```    

    * '2' LU and BR ok
    * '9'  ALL blocked ok
    * 'T' all OK.
    * 't' LB and UR ok

For my real input the log is hard to read.

* The max size_t values for 'no path' clutters the log.

I May have to think about a new return value type for my path searches?

* Maybe tuple (start,end,distance)?

Then I can maybe apply that for the puzzle solution?

## 20261213

I started over with plain string grid 

```cpp
        // expand T with mundane rooms
        auto const& [sr,sm] = rooms.at('T');
        size_t S = sr.size(); // side
        grid_t current = sr;
        grid_t next{};
        for (uint r=0;r<S;++r) {
            auto const& row = current[r];
            // Init S rows for each current row
            for (uint i=0;i<S;++i) next.push_back(row_t{});
            // Expand row id -> grid
            for (auto const& id : row) {
                auto const& [next_r,next_m] = rooms.at(id);
                for (uint i=0;i<S;++i) {
                    next[r*S+i] += next_m[i];
                }
            }
        }
```

And we can 'repeat' this to do recursive followed by mundane

```cpp
        grid_t current = sr;
        grid_t next{};
        {
            for (uint r=0;r<current.size();++r) {
                auto const& row = current[r];
                // Init S rows for each current row
                for (uint i=0;i<S;++i) next.push_back(row_t{});
                // Expand row id -> grid
                for (auto const& id : row) {
                    auto const& [next_r,next_m] = rooms.at(id);
                    for (uint i=0;i<S;++i) {
                        next[r*S+i] += next_r[i];
                    }
                }
            }
        }
        current = next;
        next.clear();
        // expand current with mundane
        {
            for (uint r=0;r<current.size();++r) {
                auto const& row = current[r];
                // Init S rows for each current row
                for (uint i=0;i<S;++i) next.push_back(row_t{});
                // Expand row id -> grid
                for (auto const& id : row) {
                    auto const& [next_r,next_m] = rooms.at(id);
                    for (uint i=0;i<S;++i) {
                        next[r*S+i] += next_m[i];
                    }
                }
            }
        }

```

Where of course the only difference is that we pick recursive rooms in the first expansion and mundane rooms in the second.

* So at least we can expand on pure string grids ok.

BUT - We know this will NOT DO for the nine expansion on 19x19 sized rooms!

* It seems we want to ask what best paths exists from one edge to another of a room?
* In this way we can analyze a single room or an expanded room for possible best paths edge-to-edge?

So we can refactor our helper to_shortest_path to take a start edge and an end edge?

I implemented a helper for shortest path edge-to-edge and explored LR,LU,LB,UR,UB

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

I now ran into a design decision.

* I use my pre-written 'parsers' that generates cheap string_view aggregates.
* So I have no actual string copies so far.

And I am already sure I will NOT be able to build the actual grid to explore.

* I am to expand the grid eight times (puzzle description)
* Which ends up being a 9765625x9765625 grid for the final room 'T'.

That is a 10^14 tile grid!

* One giga-tiles is 10^9 tiles
* So 10^14 is 10^5 Giga-tiles.

So this means I should actually keep my approach to NOT actually create any new grid data.

* Can I somehow create the expansion based on my std::string_view snippet approach?

So far I have initiated the expansion to the first expanded row.

```cpp
    bool test_0(rooms_t const& rooms) {
        std::istringstream in{expected};
        auto s = in_to_string(in);
        auto expected = string_to_lines(s);

        grid_t expanded{};
        for (auto const& row : std::get<0>(rooms.at('T'))) {
            expanded.push_back("");
            for (char c : row) {
                auto [recursive,mundane] = rooms.at(c);

                row_t expanded_row{};


            }

        }

        return (expanded == expected);
    } // test_0

```

Maybe the simple design is to just make teh expanded row a vector of row_t?

Let's try!

* I now need to know if all rooms to expand are the same size?

```cpp
        for (auto const& room : rooms){
            auto const& [id,pair] = room;
            auto const& [recursive,mundane] = pair;
            std::print(
                "\n{} recursive:{}x{} mundane:{}x{}"
                ,id
                ,recursive.size()
                ,recursive[0].size()
                ,mundane.size()
                ,mundane[0].size()
            );
        }
```

For the example I could see they are in fact ALL quadratic and the same size.

```text
2 recursive:5x5 mundane:5x5
9 recursive:5x5 mundane:5x5
T recursive:5x5 mundane:5x5
t recursive:5x5 mundane:5x5
```

For my real input I could see they are in fact also ALL quadratic and the same size.

```text
2 recursive:19x19 mundane:19x19
9 recursive:19x19 mundane:19x19
B recursive:19x19 mundane:19x19
C recursive:19x19 mundane:19x19
D recursive:19x19 mundane:19x19
F recursive:19x19 mundane:19x19
G recursive:19x19 mundane:19x19
H recursive:19x19 mundane:19x19
J recursive:19x19 mundane:19x19
K recursive:19x19 mundane:19x19
M recursive:19x19 mundane:19x19
N recursive:19x19 mundane:19x19
P recursive:19x19 mundane:19x19
Q recursive:19x19 mundane:19x19
R recursive:19x19 mundane:19x19
S recursive:19x19 mundane:19x19
T recursive:19x19 mundane:19x19
V recursive:19x19 mundane:19x19
W recursive:19x19 mundane:19x19
b recursive:19x19 mundane:19x19
c recursive:19x19 mundane:19x19
d recursive:19x19 mundane:19x19
f recursive:19x19 mundane:19x19
g recursive:19x19 mundane:19x19
h recursive:19x19 mundane:19x19
j recursive:19x19 mundane:19x19
k recursive:19x19 mundane:19x19
m recursive:19x19 mundane:19x19
n recursive:19x19 mundane:19x19
p recursive:19x19 mundane:19x19
q recursive:19x19 mundane:19x19
r recursive:19x19 mundane:19x19
s recursive:19x19 mundane:19x19
t recursive:19x19 mundane:19x19
v recursive:19x19 mundane:19x19
w recursive:19x19 mundane:19x19
```

Good news. I need to determine the rooms sizes only once.

I now designed a test for expanded to be expected.

* This was the right exercise!
* I started by implementing the actual comparison first.
* Int this turned out WELL as I had to be able to index into my 'virtual' expanded grid.

I designed a model of the expanded grid as an aggregate of views into source grids

```cpp

        auto workshop = rooms.at('T');
        auto const& [T_recursive,T_mundane] = workshop;

        // All rooms the same size
        size_t R = T_recursive.size();
        size_t C = T_recursive[0].size();

        size_t N=1; // expansion count

        // one expansion gives expanded size R*R x C*C cells
        size_t ER = std::pow(R,N+1);
        size_t EC = std::pow(C,N+1);

        using expanded_row_t = std::vector<grid_t>;
        using expanded_grid_t = std::vector<expanded_row_t>;
        // Tricky to pre-create and still have valid string_view:s
        // Use a view of T_mundane as init grid:s
        expanded_grid_t expanded(
             ER
            ,expanded_row_t(EC,T_mundane)
        );
```

I could now map the 'real world' coordinates into the expanded model

```cpp
        std::print("\nexpanded:{}x{}",ER,EC);

        bool matched = (ER == expected.size()) and (EC == expected[0].size());

        for (size_t er=0;er<expected.size();++er) {
            for (size_t ec=0;ec<expected[0].size();++ec) {
                auto ch = expected[er][ec];

                // map to expanded room index
                size_t room_r = er / R;
                size_t room_c = ec / C;
 
                // map to expanded grid (fold back to expanded room)
                size_t r = er % R;
                size_t c = ec % C;

                char x_ch = expanded[room_r][room_c][r][c];

                std::print("\n({},{})='{}' -> ({}:{},{}:{})='{}",er,ec,ch,room_r,r,room_c,c,x_ch);

                matched = matched and (ch == x_ch);

                if (not matched) break;

            }
        }

```

Now we need to actually create the expanded grid.

WAIT! I am confused!

* I have now made the expanded into a 25x25 grid of ROOMS!
* I am to do it the other way around!

My expanded grid is made up of a grid of rooms. 

```cpp
        using expanded_row_t = std::vector<grid_t>;
        using expanded_grid_t = std::vector<expanded_row_t>;
```

* So after one expansion I actually should have a 5x5 of rooms.
* After the second expansion I should have 5^2 x 5^2 grid of rooms?

    * Each 'cell' is expanded into a room.

OK, all actually came out quote goos once I wrapped my head around al the little pieces.

```cpp
        using expanded_row_t = std::vector<grid_t>;
        using expanded_grid_t = std::vector<expanded_row_t>;
        expanded_grid_t expanded{};

        for (auto const& row : std::get<0>(rooms.at('T'))) {
            expanded.push_back(expanded_row_t{});
            for (char c : row) {
                auto [recursive,mundane] = rooms.at(c);
                expanded.back().push_back(mundane);
            }
        }

```

And the reference into the expanded also became not so ugly?

```cpp
        for (size_t er=0;er<expected.size();++er) {
            for (size_t ec=0;ec<expected[0].size();++ec) {
                auto ch = expected[er][ec];

                // map to expanded room index
                size_t room_r = er / R;
                size_t room_c = ec / C;
 
                // map to expanded grid (fold back to source room)
                size_t r = er % R;
                size_t c = ec % C;

                char x_ch = expanded[room_r][room_c][r][c];
                // std::print("\n({},{})='{}' -> ({}:{},{}:{})='{}",er,ec,ch,room_r,r,room_c,c,x_ch);
                matched = matched and (ch == x_ch);

                if (not matched) break;

            }
        }

```

So is this approach feasible?

* We are to do eight recursive plus one mundane expansion.
* This is nine expansions.
* For the example we expand with a 5x5 room.
* One expansion gets us expanded 5x5 grids.
* Each expansion grows the expanded with a factor 5 on both directions.
* 5^9 is roughly 2 million.
* The real input grows with a factor 19. 19^9 is still 3,2*10^11 !

So it seems we need more ways compress the representation!

* So we now for each expanded row it is actually the input row repeated R times (5 vs 19 times)
* So if we represent an expanded row as the pair row,count?

```text
    // expand row r the first time
    (r,5)

    // Expand that row r a second time
    ((r,5),5)
```

NO! Now I get confused again!

AND, I stray from the example that wants me to design a shortest path on the expanded grid I created.

So let's do that!

* Let us for now assume we actually need to somehow create a model of the full expanded showroom?
* Then we need a shortest path algorithm that operates on such a model.

Lets go with that and refactor when and if we feel we have to later?

NO!

* REMEMBER! Small steps! Easy to verify!

So first operate on the simple example grid as-is.

* Then refactor this to map coordinates to out expanded grid model as step 2. 

I could re-use dijkstra from day 10. So I made test_1 find the shortest path through example.

* It finds a 40 step path ok.

Now let's tackle a recursive expansion.

OK. That was easy. I only had to change to expand with a recursive room instead of a mundane room.

```cpp
        for (auto const& row : std::get<0>(rooms.at('T'))) {
            expanded.push_back(expanded_row_t{});
            for (char c : row) {
                auto [recursive,mundane] = rooms.at(c);
                expanded.back().push_back(recursive);
            }

        }
```

Now let's try to do one recursive expansion and the a final mundane expansion.

* Now my expanded type breaks down!
* I fail to expand a grid of grids into grid of grids of grids!

I can do the first recursive expansion with a helper function

```cpp
        // using expanded_row_t = std::vector<grid_t>;
        // using expanded_grid_t = std::vector<expanded_row_t>;
        auto rexpanded = to_rexpanded(rooms);
```

I can then loop over each grid of the rows of rexpanded.

```cpp
        for (auto const& rexpanded_row : rexpanded) {
            // rexpanded_row is std::vector<grid_t>
        }

```

But what type is the expanded grid now?

* We have f0: char -> grid (expansion of room id to recursive or mundane grid)
* We have f1: grid -> grid of grids (using f0 char -> grid on each room id in grid)
* We have f2: grid of grids -> expanded grid-of-grids
* We have f3: expanded grid-of-grids -> grid of expanded grid-of-grids

DARN! My brain hurts! I always find it hard to grasp recursive relations!!

Where can I look for input to untangle my thinking?

* Ok, so my hunch was that what I need is a 'recursive type'.
* That is, a type that implements the 'composite design pattern'.

And some googling and chatGPT with my experience of implementing these types I started to try out a new expanded type.

So I implemented a recursive type based on std::variant and indirection with std::shared_ptr.

```cpp
        // Recursive type
        size_t N=R;
        using id_t = char;
        struct r_grid_t; // forward for recursive cell variant
        using r_cell_t = std::variant<id_t,std::shared_ptr<r_grid_t>>;
        struct r_grid_t {
            using row_t = std::vector<r_cell_t>;
            std::vector<row_t> grid{};
        }; // r_grid_t

```

And OK, we can expand the first degree grid -> grid-of-grids.

```cpp
        auto to_r_grid = [](grid_t const& grid) -> std::shared_ptr<r_grid_t> {
            auto result = std::make_shared<r_grid_t>();
            for (auto row : grid) {
                result->grid.push_back(r_grid_t::row_t{});
                for (auto id : row) {
                    result->grid.back().push_back(id);
                }
            }
            return result;
        };

        auto start = to_r_grid(T_recursive);
        std::print("\n{} x {}",start->grid.size(),start->grid[0].size());

        // recurse
        r_grid_t recursed{};
        for (auto const& r_row : start->grid) {
            recursed.grid.push_back(r_grid_t::row_t{});
            for (auto const& r_cell : r_row) {
                if (std::holds_alternative<id_t>(r_cell)) {
                    auto id = std::get<id_t>(r_cell);
                    auto const& [recursive,mundane] = rooms.at(id);
                    auto r_grid = to_r_grid(recursive);
                    recursed.grid.back().push_back(r_grid);
                }
                else {
                    throw std::runtime_error(std::format("Error: Expected only id_t in variant"));
                }
            }
        }
```

But BOY, this is a clumsy and cumbersome type to work with!

So NO! I do NOT think this is the way to go?!

* I think we need so thing we can recurse also together with the best-path-finding?
* So given we know the best path on one expansion level, we can extend to the expanded room?

But I have to think more about this.

* ALSO, I have done it AGAIN!
* I have put work on a fancy data type instead of just building step-by-step as TERSE AS POSSIBLE!

So Know Thyself! Know Thyself and learn?