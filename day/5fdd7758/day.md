# --- Day 9: Peaceful Parlor ---

{% raw %}

## 20260101

Well, HAPPY NEW YEAR!

I am still stuck on this puzzle. And damn it if I am not going to break it?!

* First I shall now refactor my actual constraining function and use that in propagate.

I have now made a HUGE overhaul!

* All solve related functions not operate on options_grid_t.
* propagate now constrains current pos based on neighbors.

I Activated older tests to check that my code still works.

* And it does NOT
* I test for part 1 repaired.
* And my bug detector in propagate discovers a tile where the number of options grow!

What is going on?

```cpp
bool propagate(vec_t pos,options_grid_t& options_grid) {
    if (false) std::print("\npropagate {}",pos);
    size_t R = options_grid.size();
    size_t C = (R>0)?options_grid[0].size():0;

    // constrain pos and propagate to concerned neighbors
    std::queue<vec_t> q{};
    q.push(pos);
    while (q.size() > 0) {
        // BFS (FIFO queue)
        auto current = q.front();
        q.pop();

        auto [r,c] = current;
        auto& me = options_grid[r][c];
        auto possible_shapes = to_possible_shapes(current,options_grid);

        if (possible_shapes.size() == 0) return false; // constraints violation

        // Bug?
        if (possible_shapes.size() > me.size()) throw std::runtime_error(
            std::format("propagate ERROR: options for {} got larger {}->{}",current,me.size(),possible_shapes.size())
        );

        // Changed?
        bool did_change = (possible_shapes.size() < me.size());

        if (not did_change) continue;

        // Update
        me = possible_shapes;

        // Queue concerned neighbors
        for (auto [dr,dc] : DP) {

            auto nr = r+dr;
            auto nc = c+dc;

            // On grid
            if (nr<0) continue;
            if (nc<0) continue;
            if (nr>=R) continue;
            if (nc>=C) continue;

            vec_t neighbor_pos{nr,nc};

            auto& neighbor_options = options_grid[nr][nc];

            if (false) std::print(
                    "\n{}:{} explore:{}:{}"
                ,current
                ,me
                ,vec_t{nr,nc}
                ,neighbor_options);

            if (neighbor_options.size() > 0) {
                q.push(neighbor_pos);
            }

        } // explore dp,dc
    } // while q
    return true;
}
```

It seems I try to constrain a singleton?

```text
to_possible_shapes:({"RIGHT", "BOTTOM"}, {"TOP"}) -> {'L', '|'}Exception:propagate ERROR: options for (3, 0) got larger 1->2
```

* Now, should I even do this?
* And if so, is my debug code actually a a signal of an invalid grid?
* BUT - My test is on the initial grid exhaust of reduction.
* Also, I think this IS a bug as our algorithm should be designed to always reduce or leave unchanged?

So how do I find my bug?

AHA! It is my to_possible_shapes?

```cpp
shapes_t to_possible_shapes(edge_candidates_t const& edge_candidates) {
    shapes_t result{};
    auto const& [possible,available] = edge_candidates;

    for (auto shape : SHAPES) {
        auto const& shape_edges = EDGES_OF.at(shape);
        bool connects_all_available = std::ranges::includes(shape_edges,available);
        bool fits_union = std::ranges::all_of(
                shape_edges
            ,[&possible,&available](Edge edge){
                return possible.contains(edge) or available.contains(edge);
            }
        );
        if (connects_all_available and fits_union) {
            result.insert(shape);
        }
    }
    if (true) std::print("\nto_possible_shapes:{} -> {}",edge_candidates,result);
    return result;
}
```

* It ignores what the current options are!
* That is, it only looks at provided edge candidates and returns what is possible.

So my code is still skewed away from what I actually need for the solver?

* Maybe it should take available options and return constrained options?

What is it that propagate asks for?

```cpp
    while (q.size() > 0) {
        // BFS (FIFO queue)
        auto current = q.front();
        q.pop();

        auto [r,c] = current;
        auto& me = options_grid[r][c];
        auto possible_shapes = to_possible_shapes(current,options_grid);

        if (possible_shapes.size() == 0) return false; // constraints violation

        // Bug?
        if (possible_shapes.size() > me.size()) throw std::runtime_error(
            std::format("propagate ERROR: options for {} got larger {}->{}",current,me.size(),possible_shapes.size())
        );

        // Changed?
        bool did_change = (possible_shapes.size() < me.size());

        if (not did_change) continue;

        // Update
        me = possible_shapes;

        // ...

```

YES - It asks for what is possible at position on current grid.

* Now, what trips me off is that I can't understand why it thinks more options that are currently there are possible?

WAIT! The original grid contains singletons from the beginning!

* And we must NOT mutate those!
* Instead, any singleton must be left alone and used to further constrains its neighbors!
* So either I filter to NOT further constrain a singleton?
* Or, I make to_possible_shapes into a to_constrained_options?

  * It then takes current options at a cell.
  * And see what still fits with neighbors?

I have now made to_shape_options take options to reduce.

```cpp
shapes_t to_possible_shapes(shapes_t const& provided,edge_candidates_t const& edge_candidates) {
    shapes_t result{};
    auto const& [possible,available] = edge_candidates;

    for (auto shape : provided) {
        auto const& shape_edges = EDGES_OF.at(shape);
        bool connects_all_available = std::ranges::includes(shape_edges,available);
        bool fits_union = std::ranges::all_of(
                shape_edges
            ,[&possible,&available](Edge edge){
                return possible.contains(edge) or available.contains(edge);
            }
        );
        if (connects_all_available and fits_union) {
            result.insert(shape);
        }
    }
    if (false) std::print("\nto_possible_shapes:{} -> {}",edge_candidates,result);
    return result;
}
```

* So I should in fact rename it to something like to_reduced_options?

Anyhow, I now get another debug error.

```text
to_possible_shapes:({}, {}) -> {}
(0, 3):{} -> {}Exception:ERROR: to_propagated failed to propagate grid
```

* I try to reduce a void (blocking) tile?!

I added an ignore to reduce (propagate on) a void (empty options) tile.

```cpp
bool propagate(vec_t pos,options_grid_t& options_grid) {
    // ...
    while (q.size() > 0) {

        // ...

        auto [r,c] = current;
        auto& me = options_grid[r][c];

        if (me.size()==0) continue; // blocking tile

```

* Now I was tempted to ignore also singleton tiles?!
* But then I imagined I needed to try to constrain also singletons?
* Because if they disappear when constraints are propagated I have an invalid grid?

  * That is, I need to propagate constraints to ALL tiles to see that they hold up?

Yes, Claude agrees.

* I need to propagate constraints to ALL tiles (including singletons)
* I no shape satisfy its neighbors the grid violates the constraints and must be rejected.

But Claude also alerted me to another bug in my code.

* I currently apply a 'guess' (repair) before calling propagate.
* This means propagate can NOT detect that change.
* So it must always expand on the start position!

I added this change by changing the did_change flag (renamed to )

```cpp
        // Notify neighbors?
        // If we 'changed' we need propagate this constraint change to our neighbors,
        // Also, the start position 'pos' is most likely set to a 'guess'
        // Thus we can NOT detect a change to pos (it is already there)
        // So make notify_neighbors be true if we are at start position
        // What about an eternal loop neighbor changed, pos examined again ...
        // I think not? 'we' actually dont change. So this limits neighbor to change due to us.
        // So any ripple effects should die out as we always constrains to smaller option set.
        bool notify_neighbors = (current == pos) or (possible_shapes.size() < me.size());

        if (not notify_neighbors) continue;

```

That should take care of that for now?!

Now I should perhaps test that an invalid repair makes propagate fail?

* YES, I did,

```cpp
        {
            // start
            // ...#..
            // ......
            // F...F.
            // L..7..
            // ......
            // ...#..

            // propagated
            // F-7#F7
            // L.....
            // F..JF.
            // L..7..
            // F.....
            // L-J#LJ            
            for (repair_t invalid_repair : std::vector<repair_t>{
                 {{3,0},'J'} // Can't make path to outside of grid
                ,{{2,1},'L'} // Can't ignore neighbor singleton
                ,{{1,3},'|'} // Can't connect to blocked tile
                ,{{0,0},'J'} // Must be correct corner
                ,{{2,0},'L'} // Can't ignore tile below 
                ,{{4,1},'|'} // Can't violate second order tile (4,0):'F' 
            }) {
                auto invalid = tf.model[0];
                auto [pos,repair] = invalid_repair;
                auto [r,c] = pos;
                invalid[r][c] = repair; 
                auto options_grid = to_options_grid(invalid);
                if (std::print("\ntest invalid repair:{}",invalid_repair);propagate(pos,options_grid)) return false;
            }
        }
```

OK, I feel quite safe for now?!

Claude noted me I should add some OK test cases to

* To ensure propagate does not think OK repairs are invalid?

```cpp
        {
            // Test pass
            // propagated
            // F-7#F7
            // L.....
            // F..JF.
            // L..7..
            // F.....
            // L-J#LJ            
            for (repair_t valid_repair : std::vector<repair_t>{
                 {{0,0},'F'}
                ,{{1,0},'L'}
                ,{{2,3},'J'}
                ,{{4,0},'F'}
            }) {
                auto valid = tf.model[0];
                auto [pos,repair] = valid_repair;
                auto [r,c] = pos;
                valid[r][c] = repair;
                auto options_grid = to_options_grid(valid);
                if (std::print("\ntest valid repair:{}",valid_repair);not propagate(pos,options_grid)) return false;
            }            
        }

```

While I'm at it and have a fresh understanding i tweaked to_possible_shapes to mirror it semantically.

* It is now 'to_constrained'

```cpp
// constrain current shapes by edge candidates (possible and available)
shapes_t to_constrained(shapes_t const& current,edge_candidates_t const& edge_candidates) {
    shapes_t result{};
    auto const& [possible,available] = edge_candidates;

    for (auto shape : current) {
        auto const& shape_edges = EDGES_OF[shape];
        // Must connect all available (incoming connection)
        bool connects_all_available = std::ranges::includes(shape_edges,available);
        // Must fit the union of possible and available connections
        bool fits_union = std::ranges::all_of(
             shape_edges
            ,[&possible,&available](Edge edge){
                return possible.contains(edge) or available.contains(edge);
            }
        );
        if (connects_all_available and fits_union) {
            result.insert(shape);
        }
    }
    if (false) std::print("\nto_possible_shapes:{} -> {}",edge_candidates,result);
    return result;
} // to_constrained

```

* Which matches what propagation needs (it need to propagate the 'constraints') 

```cpp
bool propagate(vec_t pos,options_grid_t& options_grid) {
    // ...

std::queue<vec_t> q{};

    while (q.size() > 0) {

        auto [r,c] = at;
        auto& me = options_grid[r][c];

        if (me.size()==0) continue; // Ignore blocking tile

        // Propagate the constraints to 'me'
        auto possible_shapes = to_constrained(at,options_grid);

        // ...

```

## 20261231

So now it is time to identify the areas of undetermined.

* We have 816 sub (unconnected) paths.
* This means we have an unknown number of areas of undetermined tiles.

Should be easy enough to partition up?

* My insight is that each such area of undetermined tiles are independent!
* That is, each area is to connect one or more pairs of sub-paths adjacent to it.
* And I imagine each area may thus have a very limited set of options to do that?

Anyhow, lets design a flood-fill to identify the undetermined areas?

```cpp
        {
            // Find islands of undetermined tiles
            std::set<vec_t> undetermineds{};
            for (uint i=2;i<=6; ++i) {
                auto undetermined = pos_with_options_count(i,options_grid);
                undetermineds.insert(undetermined.begin(),undetermined.end());
                std::print("\nundetermined {}:{} acc:{}",i,undetermined.size(),undetermineds.size());
            }
            std::print("\nundetermineds:{}",undetermineds.size());
        }
```

I now discover a BUG in my pos_with_options_count!

```text
undetermined 2:34 acc:25
undetermined 3:16 acc:31
undetermined 4:10 acc:31
undetermined 5:10 acc:31
undetermined 6:12 acc:33
undetermineds:33
```

* I already know from the histogram what each count should be!

```cpp
    bool P2Test_to_partitioned(Model const& model) {
        std::print("\nP2Test_to_partitioned");
        seen_repair_t seen{};
        auto options_grid = to_propagated(model,seen);
        print(to_model(options_grid));
        auto histogram = to_histogram(options_grid);
        for (auto const& entry : histogram) {
            std::print("\n{}:{}",entry.first,entry.second.size());
        }
        // ...

```

```text
0:2
1:66
2:24
3:6
6:2
```

So where do pos_with_options_count go wrong?

* I suspect I cerate 'voids' by calling operator[] on invalid cells?
* Actually no - it looks legit?

```cpp
using vecs_t = std::vector<vec_t>;
vecs_t pos_with_options_count(size_t count,options_grid_t const& options_grid) {
    vecs_t result{};
    size_t R = options_grid.size();
    size_t C = (R>0)?options_grid[0].size():0;
    for (size_t r=0;r<R;++r) {
        result.push_back({});
        for (size_t c=0;c<C;++c) {
            auto const& options = options_grid[r][c];
            if (options.size() == count) result.push_back(vec_t{r,c});
        }
    }
    if (true) std::print("\npos_with_options_count: {} = {}",count,result.size());
    return result;
}
```

* But my code seems to indicate I find overlapping positions?

```text
0:2
1:66
2:24
3:6
6:2
pos_with_options_count: 1 = 76
partitions:14
model sub paths:14
pos_with_options_count: 2 = 34
undetermined 2:34 acc:25
pos_with_options_count: 3 = 16
undetermined 3:16 acc:31
pos_with_options_count: 4 = 10
undetermined 4:10 acc:31
pos_with_options_count: 5 = 10
undetermined 5:10 acc:31
pos_with_options_count: 6 = 12
undetermined 6:12 acc:33
undetermineds:33
```

What is going on?!! Why does histogram and pos_with_options_count disagree?

```cpp
    // map options count to positions 
    using histogram_t = std::map<size_t,std::vector<vec_t>>;
    auto to_histogram = [](options_grid_t const& options_grid) -> histogram_t {
        size_t R = options_grid.size();
        size_t C = (R>0)?options_grid[0].size():0;
        histogram_t histogram{};
        for (uint r=0;r<R;++r) {
            auto const& row = options_grid[r];
            for (uint c=0;c<C;++c) {
                auto const& option = row[c];
                histogram[option.size()].push_back(vec_t{r,c});
            }
        }
        return histogram;
    }; // to_histogram

```

I had to consult Claude to spot it!

* My pos_with_options_count had remains from a grid-building-algorithm

```cpp
// pos_with_options_count

// ...

for (size_t r=0;r<R;++r) {
        // result.push_back({}); // NO. We are NOT building a grid with rows!
        for (size_t c=0;c<C;++c) {

```

So I now designed a prototype.

```cpp
        auto to_undetermined_island = [](vec_t at,options_grid_t const& options_grid) -> vecs_t{
            return {};
        };

        {
            // Find islands of undetermined tiles
            std::set<vec_t> undetermineds{};
            for (uint i=2;i<=6; ++i) {
                auto undetermined = pos_with_options_count(i,options_grid);
                undetermineds.insert(undetermined.begin(),undetermined.end());
                std::print("\nundetermined {}:{} acc:{}",i,undetermined.size(),undetermineds.size());
            }
            std::print("\nundetermineds:{}",undetermineds.size());
            using islands_t = std::set<vecs_t>;
            islands_t islands{};
            while (undetermineds.size()>0) {
                vec_t at = *undetermineds.begin();
                auto island = to_undetermined_island(at,options_grid);
                islands.insert(island);
                for (auto pos : island) {
                    undetermineds.erase(pos);
                }
                break; // until to_undetermined_island to prevent eternal loop
            }
        }

```

* Where I imagine to_undetermined_island could be some form of flood fill?

So how di we write a flood fill again?

```cpp
        auto to_undetermined_island = [](vec_t at,options_grid_t const& options_grid) -> vecs_t {
            size_t R = options_grid.size();
            size_t C = (R>0)?options_grid[0].size():0;
            std::set<vec_t> seen{};
            std::queue<vec_t> frontier{};
            frontier.push(at);

            while (frontier.size()>0) {
                auto current = frontier.front();
                frontier.pop();
                auto [r,c] = current;
                auto const& options = options_grid[r][c];

                if (options.size() <= 1) continue; // guard against invalid start

                seen.insert(current);

                for (auto [dr,dc] : DP) {
                    auto nr = r+dr;
                    auto nc = c+dc;

                    if ((nr < 0) or (nc<0) or (nr>=R) or (nc>=C)) continue;

                    vec_t neighbor_pos{nr,nc};
                    if (seen.contains(neighbor_pos)) continue;
                    auto neighbor_options = options_grid[nr][nc];
                    if (neighbor_options.size() <= 1) continue;
                    frontier.push(neighbor_pos);
                }
            }

            return {seen.begin(),seen.end()};
        };

```

* It seems to do its job on the first try?!!

```cpp
            // Find islands of undetermined tiles
            std::set<vec_t> undetermineds{};
            for (uint i=2;i<=6; ++i) {
                auto undetermined = pos_with_options_count(i,options_grid);
                undetermineds.insert(undetermined.begin(),undetermined.end());
            }
            std::print("\nundetermineds:{}",undetermineds.size());
            using islands_t = std::set<vecs_t>;
            islands_t islands{};
            while (undetermineds.size()>0) {
                vec_t at = *undetermineds.begin();
                auto island = to_undetermined_island(at,options_grid);
                std::print("\nat:{} island:{}",at,island.size());
                islands.insert(island);
                for (auto pos : island) {
                    undetermineds.erase(pos);
                }
                // break; // until to_undetermined_island to prevent eternal loop
            }
            std::print("\nislands:{}",islands.size());
```

It seems to find the two islands in the propagated example?

```text
P2Test_to_partitioned
F7F-.....7
|||F..|L..
..||FJL-..
...LJF-..J
L..7#L..-7
F..JF-.F7|
|F7#L..|||
|||F...JLJ
||||..---7
LJLJL----J
R:10 x C:10
0:2
1:66
2:24
3:6
6:2
partitions:14
model sub paths:14
undetermineds:32
at:(0, 4) island:23
at:(2, 0) island:9
islands:2
```

And on the real input I can now get to grips what we are dealing with?

```text
R:140 x C:140
0:598
1:17093
2:1368
3:466
6:75
partitions:816
model sub paths:816
undetermineds:1909
at:(0, 1) island:6
at:(0, 104) island:4
at:(1, 49) island:4
at:(1, 98) island:7
at:(2, 8) island:20
...
at:(135, 103) island:4
at:(136, 3) island:8
at:(138, 36) island:4
at:(138, 71) island:4
at:(138, 111) island:4
islands:220
```

REALLY god news!

* We have undetermineds:1909 distributed onto 'Only' 220 islands!

Now next question is how many sub-paths that terminates in each undetermined region?

To make this more convenient I made the island seeking function return also the perimeter.

```cpp
        using island_t = std::tuple<std::set<vec_t>,std::set<vec_t>>;
        auto to_undetermined_island = [](vec_t at,options_grid_t const& options_grid) -> island_t {

            while (frontier.size()>0) {

                for (auto [dr,dc] : DP) {

                    if (neighbor_options.size() <= 1) {
                        // determined
                        perimeter.insert(neighbor_pos);
                        continue;
                    }

```

I can now map island perimeters to sub path terminators.

```cpp
            using island_terminators_t = std::map<size_t,vecs_t>; // island index -> neighbor path terminators
            island_terminators_t island_terminators{};
            for (auto const& sub_path : grid_sub_paths) {
                auto const& [path,is_loop] = sub_path;
                auto lhs = path.front();
                auto rhs = path.back();
                for (uint i=0;i<islands.size();++i) {
                    auto const& [members,perimeter] = islands[i];
                    if (perimeter.contains(lhs)) island_terminators[i].push_back(lhs);
                    if (perimeter.contains(rhs)) island_terminators[i].push_back(rhs);
                }
            }
            for (uint i=0;i<island_terminators.size();++i) {
                std::print("\nisland:{} terminators:{}",i,island_terminators[i].size());
            }

```

For the example I think it does the right thing?

```text
model sub paths:14
undetermineds:32
at:(0, 4) members:23 perimeter:22
at:(2, 0) members:9 perimeter:10
islands:2
island:0 terminators:20
island:1 terminators:8
```

* For the example this is not so encouraging (few islands and many adjacent path terminators to connect)?

For the real input it may or may not be good news?

```text
...
island:204 terminators:12
island:205 terminators:4
island:206 terminators:6
island:207 terminators:22
island:208 terminators:4
island:209 terminators:10
island:210 terminators:8
island:211 terminators:6
island:212 terminators:4
island:213 terminators:4
island:214 terminators:4
island:215 terminators:4
island:216 terminators:8
island:217 terminators:4
island:218 terminators:4
island:219 terminators:4
```

WAIT!

* For each island we do not need the sub paths to determine the terminators to connect.
* We already see that from offered connections.

Question is now how we proceed from here?

* We now have separate islands to solve one-by-one.
* In best case each have only one solution that connects all terminators and internal members.
* But more realistically there are options (alternative configurations to connect in-and-outs of islands)?

We can now basically think of this as 'connect sub-paths with island options'?

* Consider we per-solve each island into a set of candidate solutions?
* Then the solution we seek is the permutation of island solutions that connects sub-paths to a single loop?
* Is this now a brute-force as last step?

  * An island with two terminators should have a single solution?
  * And island with four terminators should have max two solutions?
  * An island with 2N terminators should then have - what number of ways to pick pairs?
  * I did some chatting with Claude and I think I will stop here.
  * We get into combinatorics of connecting pairs with non-crossing paths.
  * Which is defined by something called the 'catalan number'

Anyways, I think this is out of scope for solving this puzzle.

I was now hopeful all my findings would show I have an even number of terminators to connect for each island.

* But I have NOT!
* Island 32 has 9 members and 9 terminators on its perimeter!
    * island:32 at:(19, 53) members:9 perimeter:12
    * But from what I can see it actuallu has only 6 terminators?

```text
    5       6
    234567890
    |LJLJL
19  L...-7
    F...F
    L...L
    F7||FJ
```

OK, so are we chasing down a rabbit hole here?

* If I implement a solver for this regions I will not use this code anyways?

OK, so Claude helped me spot my error.

* I count a terminator if a sub-path ends on its perimeter.
* But a path may end on a shared perimeter of two islands.
* ANd then add to the count for each.
* BUT - I failed to check if the path end offers a shape with an edge into the island!

OK, so this puzzle REALLY MESSES with my brain!

Anyhow, I can now rest assure any solver I design will correctly act on offered edges.
I have now removed the sub-path and island pairing.

* Now I need to wrap my head around how to use my islands to get me a solution?
* What tools do I have so far?
* I have to_path to search any position and get back a path and is_loop flag.

```cpp
using path_descriptor_t = std::tuple<vecs_t,bool>; // path + is_loop
std::optional<path_descriptor_t> to_path(vec_t at,options_grid_t const& options_grid) {
    // ...

```

* This should serve as a prune-tool when I guess repairs?
* An island-repair most NOT result in an internal loop in the island
* Now a loop through sub-paths with a length that does not consume all path (non blocking) tiles.
* I have propagate the whole grid form a repaired position.

```cpp
bool propagate(vec_t pos,options_grid_t& options_grid,seen_repair_t& seen) {
    if (false) std::print("\npropagate {} seen:{}",pos,seen.size());
    bool result{false};
    size_t R = options_grid.size();
    size_t C = (R>0)?options_grid[0].size():0;
    // ...

```
* Where I still have my DEBUG seen_repair_t that I am not sure if I need?

  * It turned out to do very little (to nothing) of pruning?

Running this by Claude gave me som valuable insights.

* I can design a repair-picker that consumes one island at a time.
*  It should also pick off those with few options first.

  * The rational is that few options gains higher chance of correct guess.
  * In this way we keep the branching as low as we can early.
  * The hope is that low-branching-factor guesses will kill-of many-options cell though constraint propagation.

* I need to prune off invalid guesses early.

  * It is invalid if it propagates to cells with no options.
  * The puzzle constraints does not allow additional blank (blocking) cells.
  * It is invalid if it creates a to short loop
  * The loop must consume all non-blocking tiles.

* We are done when we detect a loop that consumes all non-blocking tiles.

* We can get 'backtracking' by doing recursion of a copy.

  * Then if a recursion fails we just try a new repair on a new copy.
  * That is, we never mutate 'current' grid.

* I should not need 'seen' if I design the search to always move towards 'better'.

  * It seems Claude suggests I can design the search to always move towards better solutions?
  * Then 'seen' is not needed to prune (we prune early on invalid repairs instead)

I suddenly realized that I can detect a propagation that leads to a cell becoming 'blank'!

* If this happen we can make propagate fail with false!
* Signal that the repair could not work!

I ran this by Claude and I STILL don't get this problem!

* I should make propagate return false on CONTRADICTION (invalid result)!

  * I now for some reason return false also for a valid but unchanged grid!

* I am still stuck on propagating only on singletons!

  * But I should make it able to propagate any change!
  * And be able to reduce options also on impact of multiple neighbor options!
  * I DID do that for the initial grid (like the corners)!
  * Where did that code go?

The code that could reduce options for a cell was forgotten in the 'init from model' code!

```cpp
using edge_candidates_t = std::tuple<edges_t,edges_t>; // possible,available
edge_candidates_t to_candidate_edges(vec_t pos,Model const& model) {
    edges_t possible{};
    edges_t available{};
    auto const R = model.size();
    auto const C = (model.size()>0)?model[0].size():0; 
    auto [r,c] = pos;

    if (model[r][c] == '#') return {};

    for (auto [dr,dc] : DP) {
        auto nr = r+dr;
        auto nc = c+dc;

        if (nr<0) continue;
        if (nc<0) continue;
        if (nr>=R) continue;
        if (nc>=C) continue;
        char neighbor = model[nr][nc];

        // auto edge = EDGE_AT[{nr,nc}]; WRONG
        auto edge = EDGE_IN_DIR[{dr,dc}];
        switch (neighbor) {
            case '#': continue;
            case '.': 
                possible.insert(EDGE_IN_DIR[{dr,dc}]);
            break;
            default:
                // std::print("\n{}-{} {}->{}",edge,ADJACENT_TO[edge],neighbor,EDGES_OF[neighbor]);
                if (EDGES_OF[neighbor].contains(ADJACENT_TO[edge])) {
                    available.insert(edge);
                }
            break;
            // ...
        }

    }
    edge_candidates_t result{possible,available};
    if (false) std::print("\nto_candidate_edges: {}",result);
    return result;
}

shapes_t to_possible_shapes(edge_candidates_t const& edge_candidates) {
    shapes_t result{};
    auto const& [possible,available] = edge_candidates;

    for (auto shape : SHAPES) {
        auto const& shape_edges = EDGES_OF.at(shape);
        bool connects_all_available = std::ranges::includes(shape_edges,available);
        bool fits_union = std::ranges::all_of(
                shape_edges
            ,[&possible,&available](Edge edge){
                return possible.contains(edge) or available.contains(edge);
            }
        );
        if (connects_all_available and fits_union) {
            result.insert(shape);
        }
    }
    if (false) std::print("\nto_possible_shapes:{}",result);
    return result;
}

shapes_t to_possible_shapes(vec_t pos,Model const& model) {
    auto [r,c] = pos;
    auto shape = model[r][c];
    if (shape == '#') return {};
    if (shape != '.') return {shape};
    return to_possible_shapes(to_candidate_edges({r,c},model));
}

// Turn model to options grid (the problem solve domain)
options_grid_t to_options_grid(Model const& model) {
    options_grid_t options_grid{};
    size_t R = model.size();
    size_t C = (R>0)?model[0].size():0;
    for (size_t r=0;r<R;++r) {
        options_grid.push_back({});
        for (size_t c=0;c<C;++c) {
            auto candidates = to_possible_shapes(vec_t{r,c},model);
            options_grid.back().push_back(candidates);
        }
    }
    return options_grid;
}
```

So how do I refactor this so I can apply it also in the actual propagation?

* First - it operates on the original model (NOT our options grid).
* It also seems to work FROM neighbors TO a cell (Not propagate FROM a cell TO its neighbors)?

DARN! Nothing I do to solve this turns out to FIT TOGETHER?!!

Claude now tells me I was in fact right all along.

* It seems I CAN use my old code (but refactored)
* My old code asks 'what edges opens to me' and what options connects with those edges?
* Claude informs me a shape 'fits' if any of the neighbor options provide required edges.

  * And I actually HAVE that code!
  * It is 'hidden' in the to_possible_shapes function

```cpp
        bool connects_all_available = std::ranges::includes(shape_edges,available);
        bool fits_union = std::ranges::all_of(
                shape_edges
            ,[&possible,&available](Edge edge){
                return possible.contains(edge) or available.contains(edge);
            }
        );
        if (connects_all_available and fits_union) {
            result.insert(shape);
        }

```

BUT - My brain still FAILS to grasp the core insight?!

* Do I constrain a cell based on its neighbors?
* Or do I constrain neighbors based on a cell?

It seems I have done one or the other in different locations in the code?

Claude confirms I do both and call it 'pull' vs 'push'.

* My old code does 'pull' (reduce 'me' based on my neighbors)
* My propagate functions does 'push' (reduce neighbors based on 'me')

Claude advice me to only do 'pull' (as my init code to_candidate_edges and to_possible_shapes does).

* So I need to change my propagate to do pull (reduce 'me')
* And then queue neighbors to have them 'adapt' to my change.

GOSH!

## 20261230

I now have yet another approach to this puzzle!

* Look at the undetermined tiles!
* Look at how they are interdependent.

```text
P2Test_efficiency
to_options_grid elapsed:12229167ns
total inner loop count:4
0:598
1:10282
2:2576
3:4400
6:1744
(1, {1: 1107, 2: 501, 3: 379, 4: 204, 5: 108, 6: 87, 7: 66, 8: 43, 9: 16, 10: 18, 11: 24, 12: 9, 13: 5, 15: 1, 16: 4, 18: 3, 24: 1})
(2, {-8: 1, -7: 1, -6: 9, -5: 19, -4: 57, -3: 148, -2: 276, -1: 917, 1: 323, 2: 35, 3: 4})
(3, {-13: 1, -12: 3, -11: 2, -10: 3, -9: 5, -8: 20, -7: 19, -6: 39, -5: 75, -4: 115, -3: 187, -2: 489, -1: 486, 1: 242, 2: 318})
(6, {-9: 1, -6: 1, -5: 2, -4: 20, -3: 65, -2: 499, -1: 995})
seen:4245 acc:6849 elapsed:12542625ns
```

Oh NO! My code is broken?

* I used to get a much more collapsed initial options grid?
* We have only seen 4245 when we should have seen at least ALL singletons?

DARN!

```cpp
    for (auto const& singleton : singletons) {
        std::print(" ! ");
        result = result or propagate(singleton,options_grid,seen);
    }
```

See it?

* The compiler optimizes this code so that if result is true there is NO NEED to call propagate!!

*SIGH* - I still loos my C++ matrix vision again and again!

If I do 'or equals' operator I will get propagate called for all iterations.

```cpp
    for (auto const& singleton : singletons) {
        result |= propagate(singleton,options_grid,seen);
    }
```

I don't fully understand why the second one does not short-cut the call to propagate when result is true? 

* AHA! operator '|=' is bitwise in-place or-ing!
* And it is NOT the same as boolean '||' or-ing.
* Also - C++ REQUIRES the expression to be short-circuited!

I think the wise thing to do is to make result update and call separate (to avoid confusion)

```cpp
bool propagate(options_grid_t& options_grid,debug_seen_t& seen) {
    // Propagate singletons
    bool result{false};
    auto singletons = pos_with_options_count(1,options_grid);
    for (auto const& singleton : singletons) {
        bool did_propagate = propagate(singleton,options_grid,seen);
        result = result or did_propagate;
    }
    return result;
}
```

So now we are back with quite a few remaining tiles to repair.

```text
P2Test_efficiency
to_options_grid elapsed:11990583ns
total inner loop count:68932
0:598
1:17093
2:1368
3:466
6:75
(1, {1: 56, 2: 164, 3: 93, 4: 550, 5: 60, 6: 107, 7: 49, 8: 75, 9: 47, 10: 17, 11: 27, 12: 27, 13: 19, 14: 5, 15: 20, 16: 8, 17: 10, 18: 3, 19: 14, 20: 2, 21: 4, 23: 9, 26: 2})
(2, {-17: 1, -16: 2, -15: 5, -14: 12, -13: 5, -12: 3, -11: 16, -10: 24, -9: 22, -8: 71, -7: 19, -6: 35, -5: 65, -4: 548, -3: 49, -2: 168, -1: 98, 1: 37, 2: 5, 3: 3})
(3, {-12: 6, -10: 6, -8: 29, -6: 55, -4: 162, -2: 444, 2: 21})
(6, {-3: 8, -2: 68, -1: 272})
seen:18865 acc:24813 elapsed:18549291ns
```

Just a quick check - Does my solution work now?

Well, It actually now finds a solution for the example!

```cpp
    for (auto candidate : options_grid[r][c]) {
        std::print("\n{} -> {} ?",picked_pos,candidate);
        auto semi_repaired = options_grid; // Copy
        semi_repaired[r][c] = {candidate};
        if (!propagate(picked_pos,semi_repaired,seen)) continue;
        if (find_loop(L,semi_repaired,seen)) {
            std::print(" END!");
            print(to_model(semi_repaired));
            return semi_repaired;
        }
    }
```

```text
find_loop:34 END!
F-7#F7
L7|FJ|
FJLJFJ
L7F7L7
FJ|L7|
L-J#LJ
```

BUT it fails to propagate up the call stack?

```text
find_loop:34 END!
F-7#F7
L7|FJ|
FJLJFJ
L7F7L7
FJ|L7|
L-J#LJ
R:6 x C:6 END!
F-7#F7
L7|FJ|
FJLJFJ
L..7L7
F..L7|
L-J#LJ
R:6 x C:6 END!
F-7#F7
L7....
FJ.JF.
L..7..
F.....
L-J#LJ
R:6 x C:6
to_print_time:310574
```

Where do I backtrack on the actual solved grid?

DARN! I forgot that I recurse on a COPY.

* So I need to return the actual solution, not the one I passed down!

```cpp
    for (auto candidate : options_grid[r][c]) {
        std::print("\n{} -> {} ?",picked_pos,candidate);
        auto semi_repaired = options_grid; // Copy
        semi_repaired[r][c] = {candidate};
        if (!propagate(picked_pos,semi_repaired,seen)) continue;
        if (auto maybe_grid = find_loop(L,semi_repaired,seen)) {
            std::print(" END!");
            print(to_model(*maybe_grid));
            return maybe_grid;
        }
    }
```

So now we are BACK at the problem of NOT pruning on seen guesses.

* It now SOLVES both examples ok.
* But it fails to get anywhere on the real input as it keeps trying the same repair over and over.

OK, so NO - I fail to make pruning on seen repairs mak any difference?

* We still have to explore the same guess in new contexts!
* So pruning only on pos,shape only shortens a single dfs down the permutations.
* Once we hit a dead end we backtrack, make a new guess and down we go again.

```cpp
    // ...
    for (auto candidate : options_grid[r][c]) {
        std::print("\n{} -> {} ?",picked_pos,candidate);
        auto semi_repaired = options_grid; // Copy
        semi_repaired[r][c] = {candidate};

        repair_t repair{picked_pos,candidate};
        if (seen.contains(repair)) continue;
        ++seen[repair];
        
        if (!propagate(picked_pos,semi_repaired,seen)) {
            // backtrack
            seen.erase(repair);
            continue;
        }

        if (auto maybe_grid = find_loop(L,semi_repaired,seen)) {
            std::print(" END!");
            print(to_model(*maybe_grid));
            --call_depth;
            return maybe_grid;
        }
        else {
            // backtrack
            seen.erase(repair);
        }
    }
    // ...
```

I added some debugging to see what is going on

```cpp
static size_t call_depth{};
std::optional<options_grid_t> find_loop(size_t L,options_grid_t options_grid,seen_repair_t& seen) {

    ++call_depth;
    std::print("\nfind_loop:{} {}",call_depth,seen.size());

    // --call_depth on every return below...
```

And it becomes clear we are unable to prune enough.

```text
...
find_loop:402 401
(138, 25) -> - ?
find_loop:403 402
(138, 36) -> L ?
find_loop:404 403
(138, 71) -> - ?
find_loop:405 404
(138, 111) -> L ?
find_loop:406 405
(138, 111) -> | ?
find_loop:406 405
(138, 71) -> 7 ?
find_loop:405 404
(138, 111) -> L ?
find_loop:406 405
(138, 111) -> | ?
find_loop:406 405
(138, 36) -> | ?
find_loop:404 403
(138, 71) -> - ?
find_loop:405 404
(138, 111) -> L ?
find_loop:406 405
(138, 111) -> | ?
find_loop:406 405
(138, 71) -> 7 ?
find_loop:405 404
(138, 111) -> L ?
find_loop:406 405
(138, 111) -> | ?
...
```

* I also don't like how clumsy and cumbersome this design becomes!

  * I have to identify backtracking at several locations.

* My debugging is also cumbersome with having to track the call depth separately.

No, I now want to explore the idea I actually had!

```text
P2Test_efficiency
to_options_grid elapsed:11990583ns
total inner loop count:68932
0:598
1:17093
2:1368
3:466
6:75
(1, {1: 56, 2: 164, 3: 93, 4: 550, 5: 60, 6: 107, 7: 49, 8: 75, 9: 47, 10: 17, 11: 27, 12: 27, 13: 19, 14: 5, 15: 20, 16: 8, 17: 10, 18: 3, 19: 14, 20: 2, 21: 4, 23: 9, 26: 2})
(2, {-17: 1, -16: 2, -15: 5, -14: 12, -13: 5, -12: 3, -11: 16, -10: 24, -9: 22, -8: 71, -7: 19, -6: 35, -5: 65, -4: 548, -3: 49, -2: 168, -1: 98, 1: 37, 2: 5, 3: 3})
(3, {-12: 6, -10: 6, -8: 29, -6: 55, -4: 162, -2: 444, 2: 21})
(6, {-3: 8, -2: 68, -1: 272})
seen:18865 acc:24813 elapsed:18549291ns
```

* We should have 17093 already connected into N disjoint paths!
* And we have at most 2x1368 + 3x466 + 6x76 picks to connect them. 
* Only, many, many of them just lead to nowhere!

How can we leverage this?

First I wonder if we can discover two facts.

* How many breaks are there to the already connected?
* And how large are the islands of unconnected tiles?

I started on a to_path function but this was not so easy as I imagined?

* I want to 'walk' in both directions.
* So ite seems I want an lhs and rhs that sets off along the path backwards and forwards?
* The 'backward' inserts to the path in the front.
* The 'forward' inserts to the path at the end.
* I shall exhaust both backward and forward.
* And it shall detect backward and forward joining (found a loop).

So I imagine I want to return the path plus a flag telling if it was a loop or not?

* I suppose a loop can also be detected with *begin() == *rbegin()?
* But maybe it is more convenient to have the flag served ready to consume by the caller? 

I came up with this to_path (GOD how fiddly this puzzle is!)

```cpp
std::optional<std::tuple<vecs_t,bool>> to_path(vec_t at,options_grid_t const& options_grid) {

    std::deque<vec_t> q{}; // build path in both directions

    auto [r,c] = at;
    auto const& option = options_grid[r][c];

    if (option.size() != 1) return std::nullopt; // not even a start

    auto shape = *option.begin();
    auto edges = EDGES_OF[shape];

    using walker_t = std::tuple<vec_t,Edge>;

    // Helper - walks from entry_edge to 'other end' of shape at pos
    auto to_next = [&options_grid](walker_t current) -> std::optional<walker_t> {
        auto [at,entry_edge] = current;
        auto [r,c] = at;
        auto const& options = options_grid[r][c];

        if (options.size()!=1) return std::nullopt; // end of determined

        auto shape = *options.begin();
        auto shape_edges = EDGES_OF[shape];
        auto iter = std::ranges::find(shape_edges,entry_edge);
        if (iter == shape_edges.end()) return std::nullopt; // dead end
        // 'Other' end
        auto exit_edge = (iter == shape_edges.begin())?*std::next(iter):*shape_edges.begin();
        auto [dr,dc] = DIR_OF_EDGE[exit_edge];
        auto next_edge = ADJACENT_TO[exit_edge];
        auto nr = r+dr;
        auto nc = c+dc;        
        return std::make_tuple(vec_t{nr,nc},next_edge);
    }; // to_next

    walker_t lhs_walker{at,*edges.begin()};
    walker_t rhs_walker{at,*edges.rbegin()};

    q.push_back(at);
    do  {
        auto maybe_next_lhs = to_next(lhs_walker);
        auto maybe_next_rhs = to_next(rhs_walker);

        if (!maybe_next_lhs and !maybe_next_rhs) break; // exhausted

        if (maybe_next_lhs) {
            lhs_walker = *maybe_next_lhs;
            q.push_front(std::get<0>(lhs_walker));
        }
        if (maybe_next_rhs) {
            rhs_walker = *maybe_next_rhs;
            q.push_back(std::get<0>(rhs_walker));
        }
    } while ((std::get<0>(lhs_walker) != std::get<0>(rhs_walker)));

    // assemble result
    if (q.size()==1) return std::nullopt; // single tile = no path
    vecs_t path{q.begin(),q.end()};
    bool is_loop = path[0] == path.back();
    return std::make_tuple(path,is_loop);

} // to_path

```

ANd it WORKED on first try!!

```cpp
    bool P2Test_to_path() {
        P1Test tf{};
        tf.setup();
        std::print("\nP2Test_to_path");
        auto test = [&tf](uint ix,size_t expected) -> bool {
            print(tf.repaired[ix]);
            auto solved = to_options_grid(tf.repaired[ix]);
            auto maybe_path = to_path({0,0},solved);
            if (!maybe_path) return false;
            auto [path,is_loop] = *maybe_path;
            std::print("\n{} {}",is_loop,path);
            return (path.size() == expected);
        };
        
        if (not test(2,8)) return false;
        if (not test(3,34)) return false;
        if (not test(4,98)) return false;

        return true;

    } // P2Test_to_path
```

* Holy moses!

I adjusted it though to NOT include the same pos at start and end for loops.

```cpp
std::optional<std::tuple<vecs_t,bool>> to_path(vec_t at,options_grid_t const& options_grid) {

    // ... magic ...

    bool is_loop{};
    if (q.front() == q.back()) {
        is_loop = true;
        q.pop_back();
    }
    vecs_t path{q.begin(),q.end()};
    return std::make_tuple(path,is_loop);
} // to_path

```

I ran this by Claude and it thought I had a bug.

* It says I check unconnected tile to late.
* That is, I check if the entry edge exists.
* But the thing is if it is a singleton it MUST connect?

  * Otherwise we have allowed an invalid repair?!

NO - I have done my classic 'mirror' error!

* I started the design so the q contains 'already walked' positions.
* So when I start I have already walked start.
* Thus to_next must walk ADJACENT tile (if possible)

  * And adjacent tile may be undetermined and to_next shall them nullopt.

```cpp
    // Helper - walks adjacent shape is possible
    auto to_next = [&options_grid](walker_t current) -> std::optional<walker_t> {
        auto [at,exit_edge] = current;
        auto [r,c] = at;
        auto [dr,dc] = DIR_OF_EDGE[exit_edge];
        auto entry_edge = ADJACENT_TO[exit_edge];
        auto nr = r+dr;
        auto nc = c+dc;        
        auto const& options = options_grid[nr][nc];

        if (options.size()!=1) return std::nullopt; // can't walk into undetermined

        auto shape = *options.begin();
        auto shape_edges = EDGES_OF[shape];
        auto iter = std::ranges::find(shape_edges,entry_edge);
        if (iter == shape_edges.end()) std::runtime_error(
            std::format(
                 "to_path::to_next ERROR - detected constraint violation (unconnected singleton at {}:{})"
                ,vec_t{nr,nc}
                ,shape)
        );
        // 'Other' end
        auto next_exit_edge = (iter == shape_edges.begin())?*std::next(iter):*shape_edges.begin();
        return std::make_tuple(vec_t{nr,nc},next_exit_edge);
    }; // to_next

```

Now I am equipped to partition an options-grid by 'milking' it for paths.

```cpp
    bool P2Test_to_partitioned(Model const& model) {
        P1Test tf{};
        tf.setup();
        std::print("\nP2Test_to_partitioned");

        {
            // test path partitions
            seen_repair_t seen{};
            auto options_grid = to_propagated(tf.model[0],seen);
            print(to_model(options_grid));
            size_t R = options_grid.size();
            size_t C = (R>0)?options_grid[0].size():0;
            auto determined = pos_with_options_count(1,options_grid);
            std::set<vec_t> unvisited{determined.begin(),determined.end()};
            std::set<path_descriptor_t> partitions{};
            while (unvisited.size()>0) {
                auto picked = *unvisited.begin();
                if (auto maybe_path = to_path(picked,options_grid)) {
                    auto [path,is_loop] = *maybe_path;
                    partitions.insert(*maybe_path);
                    for (auto pos : path) {
                        unvisited.erase(pos);
                    }
                }
                else {
                    std::print("\nERROR: All should be consumed");
                    break;
                }
            }
            std::print("\npartitions:{}",partitions.size());


        }
        return true;
    }

```

The log seems promising.

```text
P2Test_to_partitioned
to_options_grid elapsed:24958ns
F-7#F7
L.....
F..JF.
L..7..
F.....
L-J#LJ
R:6 x C:6
ERROR: All should be consumed
partitions:3
```

* So it seems I would like to allow for single element paths?

```cpp
// to_path

    // ...

    // assemble result
    bool is_loop = (q.size() > 1) and ((q.front() == q.back())); 
    if  (is_loop) q.pop_back();
    vecs_t path{q.begin(),q.end()};
    return std::make_tuple(path,is_loop);

} // to_path

```

Now I get a full partion (including single element paths)

```text
P2Test_to_partitioned
to_options_grid elapsed:54208ns
F-7#F7
L.....
F..JF.
L..7..
F.....
L-J#LJ
R:6 x C:6
partitions:8
```

I now extended the test to apply it to input model.

* So I ran it on the real input!

Great news!

```text
...
R:140 x C:140
partitions:816
model sub paths:816
```

There are 'only' 816 sub paths!!

## 20261229

So I have now slept on it and I have some thoughts.

* What are the distribution of undetermined tiles?

  * That is, how many not fully determined tiles are there?
  * How many have two, three etc., options left to explore?

* Can I somehow determine how inter-dependant the undetermined tiles are?

  * That is, given a guess, how many more tiles gets determined?
  * Can I leverage such knowledge?

So I added code to inspect the options distribution on my real input.

```cpp
        // part 2
        auto options_grid = to_propagated(broken);
        size_t R = options_grid.size();
        size_t C = (R>0)?options_grid[0].size():0;
        // Inspect what we have to deal with?
        std::map<size_t,size_t> histogram{};
        for (uint r=0;r<R;++r) {
            auto const& row = options_grid[r];
            for (uint c=0;c<C;++c) {
                auto const& option = row[c];
                ++histogram[option.size()];
            }
        }
        std::print("\n{}",histogram);
```

```text
{0: 598, 1: 17093, 2: 1368, 3: 466, 6: 75}
```

* So we have 1368 tiles with two remaining options.
* And 466 with three remaining options.
* And 'only' 75 that is fully undetermined.

So how many brute force permutations of these do we have?

* WOW! 2^1368 * 3^466 * 6^75 permutations = HUGE!

But still, each guess we make actually also reduces this space?

* That is, we expect a tile we fixate will also fixate other tiles!
* So one approach could be to design a search based on guess constraint propagation?

  * Fixate one of the 2 option tiles.
  * Propagate this guess.
  * Now repeat on the new options-grid?

But before we do this, can I investigate what happens with the options distribution for some guesses?

OK, So I designed some code to investigate.

* I wanted to go through and try to fix each two-option tile one at a time.
* Then see how the histogram of options count change.

```cpp
        // part 2
        auto options_grid = to_propagated(broken);
        // Inspect what we have to deal with?
        using histogram_t = std::map<size_t,std::vector<vec_t>>;
        auto to_histogram = [](options_grid_t const& options_grid) -> histogram_t {
            size_t R = options_grid.size();
            size_t C = (R>0)?options_grid[0].size():0;
            histogram_t histogram{};
            for (uint r=0;r<R;++r) {
                auto const& row = options_grid[r];
                for (uint c=0;c<C;++c) {
                    auto const& option = row[c];
                    histogram[option.size()].push_back(vec_t{r,c});
                }
            }
            return histogram;
        };
        auto base_line = to_histogram(options_grid);
        for (auto const& entry : base_line) {
            std::print("\n{}:{}",entry.first,entry.second.size());
        }
        // Investigate how interdependent the tiles are?
        std::vector<histogram_t> histograms{};
        for (auto pos : base_line[2]) {
            auto [r,c] = pos;
            auto const& options = options_grid[r][c];
            auto propagated = with_repair(pos,*options.begin(),options_grid);
            histograms.push_back(to_histogram(propagated));
        }
        std::map<size_t,std::vector<int64_t>> diffs{};
        for (auto const& histogram : histograms) {
            for (auto const& entry : histogram) {
                int64_t diff = (entry.second.size() - base_line[entry.first].size());
                diffs[entry.first].push_back(diff);
            }
        }
        for (auto const& diff : diffs) {
            std::print("\n{}",diff);
        }
```

* This manages to compute on the example.

  ```text
  (0, [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0])
  (1, [7, 3, 23, 3, 7, 7, 12, 3, 3, 12, 3, 1, 5, 5, 5, 5, 2, 2, 5, 1, 3, 8, 3, 3])
  (2, [-5, -1, -18, -1, -5, -5, -8, -2, -2, -8, -2, 0, -3, -3, -3, -3, 0, 0, -3, 0, -2, -5, -2, -2])
  (3, [-2, -2, -4, -2, -2, -2, -4, 0, 0, -4, 0, 0, -2, -2, -2, -2, -2, -2, -2, 0, 0, -2, 0, 0])
  (6, [0, 0, -1, 0, 0, 0, 0, -1, -1, 0, -1, -1, 0, 0, 0, 0, 0, 0, 0, -1, -1, -1, -1, -1])
  ```

  * The singletons go up between 1 and 23 (large spread!)
  * two-options tiles go down 0 to 18 (again a large spread!)
  * three options go down 0 to 4
  * The all undetermined is hardly affected
  * Good news is that they all reduce to option count 3 or lower (no count 5 or 4 created)

BUT - this fails to compute on the large input!

* I realize my to_propagate takes just TOO LONG TIME to run even once over a changed changed tile!

So lets back off again and see what we can tweak to get to a better ground?

* I should profile my solution to see where I spend my time.

  * Do I consume to much memory?
  * Do I spend to much time?

* I want to gain some knowledge on the general structure of this kind of solution.

  * Can I compare it with solving a Sudoku?
  * Can I compare it with solving a jig-saw puzzle (with limited set of 6 pieces)? 


Claude advices me to first turn on optimizations so I start with a best baseline.

* I made my run-script do a raw compile (no cmake)

  ```sh
  clang++ -std=c++23 -O2 -g src/day_9.cpp -o build/day_9 && ./build/day_9 "$@"
  ```

Both Claude and chatGPT then advice me to use macOS Time Profiler.

* GOD!! Sooo complicated, convoluted and CONFUSING?!!

![alt text](image.png)

I do NOT like this?!!

* My app takes 8s to run (part 1)
* But I see only 4s?
* And what is the stack trace listing in single ms about?
* And why is the percentage not summed on top (distributed on sub-entries)?

OK, AGAIN I was disappointed with what is available and how valuable the out-if-the-box information would be?

* I can't trust AI to show me a good choice?

  * I have to question and try to google for an understanding of what others use and why?

* Apple Time Profiler as just super confusing and cumbersome to use.

  * It generates a fle (if I manage to call it correctly)
  * I can't run twi without deleting previous output?
  * I open the log-file with the Time Profiler (unclear as it seems to identify the log and open correct app)?
  * I am presented with a cluttered GUI with conflicting info?
  * WHERE IS THE INFO I WANT TO SEE?
  * Confusing what looks like a time-line but only 4s (when my app executed in 8s)?
  * Confusing tree listing of what looks like a stack trace?
  * But the times shown are in single ms?
  * The percentage 100% (top entry) is tied to a time of 7ms?
  * What does this even mean?

OK, so I am better off just timing my code in code so to speak.

Am I doing too much work somewhere?

```cpp
    bool P2Test_efficiency(Model const& model) {
        P1Test tf{};
        tf.setup();
        std::print("\nP2Test_efficiency");
        // Why does to_propagated takes so long?
        auto timer = start_timer();
        auto options_grid = to_propagated(model);
        std::print("\nelapsed:{}",timer.since_started());
        return true;
    }
```

To propagate all singletons (part 1) takes almost 8 s!

```text
elapsed:7698919583ns
```

I wonder how many tiles I end up examine (see)?

```cpp
using seen_t = std::map<vec_t,size_t>; // pos -> seen count
options_grid_t to_propagated(vec_t pos,options_grid_t options_grid,seen_t& seen) {
    size_t R = options_grid.size();
    size_t C = (R>0)?options_grid[0].size():0;

    // Propagate pos
    std::queue<vec_t> q{};
    q.push(pos);
    while (q.size() > 0) {
        // BFS (FIFO queue)
        auto current = q.front();
        q.pop();

        // investigate / track
        ++seen[current];

        // ...

```

And I updated the test logging.

```cpp
        // Inspect what we have to deal with?
        using histogram_t = std::map<size_t,std::vector<vec_t>>;
        auto to_histogram = [](options_grid_t const& options_grid) -> histogram_t {
            size_t R = options_grid.size();
            size_t C = (R>0)?options_grid[0].size():0;
            histogram_t histogram{};
            for (uint r=0;r<R;++r) {
                auto const& row = options_grid[r];
                for (uint c=0;c<C;++c) {
                    auto const& option = row[c];
                    histogram[option.size()].push_back(vec_t{r,c});
                }
            }
            return histogram;
        };
        auto base_line = to_histogram(options_grid);
        for (auto const& entry : base_line) {
            std::print("\n{}:{}",entry.first,entry.second.size());
        }

        auto acc_seen = std::accumulate(
            seen.begin()
            ,seen.end()
            ,size_t{}
            ,[](auto acc, auto const& entry){
                acc += entry.second;
                return acc;
            }

        );
        std::print("\nseen:{} acc:{} elapsed:{}",seen.size(),acc_seen,elapsed);
```

And I can now see I visit quite some tiles!

```text
0:598
1:17093
2:1368
3:466
6:75
seen:17093 acc:17233 elapsed:7549316625ns
```

* One key insight is that we have MANY singletons!
* And both the net seen and the accumulated seen (revisit count included) are roughly the same
* So we don't revisit more than we need it seems?

  * Should I worry we even revisit at all?
  * 233-93 = 140
  * Suspicious it is the same number as the grid side?!
  * Is there an off-by-one check somewhere?

Anyhow, visiting 17093 tiles should be done quickly, should it not?

* So where is the additional processing happening?

How does the initial options-grid take to create?

```cpp
options_grid_t to_options_grid(Model const& model) {
    options_grid_t options_grid{};
    size_t R = model.size();
    size_t C = (R>0)?model[0].size():0;
    auto timer = start_timer();
    for (size_t r=0;r<R;++r) {
        options_grid.push_back({});
        for (size_t c=0;c<C;++c) {
            auto candidates = to_possible_shapes(vec_t{r,c},model);
            options_grid.back().push_back(candidates);
        }
    }
    std::print("\nto_options_grid elapsed:{}",timer.since_started());
    return options_grid;
}
```

No, that goes quickly (0,011 232 000 s)

```text
P2Test_efficiency
to_options_grid elapsed:11232000ns
0:598
1:17093
2:1368
3:466
6:75
seen:17093 acc:17233 elapsed:7446660375ns
```

So where do we spend all the time?!!

* I added a static counter to update in the inner loop for all propagations accumulated.

```cpp
static size_t loop_count{};
options_grid_t to_propagated(vec_t pos,options_grid_t options_grid,seen_t& seen) {
  // ...

    while (q.size() > 0) {

        // ...

        for (auto [dr,dc] : DP) {

            ++loop_count;
            // ...

```

But this count is also reasonable?

```text
P2Test_efficiency
to_options_grid elapsed:11145375ns
total inner loop count:68932
0:598
1:17093
2:1368
3:466
6:75
seen:17093 acc:17233 elapsed:7485803791ns
```

Can Claude or chatGPT spot where I spend so much time?

* So Claude suggests it is me copying the options-grid for each call!
* I need to call 17093 times, each time copying the 140x140 options grid.

  * That makes 17093 * 19600 = around 335 million cells!
  * 8 s / 335 million gives around 23 ns per cell.

So I need to go back to what I had for part 1 (mutate in place)

* At least I seem to remember that was what I did initially?

So I made all low-level propagate into void returning mutate-in-place functions.

```cpp
void propagate(vec_t pos,options_grid_t& options_grid,seen_t& seen) {
  // ...

void propagate(options_grid_t& options_grid,seen_t& seen) {
    // Propagate singletons
    auto singletons = pos_with_options_count(1,options_grid);
    for (auto const& singleton : singletons) {
        propagate(singleton,options_grid,seen);
    }
}

```

And BOY did this make a difference!!

* I now feel STUPID!!
* But I upgrade my C++ code 'Matrix view'!

```text
P2Test_efficiency
to_options_grid elapsed:11759958ns
total inner loop count:68932
0:598
1:17093
2:1368
3:466
6:75
seen:17093 acc:17233 elapsed:19282666ns
```

* This is 019 282 666 ns (19 ms).

Now I can do the investigation I initiated earlier today.

I modified it to log the frequency of changes.

```cpp
        std::vector<histogram_t> histograms{};
        for (auto pos : base_line[2]) {
            auto [r,c] = pos;
            auto const& options = options_grid[r][c];
            auto propagated = with_repair(pos,*options.begin(),options_grid,seen);
            histograms.push_back(to_histogram(propagated));
        }
        std::map<size_t,std::map<int64_t,size_t>> diffs{};
        for (auto& histogram : histograms) {
            for (uint i=0;i<=6;++i) {
                auto positions = histogram[i];
                if (positions.size() == 0 and base_line[i].size() == 0) continue;
                int64_t diff = (positions.size() - base_line[i].size());
                ++diffs[i][diff];
            }
        }
        for (auto const& diff : diffs) {
            std::print("\n{}",diff);
        }

```

And can now get a rough estimate the effect of a single repair of all the twin-options.

```text
solve_for: 140 x 140
to_options_grid elapsed:11331375ns
0:598
1:17093
2:1368
3:466
6:75
(0, {0: 1368})
(1, {1: 56, 2: 164, 3: 93, 4: 550, 5: 60, 6: 107, 7: 49, 8: 75, 9: 47, 10: 17, 11: 27, 12: 27, 13: 19, 14: 5, 15: 20, 16: 8, 17: 10, 18: 3, 19: 14, 20: 2, 21: 4, 23: 9, 26: 2})
(2, {-17: 1, -16: 2, -15: 5, -14: 12, -13: 5, -12: 3, -11: 16, -10: 24, -9: 22, -8: 71, -7: 19, -6: 35, -5: 65, -4: 548, -3: 49, -2: 168, -1: 98, 0: 180, 1: 37, 2: 5, 3: 3})
(3, {-12: 6, -10: 6, -8: 29, -6: 55, -4: 162, -2: 444, 0: 645, 2: 21})
(6, {-3: 8, -2: 68, -1: 272, 0: 1020})
```

OK, I think I get some surplus zeroes from diffs on non existent?

I chat with Claude made me realize how I must use find to detect non-existent entries.

```cpp
        auto count = [](histogram_t const& histogram,size_t size) -> int64_t {
            auto iter = histogram.find(size);
            return (iter != histogram.end())?iter->second.size():0;
        };
        std::map<size_t,std::map<int64_t,size_t>> diffs{};
        for (auto& histogram : histograms) {
            for (uint i=0;i<=6;++i) {
                auto diff = count(histogram,i) - count(base_line,i);
                if (diff!=0) ++diffs[i][diff];
            }
        }
        for (auto const& diff : diffs) {
            std::print("\n{}",diff);
        }

```

* The lambda 'count' now returns 0 without auto-creating an entry in the map (as operator[] does)
* A diff entry is now a mapping from the change to the count of repairs that caused that diff.

```text
0:598
1:17093
2:1368
3:466
6:75
(1, {1: 56, 2: 164, 3: 93, 4: 550, 5: 60, 6: 107, 7: 49, 8: 75, 9: 47, 10: 17, 11: 27, 12: 27, 13: 19, 14: 5, 15: 20, 16: 8, 17: 10, 18: 3, 19: 14, 20: 2, 21: 4, 23: 9, 26: 2})
(2, {-17: 1, -16: 2, -15: 5, -14: 12, -13: 5, -12: 3, -11: 16, -10: 24, -9: 22, -8: 71, -7: 19, -6: 35, -5: 65, -4: 548, -3: 49, -2: 168, -1: 98, 1: 37, 2: 5, 3: 3})
(3, {-12: 6, -10: 6, -8: 29, -6: 55, -4: 162, -2: 444, 2: 21})
(6, {-3: 8, -2: 68, -1: 272})
```

* I do one repair for each twin-options tile (1368 ones)
* So '(6, {-3: 8, -2: 68, -1: 272})' means I reduced by three for 8 repairs, by two for 68 repairs and by one for 272 repairs.

My brain is now MUSH! Time for dinner!

Ok back! Now, am I ready to attempt a real solution?

* I imagine a recursive approach like my abandoned bfs find_path?
* I can actually call my new solution find_path to (or find_loop)?

So I hacked together a recursive find_loop.

```cpp
// Recursive find_loop by searching remaining tiles to repair until fully repaired AND a single loop
bool find_loop(size_t L,options_grid_t options_grid,seen_t& seen) {

    // viable?
    if (!propagate(options_grid,seen)) return false;

    // There?
    if (loop_length(options_grid) == L) {
        return true; // END!
    }

    // Helper
    using pick_t = std::optional<vec_t>;
    auto smallest_pick_above_1 = [](options_grid_t const& options_grid) -> pick_t {
        std::pair<vec_t,size_t> best{{},7};
        size_t R = options_grid.size();
        size_t C = (R>0)?options_grid[0].size():0;
        for (size_t r=0;r<R;++r) {
            for (size_t c=0;c<C;++c) {
                auto const& options = options_grid[r][c];
                if (options.size() == 2) return vec_t{r,c}; // BEST
                if (options.size() > 1) {
                    // Better?
                    if (options.size() < best.second) {
                        best.second = options.size();
                        best.first = vec_t{r,c};
                    }
                }
            }
        }
        if (best.second < 7) return best.first;
        return std::nullopt;
    };

    // Explore?
    auto maybe_pick = smallest_pick_above_1(options_grid);
    if (not maybe_pick) return false; // dead end

    auto [r,c] = *maybe_pick;
    for (auto candidate : options_grid[r][c]) {
        auto semi_repaired = options_grid;
        semi_repaired[r][c] = {candidate};
        if (find_loop(L,semi_repaired,seen)) {
            return true;
        }
    }

    return false;
} // find_loop
```

It uses a loop_length that uses flood fill following singleton path on options_grid.

```cpp
size_t loop_length(options_grid_t const& options_grid) {
    size_t result{};

    size_t R = options_grid.size();
    size_t C = (R>0)?options_grid[0].size():0;

    // Pick a tile and do a flood fill
    std::set<vec_t> visited{};
    using state_t = std::pair<vec_t,Edge>;
    state_t start{{0,0},Edge::RIGHT};
    auto current = start;
    while (true) {
        auto [pos,entry_edge] = current;
        visited.insert(pos);
        auto [r,c] = pos;

        auto const& options = options_grid[r][c];
        if (options.size() != 1) return result; // no path

        auto shape = *options.begin(); // singleton
        auto shape_edges = EDGES_OF[shape];
        auto iter = std::ranges::find(
             shape_edges
            ,entry_edge
        );
        if (iter == shape_edges.end()) return result; // Does not connect

        ++result;

        auto exit_edge = (iter==shape_edges.begin())?*std::next(iter):*shape_edges.begin();
        auto [dr,dc] = DIR_OF_EDGE[exit_edge];
        auto nr = r+dr;
        auto nc = c+dc;

        if (nr<0) return result;
        if (nc<0) return result;
        if (nr>=R) return result;
        if (nc>=C) return result;

        vec_t next_pos{r+dr,c+dc};

        if (visited.contains(next_pos)) return result; // loop

        auto next_edge = ADJACENT_TO[exit_edge];

        current = state_t{next_pos,next_edge};
    }
    return result;
} // loop_length
```

MY GOD IS THIS FIDDLY!!!

OK, I now tried to apply find_loop to my test for the example.

* BUT I NEED TO GET BACK THE GRID!!

HELL - I now officially HATE this puzzle!!

Calm down now... It is my own fault to not keep the eye on the ball?!

* I made find_loop return an optional options_grid_t ok.

So I could define the test.

```cpp
    bool P2Test_solve_test_in() {
        P1Test tf{};
        tf.setup();
        std::print("\nP2Test_solve_test_in");
        debug_seen_t seen{};
        auto options_grid = to_propagated(tf.model[0],seen);
        size_t R = options_grid.size();
        size_t C = (R>0)?options_grid[0].size():0;
        // Find first singleton and shape count (path length)
        size_t path_length{}; 
        for (uint r=0;r<R;++r) {
            auto const& row = options_grid[r];
            for (uint c=0;c<C;++c) {
                auto const& option = row[c];
                if (option.size() > 0) ++ path_length;
            }
        }
        if (auto maybe_grid = find_loop(path_length,options_grid,seen)) {
            auto repaired = to_model(*maybe_grid);
            auto result = to_print_time(repaired);
            print(repaired);
            std::print("\nanswer:{}",result);
            return (result == 2663193);
        }
        return false;
    }
```

But it does NOT find a solution.

* And added some debug prints.

```cpp
std::optional<options_grid_t> find_loop(size_t L,options_grid_t options_grid,debug_seen_t& seen) {
    // ...
    for (auto candidate : options_grid[r][c]) {
        std::print("\n{} -> {} ?",picked_pos,candidate);
        auto semi_repaired = options_grid; // Copy
        semi_repaired[r][c] = {candidate};
        if (find_loop(L,semi_repaired,seen)) {
            std::print(" END!");
            // ...
```

It is now obvious we keep trying the same candidates over and over.

```text
...
(4, 5) -> | ?
(4, 4) -> J ?
(4, 4) -> L ?
(4, 4) -> | ?
(4, 3) -> L ?
(4, 5) -> J ?
(4, 4) -> J ?
(4, 4) -> L ?
(4, 4) -> | ?
(4, 5) -> | ?
(4, 4) -> J ?
(4, 4) -> L ?
(4, 4) -> | ?
TEST:false
```

In fact - I even wonder why it even terminates?

* So I need to track what tiles I have currently repaired?
* And I need to be able to back-track for dead-ends and allow same candidates again (in another context)

## 20261228

So now it is time to refactor my recursion.

* We do not need an actual path to build during recursion!
* The 'pth' will be implicit in the call stack.
* So we can instead pass an argument the represents the level or path length we are exploring.
* Also, we can solve the problem of 'direction' by passing the edge we are entering through.
* In this way we can determine the exit edge of the next shape we add (explore).

OK, we still have a crux to solve.

* What edge to we enter the fist position?
* Assume we pick (0,0) to enter.
* If this is NOT a singleton we have a problem.

  * We do not know what the correct shape for this position is.
  * So we can't pick an entry edge that fits the correct shape.

So I imagine we just have to pick a singleton to start at?

WAIT! We actually KNOW the corners ARE singletons!

* So we can pick (0,0) and RIGHT as the start entry!
* And this is also the path end we are looking for!

I now designed a new find_path.

* And I used constants to talk about start and end position and edges.
* And with a 'remaining' I know I am done when we reach 0 (path length known at start)

```cpp
    const vec_t START_POS{0,0};
    const Edge START_EDGE{Edge::RIGHT};
    const auto END_POS = START_POS;
    const auto END_EDGE = START_EDGE;

    bool find_path(size_t remaining,vec_t pos,Edge entry,options_grid_t& options_grid) {
        // Hard coded end (problem designed to start and end here)
        if (remaining == 0 and pos == END_POS and entry == END_EDGE) {
            return true;
        }
        return false;
    }
```

* Now the first call becomes trivial.

```cpp
        if (find_path(path_length,START_POS,START_EDGE,options_grid)) {
            std::print("\n{}",to_model(options_grid));
            return true;
        }
```

Now I implemented a first try for find_path.

```cpp
    bool find_path(size_t remaining,vec_t pos,Edge entry_edge,options_grid_t& options_grid) {

        std::print("\n{} {}:{}",remaining,pos,entry_edge);

        // There?
        if (remaining == 0) {
             return (pos == END_POS and entry_edge == END_EDGE);
        }

        auto [r,c] = pos;

        // Explore
        auto& candidates = options_grid[r][c]; // mutable ref
        for (auto candidate : candidates) {
            auto candidate_edges = EDGES_OF[candidate];
            auto iter = std::ranges::find(
                 candidate_edges
                ,entry_edge
            );
            if (iter != candidate_edges.end()) {
                // possible
                Edge exit_edge = (iter == candidate_edges.begin())?*std::next(iter):*iter;
                auto [dr,dc] = DIR_OF_EDGE[exit_edge];
                vec_t next_pos{r+dr,c+dc};
                Edge next_entry_edge = ADJACENT_TO[exit_edge];
                if (find_path(remaining-1,next_pos,next_entry_edge,options_grid)) {
                    // Repair with this candidate
                    std::print("\nrepair:{}:{}",next_pos,candidate);
                    return true;
                }
            }            
        }

        return false;
    }

```

* It recognizes end for zero remaining and pos plus entry_edge being hard coded end.
* It iterates over candidate options and first picks those matching the entry_edge.
  * I solved the crux of interfacing with a set by using 'find' and compare with begin().
  * Note I can't use 'candidate_edges.contains(entry_edge)!
  * Because then I would not know how to find the 'other' edge.
  * Getting an iterator to the edge in candidate that IS the entry-edge.
  * Allows me to pick 'the other' as either the one at begin() or the one after begin(),

  ```cpp
    Edge exit_edge = (iter == candidate_edges.begin())?*std::next(iter):*iter;  
  ```

* I made the next-logic rely on the DIR_OF_EDGE helper lookup.

BUT this design does NOT find end?

* I dumped the output to a log.txt abd examined it.
* AHA! We spend a LOT of time going i circles!

```text
34 (0, 0):RIGHT
33 (1, 0):TOP
32 (1, 1):LEFT
31 (1, 2):LEFT
30 (0, 2):BOTTOM
29 (1, 2):TOP
28 (0, 2):BOTTOM
27 (1, 2):TOP
26 (0, 2):BOTTOM
25 (1, 2):TOP
...
```

* So I need to block re-examining the same state.
* I need a seen that recognizes same position and entry_edge.
* And this seen we share with all the recursions (so add as ref-argument)

```cpp
    using state_t = std::tuple<vec_t,Edge>; // pos and entry edge
    using seen_t = std::set<state_t>;
    bool find_path(size_t remaining,state_t state,seen_t& seen,options_grid_t& options_grid) {

        if (seen.contains(state)) return false;
        seen.insert(state);

        auto [pos,entry_edge] = state;
        // ...
```

But now my recursion gives up long before we even explore a full path length candidate?!!

```text
34 (0, 0):RIGHT
33 (1, 0):TOP
32 (1, 1):LEFT
31 (1, 2):LEFT
30 (0, 2):BOTTOM
29 (1, 2):TOP
28 (1, 3):LEFT
27 (2, 3):TOP
26 (1, 3):BOTTOM
28 (2, 2):TOP
27 (2, 3):LEFT
31 (2, 1):TOP
30 (1, 1):BOTTOM
```

WHY IS THIS SO HARD?!!

* What options do we miss to explore?
* I added logging of the options_grid so I can follow the exploration.

```text
FIND: 34:((0, 0), "RIGHT")
[{'F'}, {'-'}, {'7'}, {}, {'F'}, {'7'}]
[{'L'}, {'-', '7'}, {'J', 'L', '|'}, {'7', 'F'}, {'J', 'L'}, {'J', '|'}]
[{'F'}, {'-', '7', 'J'}, {'-', 'F', 'L'}, {'J'}, {'F'}, {'7', 'J'}]
[{'L'}, {'-', '7', 'J'}, {'-', 'F', 'L'}, {'7'}, {'L', '|'}, {'7', 'J', '|'}]
[{'F'}, {'-', 'J'}, {'7', 'F', '|'}, {'J', 'L'}, {'7', 'F', '|'}, {'7', '|'}]
[{'L'}, {'-'}, {'J'}, {}, {'L'}, {'J'}]
34 (0, 0):RIGHT
33 (1, 0):TOP
32 (1, 1):LEFT
31 (1, 2):LEFT
30 (0, 2):BOTTOM
29 (1, 2):TOP
28 (1, 3):LEFT
27 (2, 3):TOP
26 (1, 3):BOTTOM
28 (2, 2):TOP
27 (2, 3):LEFT
31 (2, 1):TOP
30 (1, 1):BOTTOM
TEST:false
BYE!
```

* I can actually read the possible paths directly from the options_grid print.
* Lets check we explore all possible options?
* (1,1):LEFT shall explore  '-' (1,2):LEFT and '7' (2,1):TOP
  * ok
* (1,2):LEFT shall explore 'J' (0,2):BOTTOM
  * ok
* (2,1):TOP shall explore 'J' (2,0):RIGHT
  * NO?

I moved the logging to where we expand on options.

```text
...
31 (2, 1):TOP {'-', '7', 'J'} -> -
31 (2, 1):TOP {'-', '7', 'J'} -> 7
31 (2, 1):TOP {'-', '7', 'J'} -> J possible (1, 1):BOTTOM
...
```

* So it finds 'J' possible ok
* But thinks it connects to  (1, 1):BOTTOM?
* That is WRONG! (2,1):TOP -> J leads to (2,0):RIGHT!

It seems the code choses to exit at the entry edge?

* I added more logging

```cpp
            if (iter != candidate_edges.end()) {
                // possible (candidate contains entry_edge)
                Edge exit_edge = (iter == candidate_edges.begin())?*std::next(iter):*iter;
                std::print(" {}->{}",*iter,exit_edge);

```

* And for some reason we select to go TOP -> TOP?

  ```text
  31 (2, 1):TOP {'-', '7', 'J'} -> -
  31 (2, 1):TOP {'-', '7', 'J'} -> 7
  31 (2, 1):TOP {'-', '7', 'J'} -> J TOP->TOP possible (1, 1):BOTTOM
  ```

  * So we found TOP in 'J' ok (iter != end)
  * Then *iter is TOP ok (entry edge)
  * Now we don't know if iter is begin() or 'the other'?
  * If it is begin we select exit_edge as *std::next(iter).
  * If it is NOT begin() we select *iter.
  * That should be ok?

DARN! I had to show this to Claude top understand what is wrong!

* I iter IS begin I chose std::next(iter) ok.
* But if it is NOT, then I should actually chose begin()!!

I did it AGAIN! I mirror somehow twice and end up with the wrong 'other'!!

Anyhow, I now get a much larger search space explored.

* BUT - still fails to find a single path to end!

Before I debug I think I shall make so 'seen' covers what we have expanded on?

* If I implemented this with a queue I would check and update seen in the expand-part.
* So I should be able to do the same here?
* That is, don't even recurse on seen state?

OK, that had NO EFFECT?

* Kind of makes sense as we only move the check from before we call to the first in call.
* So there is a one-to-one here when we use recursion.

AHA! I consulted Claude and learned something!"

* I use seen also for DEAD ENDS (Not part of solution)
* So my seen actually hides states that we need for the correct path later!

I wonder if we can allow the algorithm to just do brute force (all possible full length paths)?

YES! Now it SUCCEEDS!

OK, now time to apply the repair.

* Now Claude told me I currently have the wrong would-be repair?

```cpp
  if (find_path(remaining-1,{next_pos,next_entry_edge},options_grid)) {
      // Repair with this candidate
      std::print("\nrepair:{}:{}",next_pos,candidate);
      return true;
  }
```

* So lets think about this?

  * I get called with a pos and edge.
  * I try available candidates for this pos and edge.

AHA! Yes, I should do the repair with the candidate that succeeded (part of full path)!

* So the error is I print next_pos instead of pos.
* But for the repair I am still to repair with the candidate ok.

I now realize I only need to repair non-singletons!

```cpp
  if (find_path(remaining-1,{next_pos,next_entry_edge},options_grid)) {
      // Repair with this candidate
      if (candidates.size()>1) {
          std::print("\nrepair:{}:{}",pos,candidate);
          candidates = {candidate};
      }
      return true;
  }
```

I can now see if I get the same result as the example?

```text
...
repair:(1, 2):L
repair:(1, 3):7
repair:(2, 2):F
repair:(3, 2):L
repair:(4, 3):J
repair:(4, 2):F
repair:(4, 1):J
repair:(3, 1):7
repair:(2, 1):J
repair:(1, 1):7
F-7#F7
L7L7..
FJFJF.
L7L7..
FJFJ..
L-J#LJ
```

NO, I still have not repaired tiles?!

```text
F-7#F7
L7|FJ|
FJLJFJ
L7F7L7
FJ|L7|
L-J#LJ
```

* Do I have the path length wrong?

  * No. There are two blocked and 36 total so the path shall be 34 tiles.

So how can I find a path that is 34 tiles that does NOT cover all non-blocked tiles?!

OH! WAIT!

* My algorithm allows crossing its own path!
* That is, I have now nothing to block repair the same tile several times!

OK, so I need some kind of 'seen'.

* But I need a seen that tidies up after itself when it backtracks out of dead ends?

So I added a seen that tracks positions we have visited on the current explored path.

```cpp
    using seen_t = std::set<vec_t>; // avoid crossing our path
    using state_t = std::tuple<vec_t,Edge>; // pos and entry edge
    bool find_path(size_t remaining,state_t state,seen_t& seen,options_grid_t& options_grid) {
      // ...

```

* I had to move the seen check to after the end check!

  * NED is the same as START to we WILL have seen it!

```cpp
        // There?
        if (remaining == 0) {
             return (pos == END_POS and entry_edge == END_EDGE);
        }

        if (seen.contains(pos)) return false;
        seen.insert(pos);
        // ...
```

* Then finally I have to remove the explored position if I backtrack (end of find function)

```cpp
          // ...

        } // explore candidates

        seen.erase(pos); // back track (allow another try)
        return false;
    }

```

And this WORKS on the example!

* At least I DO repair all tiles.

```text
repair:(1, 2):|
repair:(2, 2):L
repair:(1, 3):F
repair:(1, 4):J
repair:(1, 5):|
repair:(2, 5):J
repair:(3, 4):L
repair:(3, 5):7
repair:(4, 5):|
repair:(4, 4):7
repair:(4, 3):L
repair:(3, 2):F
repair:(4, 2):|
repair:(4, 1):J
repair:(3, 1):7
repair:(2, 1):J
repair:(1, 1):7
F-7#F7
L7|FJ|
FJLJFJ
L7F7L7
FJ|L7|
L-J#LJ
```

So next I can calculate the print time to see we are in fact getting the example result!

```cpp
std::string solve_for(int part,Model broken) {
    // ...
    if (part==1) {
        // ...
    }
    else {
        // part 2
        auto options_grid = to_propagated(broken);
        size_t R = options_grid.size();
        size_t C = (R>0)?options_grid[0].size():0;
        // Find first singleton and shape count (path length)
        size_t path_length{}; 
        for (uint r=0;r<R;++r) {
            auto const& row = options_grid[r];
            for (uint c=0;c<C;++c) {
                auto const& option = row[c];
                if (option.size() > 0) ++ path_length;
            }
        }
        state_t start_state{START_POS,START_EDGE};
        std::print("\nFIND: {}:{}",path_length,start_state);
        print(options_grid);
        seen_t seen{};
        if (find_path(path_length,start_state,seen,options_grid)) {
            auto repaired = to_model(options_grid);
            print(repaired);
            auto result = to_print_time(repaired);
            answer = std::to_string(result);
        }

    }

    std::print("\nanswer:{}",answer);
    return answer;
}

```

This WORKS for both examples ok.

* BUT takes WAY TOO LONG on the real input!

This puzzle REALLY goes over my head!!

* When I get proud to have figured out the nitty-gritty...
* I get CLUBBED by yet another aspect of complexity!!

It seems for the real input we have 19002 tiles to arrange into a single path?

```text
19002 (0, 0):RIGHT {'F'} -> F RIGHT->BOTTOM possible (1, 0):TOP
19001 (1, 0):TOP {'L'} -> L TOP->RIGHT possible (1, 1):LEFT
19000 (1, 1):LEFT {'-', 'J'} -> - LEFT->RIGHT possible (1, 2):LEFT
18999 (1, 2):LEFT {'-', 'J', 'L'} -> - LEFT->RIGHT possible (1, 3):LEFT
18998 (1, 3):LEFT {'-', 'L'} -> - LEFT->RIGHT possible (1, 4):LEFT
18997 (1, 4):LEFT {'7'} -> 7 LEFT->BOTTOM possible (2, 4):TOP
18996 (2, 4):TOP {'L'} -> L TOP->RIGHT possible (2, 5):LEFT
18995 (2, 5):LEFT {'J'} -> J LEFT->TOP possible (1, 5):BOTTOM
18994 (1, 5):BOTTOM {'F'} -> F BOTTOM->RIGHT possible (1, 6):LEFT
18993 (1, 6):LEFT {'7'} -> 7 LEFT->BOTTOM possible (2, 6):TOP
...
```

So we STILL needs more ingredients to break this puzzle!

* If I print each millionth call i still don't get past 14 400 remaining!!

```text
...
14403 (43, 102):RIGHT {'L'} -> L
14426 (43, 103):LEFT {'J'} -> J
14426 (41, 103):RIGHT {'-', 'F'} -> -
...
```

So the crux of part 2 is NOT to travel the options?

* It is to REDUCE the search space!!

Now I don't even understand if I have a BFS or DFS?

* I recurse right away (which should mean I am doing depth first search)?
* But the log indicates I am in fact doing a breadth first search?

  * Or do it just look that way because I hit so many dead-ends?

I presented my reasoning to Claude and got some insights back.

* I need to leverage that tiles are interdependent also while repairing for the path!
* That is, I need to propagate the effects of the choices I make as a go along!
* This will probably reduce the search space quite a lot.

Problem is - I cant immediately see how I cna re-design my algorithm for this?

* Maybe I should in fact amend my original propagate algorithm?

Side note: I SHOULD have realized my approach will not work!

* On each undecided tile I branch with a factor up to SIX (fully undecided tile).
* On a 140x140 grid the number of permutations is just ENORMOUS!!

OK so my initial fears was correct?

* We DO now have a guess-and-backtrack problem with the original constraint propagation?

  * In part 1 we could just propagate constraints until all singleton consequences was exhausted.
  * Now we need to tackle the still undecided and find the permutation of these that can ALL be fulfilled simultaneously.

So what are my options and unknowns?

* Can I just instantiate a whole grid-of-options for each guess?

  * It feels like I then have the same problem as with my find_path recursion?
  * That is that I get a new whole option-grid for each branch?
  * Or will the number of branches go down quickly for each guess?

* Or can I find another way to 'overlay' the explored constraint propagation?

What can I learn from feeding my reasoning to Claude an chatGPT?

* Claude makes me realize many small loops also is a solution where all tiles 'fit'!

  * So I need a separate check that they form a single loop.
  * Claude suggest things like a flood-fill.

* Claude suggests it may be the case that copying a whole options-grid may in fact work.

  * Based on the hope that early guesses reduces the unconstrained tiles quickly.

* Claude suggested a solve that takes a candidate and returns a std::optional option-grid.

  * I like that approach.
  * In Claude suggestion this solve is recursive.
  * And it uses the optional to know if we found a full solution.
  * My brain can warp around that concept!

* Claude suggested to pick tiles to constrain next as a non singleton with LEAST options (closest to be singleton)

  * Maybe this is a good pick to reduce the option-grid the most in each step?

I think I can study this Claude suggestion and hand-roll one myself that I understand and 'talk about' in the way I like to understand it? 

```cpp
std::optional<options_grid_t> solve(options_grid_t grid, std::queue<vec_t> q) {
    if (!propagate(grid, q)) return std::nullopt;
    auto cell = fewest_options_above_one(grid);   // std::optional<vec_t>
    if (!cell) return grid;                       // all decided

    auto [r,c] = *cell;
    for (auto shape : grid[r][c]) {
        auto next = grid;                         // the "overlay" is just a copy
        next[r][c] = {shape};
        std::queue<vec_t> nq;
        nq.push(*cell);
        if (auto result = solve(std::move(next), nq)) return result;
    }
    return std::nullopt;
}
```

You know what?

* It actually resembles my find_path recursion!
* But a new options-grid for each branching will gro BIG unless we can backtrack in a cheaper way?

## 20261227

For some reason I dread taking the next step?

* I fear I will get the details wrong.
* And debugging this tricky algorithm seems daunting.

Never the less, I know I will feel better once I get through the initial confusion.

* So we have now determined we are to solve a grid of shape candidates.
* We are to 'reduce' each tile options until we can't reduce the options any more.

So lets flesh out the algorithm and see what we need to refactor to work on this new model?

I added the initiation to my 'to_repaired'

```cpp
    Model to_repaired(Model const& broken) {
        Model result{};
        std::print("\nto_repaired");
        auto [state,q] = to_start(broken);
        print(result);
        return result;
    }
```

* I now find myself in between the grid-of-options model and the original grid-of-shapes.
* So 'to_repaired' uses a grid-of-options for its processing.
* And returns a grid-of-shapes (the puzzle provided model)

It seems I should actually switch to have it return the grid-of-options instead?

DARN!

* Then I can't compare with example expected repaired?!

OK, I backed away from this but refactored into helper types and a helper print of the grid-of-options

```cpp
    using options_grid_t = std::vector<std::vector<shapes_t>>;
    void print(options_grid_t const& grid) {
        for (auto const& row : grid) {
            std::print("\n{}",row);
        }
    }
    using state_t = std::tuple<options_grid_t,std::queue<vec_t>>; // Grid of shape options
    // ...
```

* But now my previous call to print(model) fails to compile!

```text
/Users/kjell-olovhogdahl/Documents/GitHub/advent_of_code_2026/src/day_9.cpp:348:9: error: no matching function for call to 'print'
  348 |         print(result);
...
```

* This is because I added the new print overload inside namespace test.
* And the existing one is in the global namespace.
* So the call to print inside namespace now now longer sees the print in the global namespace!

```cpp

void print(Model) {
  // ...
}

namespace test {
  void print(options_grid_t) {
    // ...
  }

  // call to print here sees ONLY test::print!
}

```

* So I have to move print to the global (same) namespace as the other print for overload to work.

With my helper print I can read the created initial options grid better.

```text
[{'F'}, {'-', '7', 'F'}, {'7'}, {}, {'F'}, {'7'}]
[{'L'}, {'-', '7', 'F', 'J', 'L', '|'}, {'-', '7', 'F', 'J', 'L', '|'}, {'-', '7', 'F'}, {'-', 'J', 'L'}, {'7', 'J', '|'}]
[{'F'}, {'-', '7', 'J'}, {'-', '7', 'F', 'J', 'L', '|'}, {'J'}, {'F'}, {'7', 'J'}]
[{'L'}, {'-', '7', 'J'}, {'-', 'F', 'L'}, {'7'}, {'L', '|'}, {'7', 'J', '|'}]
[{'F'}, {'-', '7', 'F', 'J', 'L', '|'}, {'-', '7', 'F', 'J', 'L', '|'}, {'J', 'L'}, {'-', '7', 'F', 'J', 'L', '|'}, {'7', 'J', '|'}]
[{'L'}, {'-', 'J', 'L'}, {'J'}, {}, {'L'}, {'J'}]
[(0, 0), (0, 2), (0, 4), (0, 5), (1, 0), (2, 0), (2, 3), (2, 4), (3, 0), (3, 3), (4, 0), (5, 0), (5, 2), (5, 4), (5, 5)]
```

And we can visually compare it to the example grid.

```text
  0123456789
0 ...#..
1 ......
2 F...F.
3 L..7..
4 ......
5 ...#..
```

* (0,3) '#' is empty set {} ok 
* (2,0) 'F' is singleton {'F'} ok
* (2,4) 'F' is singleton {'F'} ok
* It seems to check out for given shapes?

To explore I now took the time to define the directions to explore as a pre-compiled constant.

```cpp
const std::array<vec_t,4> DP{{{0,-1},{-1,0},{0,1},{1,0}}};
```

* And was reminded about C++ std__array vexing syntax (extra enclosing {}) *sigh*

I can now start to flesh out to_repaired.

```cpp
    Model to_repaired(Model const& broken) {
        Model result{};
        std::print("\nto_repaired");
        size_t R = broken.size();
        size_t C = (R>0)?broken[0].size():0;
        auto [options_grid,q] = to_start(broken);
        while (q.size() > 0) {
            // BFS (FIFO queue)
            auto current = q.front();
            q.pop();
            auto [r,c] = current;
            // Explore
            for (auto [dr,dc] : DP) {
                auto nr = r+dr;
                auto nc = c+dc;

                if (nr<0) continue;
                if (nc<0) continue;
                if (nr>=R) continue;
                if (nc>=C) continue;

                auto& candidate = options_grid[nr][nc];
                std::print("\nexplore:{}:{}",vec_t{nr,nc},candidate);

            }
        }
        print(result);
        return result;
    } // to_repaired

```

* And I can view the log for insights.

```text
[(0, 0), (0, 2), (0, 4), (0, 5), (1, 0), (2, 0), (2, 3), (2, 4), (3, 0), (3, 3), (4, 0), (5, 0), (5, 2), (5, 4), (5, 5)]
explore:(0, 1):{'-', '7', 'F'}
explore:(1, 0):{'L'}
explore:(0, 1):{'-', '7', 'F'}
explore:(0, 3):{}
explore:(1, 2):{'-', '7', 'F', 'J', 'L', '|'}
explore:(0, 3):{}
explore:(0, 5):{'7'}
explore:(1, 4):{'-', 'J', 'L'}
explore:(0, 4):{'F'}
explore:(1, 5):{'7', 'J', '|'}
explore:(0, 0):{'F'}
explore:(1, 1):{'-', '7', 'F', 'J', 'L', '|'}
explore:(2, 0):{'F'}
explore:(1, 0):{'L'}
explore:(2, 1):{'-', '7', 'J'}
explore:(3, 0):{'L'}
explore:(2, 2):{'-', '7', 'F', 'J', 'L', '|'}
explore:(1, 3):{'-', '7', 'F'}
explore:(2, 4):{'F'}
explore:(3, 3):{'7'}
explore:(2, 3):{'J'}
explore:(1, 4):{'-', 'J', 'L'}
explore:(2, 5):{'7', 'J'}
explore:(3, 4):{'L', '|'}
explore:(2, 0):{'F'}
explore:(3, 1):{'-', '7', 'J'}
explore:(4, 0):{'F'}
explore:(3, 2):{'-', 'F', 'L'}
explore:(2, 3):{'J'}
explore:(3, 4):{'L', '|'}
explore:(4, 3):{'J', 'L'}
explore:(3, 0):{'L'}
explore:(4, 1):{'-', '7', 'F', 'J', 'L', '|'}
explore:(5, 0):{'L'}
explore:(4, 0):{'F'}
explore:(5, 1):{'-', 'J', 'L'}
explore:(5, 1):{'-', 'J', 'L'}
explore:(4, 2):{'-', '7', 'F', 'J', 'L', '|'}
explore:(5, 3):{}
explore:(5, 3):{}
explore:(4, 4):{'-', '7', 'F', 'J', 'L', '|'}
explore:(5, 5):{'J'}
explore:(5, 4):{'L'}
explore:(4, 5):{'7', 'J', '|'}
```

OK, It is already overwhelming!

* Why am I doing these puzzles (I really don't like these convoluted problems...)?
* I suppose it is because pulling though is so rewarding?
* And it feels good to keep my brain working memory and abstract thinking abilities sharp?

Anyhow, where do we go from here?

* First I was confused what to actually update?
* Then I realized I visit singletons and are to 'propagate' this singletons constraints to its neighbors.
* BUT - only on non-singleton ones!

I now milked AI for insight into how I can think about this operation.

* Claude suggests I determine whe current and neighbor 'disagree'?
  * I like that insight.
  * It seems we may design a single filter for this?
* And chatGPT suggested I think about this as 'does our offered edge agree with neighbor shape edges'?
  * This gets us a boolean logic table we_offer neighbor_requires.
  * false false -> valid neighbor shape (we offer no edge and shape does not connect to our edge)
  * false true -> invalid (we offer no edge but neighbor option requires one)
  * true false -> invalid (We offer a connection but neighbor option does not connect)
  * true true -> valid (we offer an edge and neighbor shape connects)

So we basically reduce neighbor options based on 'we provide and neighbor complies'?

I designed this.

```cpp
    Model to_repaired(Model const& broken) {
        Model result{};
        std::print("\nto_repaired");
        size_t R = broken.size();
        size_t C = (R>0)?broken[0].size():0;
        auto [options_grid,q] = to_start(broken);
        while (q.size() > 0) {
            // BFS (FIFO queue)
            auto current = q.front();
            q.pop();
            auto [r,c] = current;
            auto me = options_grid[r][c];
            // Explore
            for (auto [dr,dc] : DP) {
                auto nr = r+dr;
                auto nc = c+dc;

                if (nr<0) continue;
                if (nc<0) continue;
                if (nr>=R) continue;
                if (nc>=C) continue;

                auto our_edge = EDGE_IN_DIR[{dr,dc}];
                auto& candidate = options_grid[nr][nc];
                std::print(
                     "\n{}:{} explore:{}:{} {}"
                    ,current
                    ,me
                    ,our_edge
                    ,vec_t{nr,nc}
                    ,candidate);

                if (candidate.size()>0) {
                    // Try to use 'us' to reduce candidate options
                    // 1) If current singleton needs a connection form neighbor I can reduce to shapes that does connect
                    // 2) If current singleton offer no edge to neighbor I can reduce to shapes that does NOT connect
                    auto neighbor_edge = ADJACENT_TO[our_edge];
                    bool we_offer_connection = me.contains(our_edge);
                    auto erased_count = std::erase_if(
                         candidate
                        ,[we_offer_connection,neighbor_edge](auto shape){
                            bool candidate_offer_edge = EDGES_OF[shape].contains(neighbor_edge);
                            if (we_offer_connection and not candidate_offer_edge) return true; // eliminate
                            if (not we_offer_connection and candidate_offer_edge) return true; // eliminate
                            return false; // keep
                    });
                    std::print(" erased:{}",erased_count);
                }
            }
        }
        print(result);
        return result;
    } // to_repaired
```

But it dos nto seem to do the right thing?

```text
(0, 0):{'F'} explore:RIGHT:(0, 1) {'-', '7', 'F'} erased:2
(0, 0):{'F'} explore:BOTTOM:(1, 0) {'L'} erased:1
(0, 2):{'7'} explore:LEFT:(0, 1) {'F'} erased:1
(0, 2):{'7'} explore:RIGHT:(0, 3) {}
(0, 2):{'7'} explore:BOTTOM:(1, 2) {'-', '7', 'F', 'J', 'L', '|'} erased:3
(0, 4):{'F'} explore:LEFT:(0, 3) {}
(0, 4):{'F'} explore:RIGHT:(0, 5) {'7'} erased:1
(0, 4):{'F'} explore:BOTTOM:(1, 4) {'-', 'J', 'L'} erased:2
(0, 5):{} explore:LEFT:(0, 4) {'F'} erased:1
(0, 5):{} explore:BOTTOM:(1, 5) {'7', 'J', '|'} erased:2
(1, 0):{} explore:TOP:(0, 0) {'F'} erased:1
(1, 0):{} explore:RIGHT:(1, 1) {'-', '7', 'F', 'J', 'L', '|'} erased:3
(1, 0):{} explore:BOTTOM:(2, 0) {'F'} erased:0
(2, 0):{'F'} explore:TOP:(1, 0) {}
(2, 0):{'F'} explore:RIGHT:(2, 1) {'-', '7', 'J'} erased:3
(2, 0):{'F'} explore:BOTTOM:(3, 0) {'L'} erased:1
(2, 3):{'J'} explore:LEFT:(2, 2) {'-', '7', 'F', 'J', 'L', '|'} erased:3
(2, 3):{'J'} explore:TOP:(1, 3) {'-', '7', 'F'} erased:2
(2, 3):{'J'} explore:RIGHT:(2, 4) {'F'} erased:0
(2, 3):{'J'} explore:BOTTOM:(3, 3) {'7'} erased:0
(2, 4):{'F'} explore:LEFT:(2, 3) {'J'} erased:0
(2, 4):{'F'} explore:TOP:(1, 4) {'-'} erased:0
(2, 4):{'F'} explore:RIGHT:(2, 5) {'7', 'J'} erased:2
(2, 4):{'F'} explore:BOTTOM:(3, 4) {'L', '|'} erased:2
(3, 0):{} explore:TOP:(2, 0) {'F'} erased:1
(3, 0):{} explore:RIGHT:(3, 1) {'-', '7', 'J'} erased:3
(3, 0):{} explore:BOTTOM:(4, 0) {'F'} erased:0
(3, 3):{'7'} explore:LEFT:(3, 2) {'-', 'F', 'L'} erased:3
(3, 3):{'7'} explore:TOP:(2, 3) {'J'} erased:0
(3, 3):{'7'} explore:RIGHT:(3, 4) {}
(3, 3):{'7'} explore:BOTTOM:(4, 3) {'J', 'L'} erased:2
(4, 0):{'F'} explore:TOP:(3, 0) {}
(4, 0):{'F'} explore:RIGHT:(4, 1) {'-', '7', 'F', 'J', 'L', '|'} erased:3
(4, 0):{'F'} explore:BOTTOM:(5, 0) {'L'} erased:1
(5, 0):{} explore:TOP:(4, 0) {'F'} erased:1
(5, 0):{} explore:RIGHT:(5, 1) {'-', 'J', 'L'} erased:2
(5, 2):{'J'} explore:LEFT:(5, 1) {'L'} erased:1
(5, 2):{'J'} explore:TOP:(4, 2) {'-', '7', 'F', 'J', 'L', '|'} erased:3
(5, 2):{'J'} explore:RIGHT:(5, 3) {}
(5, 4):{'L'} explore:LEFT:(5, 3) {}
(5, 4):{'L'} explore:TOP:(4, 4) {'-', '7', 'F', 'J', 'L', '|'} erased:3
(5, 4):{'L'} explore:RIGHT:(5, 5) {'J'} erased:1
(5, 5):{} explore:LEFT:(5, 4) {'L'} erased:1
(5, 5):{} explore:TOP:(4, 5) {'7', 'J', '|'} erased:2
```

* First - we do not yet push any n ew singleton!

  * But this is ok for this first test of the logic.

* We see '(0, 0):{'F'} explore:RIGHT:(0, 1) {'-', '7', 'F'} erased:2'

  * Now an 'F' should allow '-' and '7' to the right of it?
  * But the code says it erases 2!

So is there something wrong with out logic?

WAIT! We seem to explore also the wrong neighbors?

* What's up with '(0, 2):{'7'} explore:RIGHT:(0, 3) {}'?

  * This is the '#' on the input grid.
  * Why do we explore this one?

AHA! I filter it out later!

* But I think it is cleaner to make it part of existing filtering?
* ALSO! We can in fact skip any empty and singleton neighbor!

```cpp
  // Explore
  for (auto [dr,dc] : DP) {
      auto nr = r+dr;
      auto nc = c+dc;

      if (nr<0) continue;
      if (nc<0) continue;
      if (nr>=R) continue;
      if (nc>=C) continue;

      auto our_edge = EDGE_IN_DIR[{dr,dc}];
      auto& candidate = options_grid[nr][nc];

      if (not (candidate.size()>1)) continue; // empty or singleton already max reduced

```

Now we can attend to the reduction logic.

```text
(0, 0):{'F'} explore:RIGHT:(0, 1) {'-', '7', 'F'} erased:2
(0, 2):{'7'} explore:BOTTOM:(1, 2) {'-', '7', 'F', 'J', 'L', '|'} erased:3
(0, 4):{'F'} explore:BOTTOM:(1, 4) {'-', 'J', 'L'} erased:2
(0, 5):{'7'} explore:BOTTOM:(1, 5) {'7', 'J', '|'} erased:2
(1, 0):{'L'} explore:RIGHT:(1, 1) {'-', '7', 'F', 'J', 'L', '|'} erased:3
(2, 0):{'F'} explore:RIGHT:(2, 1) {'-', '7', 'J'} erased:3
(2, 3):{'J'} explore:LEFT:(2, 2) {'-', '7', 'F', 'J', 'L', '|'} erased:3
(2, 3):{'J'} explore:TOP:(1, 3) {'-', '7', 'F'} erased:2
(2, 4):{'F'} explore:RIGHT:(2, 5) {'7', 'J'} erased:2
(2, 4):{'F'} explore:BOTTOM:(3, 4) {'L', '|'} erased:2
(3, 0):{'L'} explore:RIGHT:(3, 1) {'-', '7', 'J'} erased:3
(3, 3):{'7'} explore:LEFT:(3, 2) {'-', 'F', 'L'} erased:3
(3, 3):{'7'} explore:BOTTOM:(4, 3) {'J', 'L'} erased:2
(4, 0):{'F'} explore:RIGHT:(4, 1) {'-', '7', 'F', 'J', 'L', '|'} erased:3
(5, 0):{'L'} explore:RIGHT:(5, 1) {'-', 'J', 'L'} erased:2
(5, 2):{'J'} explore:TOP:(4, 2) {'-', '7', 'F', 'J', 'L', '|'} erased:3
(5, 4):{'L'} explore:TOP:(4, 4) {'-', '7', 'F', 'J', 'L', '|'} erased:3
(5, 5):{'J'} explore:TOP:(4, 5) {'7', 'J', '|'} erased:2
```

* So what is up with '(0, 0):{'F'} explore:RIGHT:(0, 1) {'-', '7', 'F'} erased:2'?
* I added logging of the flags to erase_if.

```cpp
  // Try to use 'us' to reduce candidate options
  // 1) If current singleton needs a connection form neighbor I can reduce to shapes that does connect
  // 2) If current singleton offer no edge to neighbor I can reduce to shapes that does NOT connect
  auto neighbor_edge = ADJACENT_TO[our_edge];
  bool we_offer_connection = me.contains(our_edge);
  auto erased_count = std::erase_if(
          candidate
      ,[we_offer_connection,neighbor_edge](auto shape){
          bool candidate_offer_edge = EDGES_OF[shape].contains(neighbor_edge);
          std::print(" {}:{} ",we_offer_connection,candidate_offer_edge);
          if (we_offer_connection and not candidate_offer_edge) return true; // eliminate
          if (not we_offer_connection and candidate_offer_edge) return true; // eliminate
          return false; // keep
  });

```

So now we can see the flags as the erase_if does its thing.

```text
(0, 0):{'F'} explore:RIGHT:(0, 1) {'-', '7', 'F'} false:true  false:true  false:false  erased:2
```

* So 'F':'-' gets false:true which is WRONG!

  * 'F' does offer an edge to the right!

  ```cpp
            auto me = options_grid[r][c];

                auto our_edge = EDGE_IN_DIR[{dr,dc}];

                bool we_offer_connection = me.contains(our_edge);

  ```

DARN! It is a TRAP!

* We check for and Edge in a set of shapes!

  * Because 'me' is a set of shapes (char).
  * And 'our_edge' is an enum!

So it seems this still compiles because a char can be implicitly converted to an int!

* The solution should be to make the enum into a strong type?

Sure enough! If we make Edge enum into a 'class' enum.

```cpp
enum class Edge : int {
        Unknown
    ,LEFT
    ,TOP
    ,RIGHT
    ,BOTTOM
    ,Undefined
}; // Edge
```

We get a compilation error trying to ask for contains(edge) form set of shapes (char)

```text
/Users/kjell-olovhogdahl/Documents/GitHub/advent_of_code_2026/src/day_9.cpp:381:47: error: no matching member function for call to 'contains'
  381 |                 bool we_offer_connection = me.contains(our_edge);
      |                                            ~~~^~~~~~~~
...
```

* We now need to lookup our edges and check if it offers the edge we are examining.

  ```cpp
    bool we_offer_connection = EDGES_OF[*me.begin()].contains(our_edge);
  ```

  * It is a bit convoluted as we first trust we are a singleton and dereference begin-iterator to get to the shape
  * Then we lookup the edges of this shape.

It seems that maybe we could have gotten away with listing edges that connects for each grid position?

Anyhow, now we get a new log of the processing.

```text
(0, 0):{'F'} explore:RIGHT:(0, 1) {'-', '7', 'F'} true:true  true:true  true:false  erased:1
(0, 2):{'7'} explore:LEFT:(0, 1) {'-', '7'} true:true  true:false  erased:1
(0, 2):{'7'} explore:BOTTOM:(1, 2) {'-', '7', 'F', 'J', 'L', '|'} true:false  true:false  true:false  true:true  true:true  true:true  erased:3
(0, 4):{'F'} explore:BOTTOM:(1, 4) {'-', 'J', 'L'} true:false  true:true  true:true  erased:1
(0, 5):{'7'} explore:BOTTOM:(1, 5) {'7', 'J', '|'} true:false  true:true  true:true  erased:1
(1, 0):{'L'} explore:RIGHT:(1, 1) {'-', '7', 'F', 'J', 'L', '|'} true:true  true:true  true:false  true:true  true:false  true:false  erased:3
(2, 0):{'F'} explore:RIGHT:(2, 1) {'-', '7', 'J'} true:true  true:true  true:true  erased:0
(2, 3):{'J'} explore:LEFT:(2, 2) {'-', '7', 'F', 'J', 'L', '|'} true:true  true:false  true:true  true:false  true:true  true:false  erased:3
(2, 3):{'J'} explore:TOP:(1, 3) {'-', '7', 'F'} true:false  true:true  true:true  erased:1
(2, 4):{'F'} explore:TOP:(1, 4) {'J', 'L'} false:false  false:false  erased:0
(2, 4):{'F'} explore:RIGHT:(2, 5) {'7', 'J'} true:true  true:true  erased:0
(2, 4):{'F'} explore:BOTTOM:(3, 4) {'L', '|'} true:true  true:true  erased:0
(3, 0):{'L'} explore:RIGHT:(3, 1) {'-', '7', 'J'} true:true  true:true  true:true  erased:0
(3, 3):{'7'} explore:LEFT:(3, 2) {'-', 'F', 'L'} true:true  true:true  true:true  erased:0
(3, 3):{'7'} explore:RIGHT:(3, 4) {'L', '|'} false:false  false:false  erased:0
(3, 3):{'7'} explore:BOTTOM:(4, 3) {'J', 'L'} true:true  true:true  erased:0
(4, 0):{'F'} explore:RIGHT:(4, 1) {'-', '7', 'F', 'J', 'L', '|'} true:true  true:true  true:false  true:true  true:false  true:false  erased:3
(5, 0):{'L'} explore:RIGHT:(5, 1) {'-', 'J', 'L'} true:true  true:true  true:false  erased:1
(5, 2):{'J'} explore:LEFT:(5, 1) {'-', 'J'} true:true  true:false  erased:1
(5, 2):{'J'} explore:TOP:(4, 2) {'-', '7', 'F', 'J', 'L', '|'} true:false  true:true  true:true  true:false  true:false  true:true  erased:3
(5, 4):{'L'} explore:TOP:(4, 4) {'-', '7', 'F', 'J', 'L', '|'} true:false  true:true  true:true  true:false  true:false  true:true  erased:3
(5, 5):{'J'} explore:TOP:(4, 5) {'7', 'J', '|'} true:true  true:false  true:true  erased:1
```

We need a log that shows what remains so we can better see we do the right thing!

```cpp
    auto erased_count = std::erase_if(
            candidate
        ,[we_offer_connection,neighbor_edge](auto shape){
            bool candidate_offer_edge = EDGES_OF[shape].contains(neighbor_edge);
            if (we_offer_connection and not candidate_offer_edge) return true; // eliminate
            if (not we_offer_connection and candidate_offer_edge) return true; // eliminate
            return false; // keep
    });
    if (erased_count>0) std::print(" -> {}",candidate);

```

Is our logic correct now?

```text
(0, 0):{'F'} explore:RIGHT:(0, 1) {'-', '7', 'F'} -> {'-', '7'}
(0, 2):{'7'} explore:LEFT:(0, 1) {'-', '7'} -> {'-'}
(0, 2):{'7'} explore:BOTTOM:(1, 2) {'-', '7', 'F', 'J', 'L', '|'} -> {'J', 'L', '|'}
(0, 4):{'F'} explore:BOTTOM:(1, 4) {'-', 'J', 'L'} -> {'J', 'L'}
(0, 5):{'7'} explore:BOTTOM:(1, 5) {'7', 'J', '|'} -> {'J', '|'}
(1, 0):{'L'} explore:RIGHT:(1, 1) {'-', '7', 'F', 'J', 'L', '|'} -> {'-', '7', 'J'}
(2, 0):{'F'} explore:RIGHT:(2, 1) {'-', '7', 'J'}
(2, 3):{'J'} explore:LEFT:(2, 2) {'-', '7', 'F', 'J', 'L', '|'} -> {'-', 'F', 'L'}
(2, 3):{'J'} explore:TOP:(1, 3) {'-', '7', 'F'} -> {'7', 'F'}
(2, 4):{'F'} explore:TOP:(1, 4) {'J', 'L'}
(2, 4):{'F'} explore:RIGHT:(2, 5) {'7', 'J'}
(2, 4):{'F'} explore:BOTTOM:(3, 4) {'L', '|'}
(3, 0):{'L'} explore:RIGHT:(3, 1) {'-', '7', 'J'}
(3, 3):{'7'} explore:LEFT:(3, 2) {'-', 'F', 'L'}
(3, 3):{'7'} explore:RIGHT:(3, 4) {'L', '|'}
(3, 3):{'7'} explore:BOTTOM:(4, 3) {'J', 'L'}
(4, 0):{'F'} explore:RIGHT:(4, 1) {'-', '7', 'F', 'J', 'L', '|'} -> {'-', '7', 'J'}
(5, 0):{'L'} explore:RIGHT:(5, 1) {'-', 'J', 'L'} -> {'-', 'J'}
(5, 2):{'J'} explore:LEFT:(5, 1) {'-', 'J'} -> {'-'}
(5, 2):{'J'} explore:TOP:(4, 2) {'-', '7', 'F', 'J', 'L', '|'} -> {'7', 'F', '|'}
(5, 4):{'L'} explore:TOP:(4, 4) {'-', '7', 'F', 'J', 'L', '|'} -> {'7', 'F', '|'}
(5, 5):{'J'} explore:TOP:(4, 5) {'7', 'J', '|'} -> {'7', '|'}
```

* '(0, 0):{'F'} explore:RIGHT:(0, 1) {'-', '7', 'F'} -> {'-', '7'}' seems correct ('F' don't agree)
* '(0, 2):{'7'} explore:LEFT:(0, 1) {'-', '7'} -> {'-'}' seems correct ('7' don't agree)
* '(0, 2):{'7'} explore:BOTTOM:(1, 2) {'-', '7', 'F', 'J', 'L', '|'} -> {'J', 'L', '|'}' ok.
* ...

I now cleaned up the naming and logic a little and tackled next step.

* If we changed the explored neighbor into a singleton we shall push it to the queue!
* In this way we will propagate its constraints towards our reduced board.

```cpp
    // Explore

        // ...

        if (erased_count>0 and neighbor_options.size()==1) {
            q.push({nr,nc});
        }

```

OK, That was OVER OPTIMISTIC!

* Actually NONE of the reduced neighbors ended up as a new singleton!

So we need a more capable reduction that can reduce between two sets op shape options?

* Maybe I tackled this the wrong way around?
* We should iterate over tiles to repair?
* But then the reduction itself becomes a guess to explore?!!
* Then we need to be able to generate candidate reductions plus backtracking?

GOD! Please tell me we do not have such a complex setup?!!

WAIT!

* Maybe we actually have the most reduced board as given in the example?

```cpp
    for (auto const& row : options_grid) {
        result.push_back({});
        for (auto const& options : row) {
            if (options.size() == 0) result.back().push_back('#');
            else if (options.size()==1) result.back().push_back(*options.begin());
            else result.back().push_back('.');
        }
    }
    print(result);
```

And we get the result.

```text
F-7#F7
L.....
F..JF.
L..7..
F.....
L-J#LJ
```

Now the example told us we should be able to reduce it to this.

```text
F-7#F7
L.....
F..JF.
L..7..
F.....
L-J#LJ
```

YES! We DO have the expected result!

We lack the solve_for though (calculating the print time!)

* I am a little worried though I have approached this problem a little 'wrong'?
* For some reason I focused on propagating from singletons.
* Will this get me to a correct solution for part 1?
* I mean, I actually initiated the grid-of-options by attending to all '.'!

  * If I do not, will the initial singletons still be enough to solve the board?

Maybe I should give it a quick try?

* NO. The initial singletons does not propagate to the example solution.
* If I initialize the grid-of-shape-options to just what follows from initial grid. 

```cpp
            for (size_t c=0;c<C;++c) {
                auto shape = model[r][c];
                switch (shape) {
                    case '#': 
                        options_grid.back().push_back({}); 
                        break;
                    case '.':
                        options_grid.back().push_back(shapes_t{SHAPES.begin(),SHAPES.end()}); 
                        break;
                    default:
                        options_grid.back().push_back({shape});
                        q.push({r,c});
                        break;

                }
                // auto candidates = to_possible_shapes(vec_t{r,c},model);
                // options_grid.back().push_back(candidates);
                // if (candidates.size()==1) q.push({r,c});
            }
```

* Then my repair iteration runs out of singletons before we exhausted what is possible to deduct!

```text
to_repaired
[{'-', '7', 'F', 'J', 'L', '|'}, {'-', '7', 'F', 'J', 'L', '|'}, {'-', '7', 'F', 'J', 'L', '|'}, {}, {'-', '7', 'F', 'J', 'L', '|'}, {'-', '7', 'F', 'J', 'L', '|'}]
[{'-', '7', 'F', 'J', 'L', '|'}, {'-', '7', 'F', 'J', 'L', '|'}, {'-', '7', 'F', 'J', 'L', '|'}, {'-', '7', 'F', 'J', 'L', '|'}, {'-', '7', 'F', 'J', 'L', '|'}, {'-', '7', 'F', 'J', 'L', '|'}]
[{'F'}, {'-', '7', 'F', 'J', 'L', '|'}, {'-', '7', 'F', 'J', 'L', '|'}, {'-', '7', 'F', 'J', 'L', '|'}, {'F'}, {'-', '7', 'F', 'J', 'L', '|'}]
[{'L'}, {'-', '7', 'F', 'J', 'L', '|'}, {'-', '7', 'F', 'J', 'L', '|'}, {'7'}, {'-', '7', 'F', 'J', 'L', '|'}, {'-', '7', 'F', 'J', 'L', '|'}]
[{'-', '7', 'F', 'J', 'L', '|'}, {'-', '7', 'F', 'J', 'L', '|'}, {'-', '7', 'F', 'J', 'L', '|'}, {'-', '7', 'F', 'J', 'L', '|'}, {'-', '7', 'F', 'J', 'L', '|'}, {'-', '7', 'F', 'J', 'L', '|'}]
[{'-', '7', 'F', 'J', 'L', '|'}, {'-', '7', 'F', 'J', 'L', '|'}, {'-', '7', 'F', 'J', 'L', '|'}, {}, {'-', '7', 'F', 'J', 'L', '|'}, {'-', '7', 'F', 'J', 'L', '|'}]
[(2, 0), (2, 4), (3, 0), (3, 3)]
(2, 0):{'F'} explore:TOP:(1, 0) {'-', '7', 'F', 'J', 'L', '|'} -> reduced:{'-', 'J', 'L'}
(2, 0):{'F'} explore:RIGHT:(2, 1) {'-', '7', 'F', 'J', 'L', '|'} -> reduced:{'-', '7', 'J'}
(2, 4):{'F'} explore:LEFT:(2, 3) {'-', '7', 'F', 'J', 'L', '|'} -> reduced:{'7', 'J', '|'}
(2, 4):{'F'} explore:TOP:(1, 4) {'-', '7', 'F', 'J', 'L', '|'} -> reduced:{'-', 'J', 'L'}
(2, 4):{'F'} explore:RIGHT:(2, 5) {'-', '7', 'F', 'J', 'L', '|'} -> reduced:{'-', '7', 'J'}
(2, 4):{'F'} explore:BOTTOM:(3, 4) {'-', '7', 'F', 'J', 'L', '|'} -> reduced:{'J', 'L', '|'}
(3, 0):{'L'} explore:RIGHT:(3, 1) {'-', '7', 'F', 'J', 'L', '|'} -> reduced:{'-', '7', 'J'}
(3, 0):{'L'} explore:BOTTOM:(4, 0) {'-', '7', 'F', 'J', 'L', '|'} -> reduced:{'-', '7', 'F'}
(3, 3):{'7'} explore:LEFT:(3, 2) {'-', '7', 'F', 'J', 'L', '|'} -> reduced:{'-', 'F', 'L'}
(3, 3):{'7'} explore:TOP:(2, 3) {'7', 'J', '|'} -> reduced:{'J'}
(3, 3):{'7'} explore:RIGHT:(3, 4) {'J', 'L', '|'} -> reduced:{'L', '|'}
(3, 3):{'7'} explore:BOTTOM:(4, 3) {'-', '7', 'F', 'J', 'L', '|'} -> reduced:{'J', 'L', '|'}
(2, 3):{'J'} explore:LEFT:(2, 2) {'-', '7', 'F', 'J', 'L', '|'} -> reduced:{'-', 'F', 'L'}
(2, 3):{'J'} explore:TOP:(1, 3) {'-', '7', 'F', 'J', 'L', '|'} -> reduced:{'7', 'F', '|'}
...#..
......
F..JF.
L..7..
......
...#..
```

OK, good to know. But lets park this now and hope for the best for part 1?

So I moved the code around and implemented solve_for.

```cpp
std::string solve_for(int part,Model broken) {
    std::string answer{"??,??"};
    std::print("\nsolve_for: {} x {}",broken.size(),broken[0].size());

    if (part==1) {
        auto repaired = to_repaired(broken);
        auto result = to_print_time(repaired);
        answer = std::to_string(result);
    }
    else {
    }

    std::print("\nanswer:{}",answer);
    return answer;
}
```

AND IT WORKED for part 1!

I AM GLAD!

So now what's up for part 2?

* We are to finalize the repair to get a CLOSED LOOP!

That was in fact good news!

* I feared a part 2 where I had to start guessing and backtracking on solution candidates!
* That would have been horrific?
* Or maybe NOT - what do I know?

OK, so now we instead needs to search remaining repairs to get a closed loop!

I have some ideas and worries?

* Do my solution leave option sets that are NOT fully reduced?
  * This can be the case due to my choice to only reduce from singletons.
  * I can still get the right answer because I still find all possible singletons.
  * But now I may need to first reduce remaining options further to a reasonable search space? 
* Can I brute force this?
  * That is, list all not repaired tiles.
  * The permutate all possible selections until I get a closed path?
* Or is  a deterministic iteration possible?
  * That is, either each tile with options is now determined given we want a closed loop?
  * Or at least some tiles can be determined with the new rule and then we can propagate until all are determined? 
* Or do we now have to guess-and-back-track?

WAIT! We DO have a guess-and-backtrack problem!!

* We knew all along we can only repair by connecting edge-to-edge.
* That is, we were not allowed to leave dead-ends?
  * Or maybe if we allowed dead ends this problem is in fact easier?
  * Then we could just pick any shape that fits good enough.
  * And allow one or more dead-ends
* So closing the loop is in fact the same as saying NO DEAD ENDS?

Lets examine the example for clues?

```text
F-7#F7
L.....
F..JF.
L..7..
F.....
L-J#LJ
```

The example shows one solution to repair into a single closed loop. 

```text
F-7#F7
L7|FJ|
FJLJFJ
L7F7L7
FJ|L7|
L-J#LJ
```

I wonder how many options I have left unresolved by my algorithm?

* Took me a little to refactor the code so I could get the options_grid as a separate product.

* But after some messing around I could generate a log.

```text
F-7#F7
L.....
F..JF.
L..7..
F.....
L-J#LJ
R:6 x C:6
[{'F'}, {'-'}, {'7'}, {}, {'F'}, {'7'}]
[{'L'}, {'-', '7'}, {'J', 'L', '|'}, {'7', 'F'}, {'J', 'L'}, {'J', '|'}]
[{'F'}, {'-', '7', 'J'}, {'-', 'F', 'L'}, {'J'}, {'F'}, {'7', 'J'}]
[{'L'}, {'-', '7', 'J'}, {'-', 'F', 'L'}, {'7'}, {'L', '|'}, {'7', 'J', '|'}]
[{'F'}, {'-', 'J'}, {'7', 'F', '|'}, {'J', 'L'}, {'7', 'F', '|'}, {'7', '|'}]
[{'L'}, {'-'}, {'J'}, {}, {'L'}, {'J'}]
```

* Do we have the options we need?

```text
  0123456789
0 F-7#F7
1 L7|FJ|
2 FJLJFJ
  ...
```

* (1,1) repaired to '7' is in {'-', '7'} ok.
  * But '-' also fits into (1,2)  {'J', 'L', '|'} (The 'J')
  * Then (1,2) 'J' fits into (2,2) {'-', 'F', 'L'} (The 'L')
  * Then (2,2) 'L' fits into (2,3) 'J'
  * Then (2,3) 'J' fits into (1,3) {'7', 'F'} (both)
  * ...

hm... OK, does not seem like a good strategy to trace options like that? Or...

* Still...
* Could it be possible to recurse this way until we are back where we started?

Seems tempting?

You know what? I am going to try that!

* It seems to me that a recursive function could be the thing to go for?
* And to search for a path that contains shapes (traces).

So what features do we need?

* We need to know when we found the single loop.
* It seems we could imagine we find closed loops that does NOT involve all shapes?
* So we are iun fact looking for the longest possible path?
  * And fingers crossed this will include all shapes (traces)?

Now I am not a friend of recursive functions. But just for that reason I will do it as a good exercise.

What are the operations we need to piece together?

* We are searching for the longest path shape-to-shape.
* We travel the options-grid.
* In his way we can branch when swe get to grid positions with unresolved options.
* When we found the longest path we can apply this paths as the 'repair'
  * If we knew there is only one path we could repair when we comes out of the recursion!

OH, WAIT! Wr CAN actually detect when we found the correct path!

* If we first count all non-blocked ('#') shapes we know the length of the path we are looking for!
* Then if we are back where we started AND the path length includes all shapes - we are DONE!

So how can such a recursive function look like?

* We want to call it with a start position.
* We want it to also be able to call itself for next candidates.
* And we want it to detect when it has found the path.
  * And when so we want it to 'repair' the grid when it unwinds the recursion.
* To navigate we need it to return if it found the path or not.
  * So the return value should be at least a boolean?
* Now, as a recursive function we can use a single mutable current path?

Lets get our feet wet with a prototype?

* I went with a test that initiates find_path with a grid, a path and an end position and path length.

```cpp
    bool P2Test_solve_test_in() {
        P1Test tf{};
        tf.setup();
        auto options_grid = to_propagated(tf.model[0]);
        size_t path_length{}; 
        for (auto const& row : options_grid) {
            for (auto const& option : row) {
                if (option.size() > 0) ++ path_length;
            }
        }
        // It seems (0,0) is never blocked?
        path_t path{};
        vec_t start{0,0};
        path.push_back(start);
        if (find_path(options_grid,path,{start,path_length})) {
            std::print("\n{}",path);
            std::print("\n{}",to_model(options_grid));
            return true;
        }
        return false;
    }
```

* Then I introduced this recursive find_path.

  ```cpp
      using path_t = std::vector<vec_t>;
      bool find_path(options_grid_t& options_grid,path_t& path,std::tuple<vec_t,size_t> const& end) {
          std::print("\n{}:{}",path.size(),path.back());
          return false;
      }
  ```

  * The idea is that I can use the back of the path as current position to explore.
  * I can look up the options for that position.
  * Then I can branch for each option.

OK, I started to flesh out find_path.

* I soon found a quirk!
* I need a way to know the direction to move in!
* That is, given I am at a grid pos with a set of options.
* I try one shape candidate.
* I now want to extend the path with the position of that candidate!

  * It seems I need some way to know what edge connects back to the current path.
  * Then understand at which position the next candidate leads to!

```cpp
    bool find_path(options_grid_t& options_grid,path_t& path,std::tuple<vec_t,size_t> const& end) {
        std::print("\n{}:{}",path.size(),path.back());
        auto pos = path.back();
        auto [r,c] = pos;
        auto const& current = options_grid[r][c];

        // There?
        if (pos == std::get<0>(end) and path.size() == std::get<1>(end)) {
            std::print("\nEND");
            return true;
        }

        for (auto shape : current) {
            // To what position does this shape connect?
            // That is, what position do we extend the path with?
        }
        return false;
    }

```

* So each shape has two edges.
* So one edge must connect to previous shape.

WAIT! I need to also track what shapes I suggest!!

* So our path should be pairs of positions and candidate shape?
* Then the shape at the back of the path can bve used to determine the exit edge of next shape we try?

DARN! Now it is CONVOLUTED AGAIN!!

* For one I struggled to find a singleton to start at?
* I decided to pick it while I was counting shapes for the path length.

  ```cpp
          // Find first singleton and shape count (path length)
          size_t path_length{}; 
          std::optional<std::tuple<vec_t,char>> start_option{};
          for (uint r=0;r<R;++r) {
              auto const& row = options_grid[r];
              for (uint c=0;c<C;++c) {
                  auto const& option = row[c];
                  if (option.size() > 0) ++ path_length;
                  if (not start_option and option.size()==1) {
                      start_option = {{r,c},*option.begin()};
                  }
              }
          }
  ```
  * REALLY? All this work to pick a start singleton?
  * Notre that I wanted to find first singleton.
  * So an optional seemed like a good idea to not have an additional 'found' flag?

* This resulted in convoluted (har to read) pick of the end position?

  ```cpp
          auto [end_pos,_] = *start_option; // end = start
          if (find_path(options_grid,path,{end_pos,path_length})) {

  ```

  * I suppose I could just 'spread out' single variables?
  * But I want to aggregate what-goes-together if I can
  * BUT - This is UGLY CODE!

Then I still have the mess of determining next position of picked shape to explore?

```cpp
    using path_t = std::vector<std::tuple<vec_t,char>>;
    bool find_path(options_grid_t& options_grid,path_t& path,std::tuple<vec_t,size_t> const& end) {
        std::print("\n{}:{}",path.size(),path.back());
        auto [pos,shape] = path.back();
        auto [r,c] = pos;
        auto const& candidates = options_grid[r][c];

        // There?
        if (pos == std::get<0>(end) and path.size() == std::get<1>(end)) {
            std::print("\nEND");
            return true;
        }

        auto current_shape_edges = EDGES_OF[shape];
        for (auto candidate : candidates) {
            auto candidate_edges = EDGES_OF[candidate];
            // ??
        }
        return false;
    }
```

* For one I need to check that picked shape fits to extend current path?
  * I can't rule out I have options that actually does not fit?
* Then I need to determine which edge connects to the path and which edge connects to next position?

I did add a helper to map edge to a direction.

```cpp
std::map<Edge,vec_t> DIR_OF_EDGE{
     {Edge::TOP,{-1,0}}
    ,{Edge::RIGHT,{0,1}}
    ,{Edge::BOTTOM,{1,0}}
    ,{Edge::LEFT,{0,-1}}
};
```

* One crux is that edges are sets.
* So even if there are only two edges I cant do 'if first edge in path-edge...'
  * There is a first edge I can get at by dereferencing begin().
  * And I suppose the 'other edge' is then begin()+1?
  * But it just feel to CONVOLUTED and fiddly?

I fed my reasoning to Claude and got code just as convoluted!

* So this is to its nature a fiddly task?
* I am not even sure Claude understood why I needed a full path.

WAIT!

* I am recursing!
* So the 'path' is implicit in the call stack!
* I only need 'where I am' and 'where next'

I have wondering if I could somehow provide the Edge to exit/enter next though?

* And Claude also suggested code that did that.
* Like, I am 'here with this shape' and exit to next through this edge.
* Then in next call I can check current shape connects in that direction?

I need a BREAK!

## 20261226

I have now slept on it and believe I have gained some insights?

* This seems to be a SAT problems (find shapes that 'repair' tiles)?
* When I ask chatGPT it says this is a 'Constraint Satisfiable Problem' (CSP)

So what I asked myself was how to model the problem?

* I am to 'repair' tiles until no more tiles can be repaired.
* But how do I model this?
* One way could be to keep a 'board candidate'?

  * In the example this would require a 6x6 or 10x10 tile model.
  * For the real input this would require 140x140 tile grid.
  * Is a full grid candidate state feasible?

* Another way could be to assume this is a 'best first search' (Dijsktra like) problem?

  * If this is true we need only one mutable model of the grid?
  * We only pick the mutations we KNOW is the right one
  * And continue like this until we ran out of tiles with a unique 'repair'?

Now I fear the part 2 of this problem is in fact to find a FULL repair?

* That is, in part 2 we are to start 'guessing' and explore until we find a full repair?
* If so I am tempted to go for an algorithm design that allows me to add that tweak for part 2?

So according to chartGPT I should assume this is a  Constraint Satisfiable Problem?

* Then I have a set of 'variables' to 'solve for'
* Each tile to repair is then modeled as one variable.
* It seems I can understand this as aim to 'assign' the variable a shape?
* So it seems I can use my 'possible shapes' as the variable for a tile?
* And somehow find variables with only one shape option and bind it?
* Then repeat this until I can find no more 'variables' to 'bind'?

OK, so what does chatGPT think about my reasoning?

* I got some insight from what chatGPT served me as comments.
* I can model the board as a grid of shape candidates.

  * That is, I keep a set of possible shapes for each grid position.
  * Then '#' is modelled as an empty set.

* This is feasible also for the large 140x140 grid.
* I do NOT need to support search-and-back-track for part 1.

  * But I can add it later using the same model?

Now my algorithm becomes an iteration of 'filling in the blanks'?

* I first initiate the grid-of-possible-shapes to reflect the unrepaired board?
* I design a way to always pick the next position with only a single possible shape.

Can I design this around a queue of some sort?

* Like a queue of positions to investigate?
* I pop a position?
* I then check if the grid-of-possible-shapes for that position contains only one option?
* If it does I push its neighboring positions onto the queue?

NO! That seems to NOT capture my need to focus only on positions with only one option?

* So assume I keep a single mutable grid-of-possible-shapes 'on the side'
* What then goes on the queue to guide my processing?
* Should I be tempted to push a pair of position and possible shapes?
* But this seems strange too as I should only focus on positions with only one possible shape?

OK, so the queue should always only contain positions with only one possible shape.

* Then I can pop such a position, and populate the queue with any neighbor with only one shape option?
* But then, how can I be sure I don't run out of candidates on the queue?

  * That is, after I have explored all initially single option positions?
  * Can I be sure attending to these will put all new single option positions on the queue?
  * It feels like I may fail to propagate to possible 'isolated islands' of single option positions?

I now fed my latest reasoning to chatGPT to 'search' for ore insights?

* It tells me a work queue with positions of tiles with only one option should work.
* And if I initialize the queue with all singletons on the board I will cover all 'islands'

  * Although I am still not convinced about this?
  * Suppose the board has two 'islands' separated by '#'?
  * But these 'islands' only contains '.'?
  * The my queue will STILL not try positions in both islands.
  * OK; in fact, the queue will be initially empty!
  * AHA! So this will in fact never happen!
  * We need to always have 'seeds' with singletons to even be able to solve this!

* It tells me how to process the queue.

  * pop next singleton position.
  * Reduce the options of its neighbors.
  * Push new neighbor positions with now only one shape option.
  * Repeat until the queue is empty.

* And I assume I need some administration to not do the same work over and over.

  * I should now queue a position already on the queue!
  * But I may revisit the same position several times?
  * Like, i visit it one time and updates its neighbors.
  * Later I visit its neighbors that causes me to be revisited?
  * NO! That should never happen?!
  * Once I have been 'bound' I need no further processing!
  * NOTHING can now happen to me that affects my neighbors!
  * So YES, I should use some 'seen' mechanism to only process once for each singleton!

So what are the next steps?

* FIrst I should make so i pick only ONE shape option if it is given by 'required' edges?!

  * I can do this by considering 'possible' edges ONLY if 'required' did not bind my options!

```cpp
        for (auto candidate : candidates) {
            auto [provided_count,required_count] = candidate.second;
            // Prefer 'required' before 'possible'
            if (required_count == 2) result.insert(candidate.first);
            else if (provided_count == 2) result.insert(candidate.first);
        }
```

* Then I can start designing the grid-of-options and the queue of singleton option positions?

OK, so I have had a break and time to think some more on this problem.

* I fed my reasoning and code to free Claude and got some valuable feedback.

  * I have a bug in my 'possible shapes'.
  * I need to also recognize a possible shape with one 'possible' and one' required' edge.

So Claude showed me a proposed fix to my 'possible shapes' function.

```cpp
shapes_t to_possible_shapes(edge_candidates_t const& edge_candidates) {

  // ...

  for (auto shape : SHAPES) {
      auto const& edges = EDGES_OF.at(shape);
      bool covers = std::ranges::includes(edges, required);
      bool fits = std::ranges::all_of(edges, [&](Edge e) {
          return required.contains(e) || possible.contains(e);
      });
      if (covers && fits) result.insert(shape);
  }
 
  // ...
 
```

* So what does 'std::ranges::includes' do?

  * It has the call signature 'includes( R1&& r1, R2&& r2,...)
  * It returns true if range 2 is fully contained withing range 1!
  * That sounds convenient?

* So 'covers' here means the edges in 'required' is fully in the edges of examined shape?

  * That must be backwards?
  * I feel I could (in theory) provide more edges in 'required' than the shape 'needs'?
  * OK, so in our case this should never happen (all neighbor shapes provide an edge into 'us')?
  * Such a state is invalid (and we should never create one)?
  * So semantically better would be includes(required,shape_edges)?

* Then claude suggests 'fits' as all shape_edges are in either 'required' or 'possible'.

  * This IS what I miss in my code!
  * I shape is 'possible' if at's edges are in either 'required' or 'possible'. 

I now realize 'required' does not read semantically correct?

* I think the names 'possible' and 'available' is better?

I renamed 'required' to 'available' and designed a fix to pick ALL possible shapes.

WAIT!

* I actually want to pick an 'available' shape before a 'possible' one!
* So I can't base a candidate shape on a combination of available and possible edge?
* Then I would get too many options for the 'identify intermediary' example position (0,1)?

  ```text
  F.7#
  ....
  ```
  * If I treat bottom '.' as equally good as LEFT and RIGHT edges I pick too many!
  The LEFT,RIGHT must take priority and rule out any connection down!

Still - A single 'available' and a SINGLE 'possible' should also result in a possible shape?

You know what?

* I now think I need to do the same trick for shapes as for edges?
* That is, distinguish between 'available' and 'possible' shapes?

  * I wonder if we in fact never can get more than one 'available' shape?
  * NO, we can NOT!
  * We can have only zero, one or two  available edges from neighbor!
  * If we have three 'available' edges we have done something wrong?
  * Or the tile needs a function-shape (which we do NOT allow)!

So it seems our 'possible shapes' can return either a single 'required' or a set of possible shapes?

* But our return type can already express this!
* We just have to make it return the single one when the rules requires it.
* And return a set of possible when this is the case.

So how do we fix the case (single available and single possible)?

I naively tried to refactor and enhance to check for 'one available and one possible'.

```cpp
    shapes_t to_possible_shapes(edge_candidates_t const& edge_candidates) {
        shapes_t result{};
        auto const& [possible,available] = edge_candidates;

        std::map<char,std::pair<int,int>> candidates{};
        for (auto shape : SHAPES) {
            for (auto possible_edge : possible) {
                if (EDGES_OF[shape].contains(possible_edge)) ++candidates[shape].first;
            }
            for (auto available_edge : available) {
                if (EDGES_OF[shape].contains(available_edge)) ++candidates[shape].second;
            }
        }
        for (auto candidate : candidates) {
            auto [possible_count,available_count] = candidate.second;
            // Prefer 'available' before 'possible'
            if (available_count == 2) result.insert(candidate.first);
            else if (possible_count == 2) result.insert(candidate.first);
            else if (possible_count == 1 and available_count == 1) result.insert(candidate.first);
        }
        std::print("\nto_possible_shapes:{}",result);
        return result;
    }
```

* BUT this does NOT work!
* I count edges for each shape!
* So what happens is just that shapes that before was recognized only for two available or two possible.
* Are now also recognized for one-of-each.
* This does NOT detect I have a shape that fits available (and should NOT allow a possible shape)!

Tricky!

* Maybe I shall just go with a flag to detect I already have an available shape?

```cpp
    shapes_t to_possible_shapes(edge_candidates_t const& edge_candidates) {
        shapes_t result{};
        auto const& [possible,available] = edge_candidates;

        std::map<char,std::pair<int,int>> candidates{};
        for (auto shape : SHAPES) {
            for (auto possible_edge : possible) {
                if (EDGES_OF[shape].contains(possible_edge)) ++candidates[shape].first;
            }
            for (auto available_edge : available) {
                if (EDGES_OF[shape].contains(available_edge)) ++candidates[shape].second;
            }
        }
        for (auto candidate : candidates) {
            auto [possible_count,available_count] = candidate.second;
            // Single 'available' or multiple 'possible'
            if (available_count == 2) {
                result.insert(candidate.first);
                break; // one available IS a singleton
            }
            else if (possible_count + available_count == 2) {
                result.insert(candidate.first);
            }
        }
        std::print("\nto_possible_shapes:{}",result);
        return result;
    }
```

In the end all I had to do was to break if I find an available shape!

Now Claude disagrees and helps me actually understand I am still WRONG!

* I can't trust I loop though the shape that triggers 'two available' before one-or-to-possible!
* So it would STILL be able to pick possible shapes before discovering the available one.
* Also, Claude  told me 'required' was a better name than 'available'?

  * And it makes sense!
  * If a neighbor points an edge to us we ARE required to connect?
  * Well, unless the neighbor forces us into an invalid constraint?
  * That is, We should protect against constraints that make no shape be able to repair the tile?
  * Or put another way, We may want to partly repair (ignoring some available edges)?

I park that though for now. And contemplate the Claude suggestion again?

```cpp
shapes_t to_possible_shapes(edge_candidates_t const& edge_candidates) {
    auto const& [possible, required] = edge_candidates;
    shapes_t result{};
    for (auto shape : SHAPES) {
        auto const& edges = EDGES_OF.at(shape);
        // 1. the shape connects to ALL required edges
        if (!std::ranges::includes(edges, required)) continue;
        // 2. any other edge it has must be possible
        if (std::ranges::all_of(edges, [&](Edge e) {
                return required.contains(e) || possible.contains(e);
            })) result.insert(shape);
    }
    return result;
}
```

* What I did not get was that 'includes(edges, required)' seems to imply ALL required are in shape?

  * But I felt the general case was that neighbors could provide more edges than a shape can connect to?
  * So we may be able to 'semi-repair' by connecting to a subset?

* But Claude corrected me and pointed out that this is a violation of edge-to-edge requirement?

  * We do NOT allow endpoints to 'hang in mid air'?

* Also, The 'includes(edges, required)' means the shape AT LEAST connects to 'available'
* Then the second 'all_of' checks that ALL shape edges are in in the union of available edges!

So, will this work to NOT pick to many for the intermediate example?

YES, It works on my tests so far!

```cpp
    shapes_t to_possible_shapes(edge_candidates_t const& edge_candidates) {
        shapes_t result{};
        auto const& [possible,available] = edge_candidates;

        for (auto shape : SHAPES) {
            auto shape_edges = EDGES_OF.at(shape);
            bool connects_all_available = std::ranges::includes(shape_edges,available);
            bool fits_union = std::ranges::all_of(
                 shape_edges
                ,[&possible,&available](Edge edge){
                    return possible.contains(edge) or available.contains(edge);
                }
            );
            if (connects_all_available and fits_union) {
                result.insert(shape);
            }
        }
        std::print("\nto_possible_shapes:{}",result);
        return result;
    }
```

* I wrapped my head around this with my own naming!

  * connects_all_available is true if available is fully in shape edges
  * Shape fits if all its edges is either in available or in possible.

With one final optimization from Claude to use 'shape_edges' as const ref (to avoid copying)!

```cpp
            auto const& shape_edges = EDGES_OF.at(shape);
```

So far so GOOD?

* I now discover one downside of using an LLM to build an understanding!
* You always get an ANSWER, not a 'framing of the problem'.
* Like Claude told me what I should do next.
* But I failed to understand how that fit my current understanding and approach?

  * Like it told me to make to_candidate_edges to read the neighbors shape options instead of its character?
  * But maybe that makes sense when I get there?

STILL - The LLM:s are great search engines?!!

So where were we?

I deigned an to_start that initiates the grid-of-shape-options and the queue of singleton options.

```cpp
    using state_t = std::vector<std::vector<shapes_t>>; // Grid of shape options
    std::tuple<state_t,std::queue<vec_t>> to_start(Model const& model) {
        state_t state{};
        std::queue<vec_t> q{};
        size_t R = model.size();
        size_t C = (R>0)?model[0].size():0;
        for (size_t r=0;r<R;++r) {
            state.push_back({});
            for (size_t c=0;c<C;++c) {
                auto candidates = to_possible_shapes(to_candidate_edges({r,c},model));
                state.back().push_back(candidates);
                if (candidates.size()==1) q.push({r,c});
            }
        }
        std::print("\n{} {}",state,q);
        return {state,q};
    }
```

DARN! My to_candidate_edges totally IGNORES what is already the tile!

* I added so at least a '#' returns the empty set of edges.

```cpp
    edge_candidates_t to_candidate_edges(vec_t pos,Model const& model) {
        // ...
        if (model[r][c] == '#') return {};

```

But how do I now adapt so I KEEP shapes that are already on the grid?!!

My quick fix was a helper that made the filtering.

```cpp
    shapes_t to_possible_shapes(vec_t pos,Model const& model) {
        auto [r,c] = pos;
        auto shape = model[r][c];
        if (shape == '#') return {};
        if (shape != '.') return {shape};
        return to_possible_shapes(to_candidate_edges({r,c},model));
    }
```

My brain HURTS!

* But I learn a LOT!!

## 20261225

OK, Where are we?

* My program seems to throw an exception?
* Why?

OH! I have the 'old' design with google test executed on no input args?

```cpp
        if (argc == 1) {
            auto result = test::run_selected_tests(1);
            // ...

```

But my 'new' architecture feed the in.txt file name to the app.

```sh
./run.zsh in.txt
```

With my run-script just passing the args through.

```sh
cmake -S . -B build
cmake --build build && ./build/day_9 "$@"
```

OK. So should I keep the google tests?

* You know what? I kind-of think I should!
* I am in the mood to make my coding as lean and clean as possible!
* And adding google test is just to much hustle!
* And it puts me 'further' from the task at hand!

```cpp
int main(int argc,char* argv[]) {
    std::print("\n-------------------------------");
    std::print("\nHello from day {}",DAY);
    std::print("\n-------------------------------");
    std::print("\n\n");
    try {
        std::print("\nTEST:{}",test::run_selected_tests());
    }
    catch (std::string const& s) {
        std::print("\n{}",s);
    }
    catch (...) {
        std::print("ERROR: General Exception caught");
    }
    std::print("\nBYE!");
    return 0;

```

```cpp
    bool run_selected_tests() {
        bool result{};

        const std::string SELECTED_TEST{"test_driven_dev"};

        return result;      
    }
```

Now I can refactor my google tests into plain bool-returning functions?

I can simply take the macro-generated google test.

```cpp
    TEST(p1,parse_test_in) {
        std::istringstream in{test_in[0]};
        auto s = in_to_string(in);
        auto model = parse(1, s);
        print(model);
        std::println("");
    }
```

And just make it into a plain bool-returning function?

```cpp
    bool p1_parse_test_in() {
        bool result{};
        std::istringstream in{test_in[0]};
        auto s = in_to_string(in);
        auto model = parse(1, s);
        print(model);
        std::println("");
        return result;
    }
```

YES. No problems at all!

* So I did the same thing with all the other google test functions.

I refactored the class that setup the test fixture for previous TEST_F functions.

```cpp
    class P1Test  {
    public:

        std::vector<Model> model{};
        std::vector<Model> repaired{};

        void SetUp() {
            for (auto const& in_s : test_in) {
                std::istringstream in{in_s};
                // static so that it stays put while parsing on it with std::string_view
                auto s = in_to_string(in);
                model.push_back(parse(1, s));
            }
            for (auto const& in_s : expected_in) {
                std::istringstream in{in_s};
                // static so that it stays put while parsing on it with std::string_view
                auto s = in_to_string(in);
                repaired.push_back(parse(1, s));
            }
        }
    };
```

Then I could write my test cases to still use the fixture as-is.

```cpp
    bool P1Test_test_driven_dev() {
        P1Test tf{};
        tf.SetUp();
        if (to_print_time(tf.repaired[0]) != 290521) return false;
        if (to_print_time('J',25,2) != 26338) return false;
        if (to_print_time(tf.repaired[2]) != 50104) return false;
        return true;
    }
```

I now discover I am next to implement an actual 'solver'

```cpp
    bool run_selected_tests() {

        // if (not p1_parse_test_in()) return false;
        // if (not P1Test_test_driven_dev()) return false;
        if (not P1Test_solve_test_in_0()) return false;
        // if (not P1Test_solve_test_in_1()) return false;
        return true;      
    }
```

```text
-------------------------------
Hello from day 9
-------------------------------


solve_for: 6 x 6
answer:??,??
TEST:false
BYE!
```

I currently have no way of testing that my 'repair' results in the one expected in the examples?

* Should I refactor my code to have a 'to_repaired' function to tst separately?

YES.

```cpp
    Model to_repaired(Model const& broken) {
        Model result{};
        std::print("\nto_repaired");
        print(result);
        return result;
    }

    bool P1Test_solve_test_in_0() {
        P1Test tf{};
        tf.SetUp();
        if (to_repaired(tf.model[0]) != tf.repaired[0]) return false;
        // ...
  
```

I also fixed print to handle an empty model.

```cpp
void print(Model model) {
    for (auto const& row : model) {
        std::print("\n{}",row);
    }
    auto R = model.size();
    size_t C = R>0?model[0].size():0;
    std::print("\nR:{} x C:{}",R,C);
}
```

Ok, so what is our goal again?

* We are to repair traces.
* Each tile on the board is supposed to be an obstruction or a trace.
* And a trace is never a junction (it only connects one end to the next).

And, I assume a broken trace can't have been an obstruction before it broke?

* Also, we can't expect to be able to repair all broken traces?

So this is somewhat 'sudoku like?

* That is, we can make better and better guess the fewer 'unknowns' we have?

So we have an example to learn from.

```text
...#..
......
F...F.
L..7..
......
...#..
```

* First we see that all '.' are the ones to repair.
* The four corners must be 'corner traces'?

  * They have two ends that must connect to the board.
  * This is because two directions are outside the board (so can't be connection)?

From this we may speculate what our 'state' should be able to model?

* It should model the number of possible connections?

  * This middle trace has only one possible connection?

  ```text
  ###
  #.#
  ...
  ```

  * Does this mean it can't be a trace (we don't allow dead end traces)?

* Maybe it should be able to model possible shapes it can be?

  * The example shows this upper left corner can only be a 'F' shape'

  ```text
  ...       ->      F..
  ...               ...
  ```

  * The example shows the left of this obstruction must be shape '7'

  ```text
  ...#      ->      ..7#
  ....              ....
  ```

  * Because (2 possible that are left-and-down)

* AHA! We need to also model edges?

  * So we know 2 'edges' are possible (and the edges are LEFT and DOWN)

So we can combine this information into a list of possible edges?

Lets go through the examples and see if 'possible edges' is enough to guide us?

* The trace between 'F' and '7' must be a '-'

  * Because possible contains LEFT and RIGHT

  ```text
  F.7#
  ....
  ```

To get a feel for this problem I can now examine possible 'edges' for each broken tile?

* First make a model of all the broken tiles.
* Then generate 'possible edges' for these broken tiles.
* Log them so I can take a look?

I already get a hunch we will end up with a breadth first search with a priority queue?

* Breadth first because we 'repair' those we can to progress.
* Priority queue because we focus on those that can be repairable.

  * That is, we wait with tiles with to many unknowns.

But lets take this one small step at a time!

* Why not make a state with a broken tile position paired with a list of possible 'edges' to connect too?

Can we make this compile?

```cpp
    bool P1Test_solve_test_in_0() {
        P1Test tf{};
        tf.SetUp();
        if (to_possible(tf.model[0][0][0]) != possible_t{{'F'}}) return false;
        // ...
```

* That is, the upper left corner tile has only shape 'F' as possible.
* Do we need both a way to detect possible shapes as well as possible edges?

I think I will go with both?!

So can we make something like this compile?

```cpp
    bool P1Test_solve_test_in_0() {
        P1Test tf{};
        tf.SetUp();
        if (to_possible_edges(tf.model[0][0][0]) != possible_t{Edge::B,Edge::R}) return false;
        if (to_possible_shapes(to_possible_edges(tf.model[0][0][0])) != possible_t{{'F'}}) return false;
        // ...

```

A short time later I created this design.

```cpp
    enum class Edge {
         Unknown
        ,LEFT
        ,TOP
        ,RIGHT
        ,BOTTOM
        ,Undefined
    }; // Edge
    using edges_t = std::vector<Edge>;

    edges_t to_possible_edges(vec_t pos,Model const& model) {
        return edges_t{};
    }

    using shapes_t = std::vector<char>;

    shapes_t to_possible_shapes(edges_t const& edges) {
        return shapes_t{};
    }

    bool P1Test_solve_test_in_0() {
        P1Test tf{};
        tf.SetUp();
        if (to_possible_edges({0,0},tf.model[0]) != edges_t{Edge::BOTTOM,Edge::RIGHT}) return false;
        if (to_possible_shapes(to_possible_edges({0,0},tf.model[0])) != shapes_t{'F'}) return false;
        // ...

```

* to_possible_edges now takes the model and a position and returns possible edges
* to_possible_shapes takes edges and returns possible shapes.
* Shapes are still just the character 'F','L', ... representing the shape.
* Edges are a strongly typed enum with easy to read LEFT,RIGHT,TOP,BOTTOM for edges.

Now let's implement them!

I got this far and realized something!!

```cpp
    edges_t to_possible_edges(vec_t pos,Model const& model) {
        edges_t result{};
        auto const R = model.size();
        auto const C = (model.size()>0)?model[0].size():0; 
        auto [r,c] = pos;
        for (auto [dr,dc] : std::vector<vec_t>{{0,-1},{-1,0},{0,1},{1,0}}) {
            auto nr = r+dr;
            auto nc = c+dc;

            if (nr<0) continue;
            if (nc<0) continue;
            if (nr>=R) continue;
            if (nc>=C) continue;
            char ch = model[nr][nc];
            switch (ch) {
                case '#': continue;
                case '.': /* So which edge is this again? */ break;
                case 'F': /* Can we connect? */ break;
                // ...
            }

        }
        return result;
    }

```

* I need a way to map a direction to an Edge type!

  * If time in the direction of dr,dc is a '.' we may later be able to connect?

* I need a way to determine if I can connect to a neighboring shape!

  * So if I have a shape '-' to the left I may connect.
  * But if the shape to the left is 'J' I can NOT.

Hm... What are the operations and models I need to implement such logic? What questions do I need to answer?

* What edges is at direction dr,dc?
* What is the foreign Edge to my Edge?

  * That is, what is the adjacent edge to my LEFT edge?

* Does shape S have edge Edge?

  * So I can ask, does neighboring shape S have the edge foreign to my free edge?

I suppose there may be some primitives actually best suited for these operations?

* I know I implemented 'pipes' in day 12.
* With these I could model a shape as a pair of edges.
* Is this an efficient approach here?

OK, so lets try to not get smart right away shall we?

* What do I get if I just design what I need to ask the questions I need answered?

I decided on pre-defined constants for lookup-tables.

```cpp
    std::map<vec_t,Edge> EDGE_AT{
         {{-1,0},Edge::TOP}
        ,{{0,1},Edge::RIGHT}
        ,{{1,0},Edge::BOTTOM}
        ,{{0,-1},Edge::LEFT}
    };

    std::map<Edge,Edge> ADJACENT_TO{
          {Edge::LEFT,Edge::RIGHT}
         ,{Edge::TOP,Edge::BOTTOM}
         ,{Edge::RIGHT,Edge::LEFT}
         ,{Edge::BOTTOM,Edge::TOP}
    };

    std::map<char,std::set<Edge>> EDGES_OF{
         {'-',{Edge::LEFT,Edge::RIGHT}}
        ,{'|',{Edge::TOP,Edge::BOTTOM}}
        ,{'J',{Edge::LEFT,Edge::TOP}}
        ,{'L',{Edge::TOP,Edge::RIGHT}}
        ,{'7',{Edge::LEFT,Edge::BOTTOM}}
        ,{'F',{Edge::BOTTOM,Edge::RIGHT}}
    };
```

Then I could write my query function BUT also revealed another quirk!

```cpp
    edges_t to_possible_edges(vec_t pos,Model const& model) {
        edges_t result{};
        auto const R = model.size();
        auto const C = (model.size()>0)?model[0].size():0; 
        auto [r,c] = pos;
        for (auto [dr,dc] : std::array<vec_t,4>{{{0,-1},{-1,0},{0,1},{1,0}}}) {
            auto nr = r+dr;
            auto nc = c+dc;

            if (nr<0) continue;
            if (nc<0) continue;
            if (nr>=R) continue;
            if (nc>=C) continue;
            char neighbor = model[nr][nc];

            auto edge = EDGE_AT[{nr,nc}];
            switch (neighbor) {
                case '#': continue;
                case '.': 
                    result.push_back(EDGE_AT[{dr,dc}]);
                break;
                default:
                    if (EDGES_OF[neighbor].contains(ADJACENT_TO[edge])) {
                        result.push_back(edge);
                    }
                break;
                // ...
            }

        }
        return result;
    }
```

* For '.' neighbor I may IN TEH FUTURE be able to connect
* But for an actual shape I can only connect if the shape offers an edge in my direction!

So it seems we need to model two types of 'possible'?

* Known possible from neighbor shape offers an edge.
* Unknown possible from note yet known neighbor.

How and where do I handle this?

* So my to_possible_edges needs a semantic clarification?

  * Does it return both know possible and future possible edges?
  * Or does it only return 'weak' possible (to have client figure out if connection is possible)?

It seems we need to think about the solving process?

* If we by 'possible' we mean 'currently available' it does what it says?

So let's go with this to get our log and tests to pass so far?

DARN! I forgot that using my own strongly typed enums I break built in std::print!

```cpp
  // Fails for strongly typed enums in result!
  std::print("\nto_possible_edges: {}",result);
```

I now struggled through the rabbit hole of making a custom formatter 'work'.

```cpp
    template<>
    struct std::formatter<Edge> : std::formatter<std::string_view>
    {
        auto format(Edge e, std::format_context& ctx) const
        {
            std::string_view name;

            switch (e)
            {
                case Unknown:   name = "Unknown";   break;
                case LEFT:      name = "LEFT";      break;
                case TOP:       name = "TOP";       break;
                case RIGHT:     name = "RIGHT";     break;
                case BOTTOM:    name = "BOTTOM";    break;
                case Undefined: name = "Undefined"; break;
                default:        name = "??Edge??";   break;
            }

            return std::formatter<std::string_view>::format(name, ctx);
        }
    }; // std::formatter<Edge>
```

* First I got compiler error because I tried this in my namespace test.

  ```text
  [ 67%] Building CXX object CMakeFiles/day_9.dir/src/day_9.cpp.o
  /Users/kjell-olovhogdahl/Documents/GitHub/advent_of_code_2026/src/day_9.cpp:198:17: error: class template specialization of 'formatter' not in a namespace enclosing '__1'
    198 |     struct std::formatter<Edge> : std::formatter<std::string_view>
        |                 ^
  ...
  
  ```

  * The std::formatter can't be 'seen' from within my namespace test.

So I moved it to my global namespace.

* Now my compiler seem to complain I have no parser member?

```text
to deleted constructor of 'formatter<vector<Edge, allocator<Edge>>, char>'
   98 |       formatter<_Tp, _CharT> __f;
      |                              ^
...
/Applications/Xcode.app/Contents/Developer/Platforms/MacOSX.platform/Developer/SDKs/MacOSX.sdk/usr/include/c++/v1/__format/format_functions.h:99:28: error: no member named 'parse' in 'std::formatter<std::vector<Edge>>'
   99 |       __ctx.advance_to(__f.parse(__ctx));
...
```

Now even chatGPT was confused?

So I did my own detective work and found out the problem was the signature of 'format'.

```cpp
template<>
struct std::formatter<Edge> : std::formatter<string_view> {

    auto format(Edge e, auto& ctx) const {
        std::string_view name;

        switch (e)
        {
            case Edge::Unknown:   name = "Unknown"; break;
            case Edge::LEFT:      name = "LEFT"; break;
            case Edge::TOP:       name = "TOP"; break;
            case Edge::RIGHT:     name = "RIGHT"; break;
            case Edge::BOTTOM:    name = "BOTTOM"; break;
            case Edge::Undefined: name = "Undefined"; break;
            default:              name = "Invalid"; break;
        }

        return std::formatter<string_view>::format(name, ctx);
    }

};
```

* I needed the 'context' ctx to be auto& (NOT std::format_context&)?
* It DID work also if a made format an old-school template.

```cpp
    template <class FmtContext>
    auto format(Edge e, FmtContext& ctx) const {
```

GO FIGURE!!

* So chatGPT concluded it may be because we have to use the 'context' type of the underlying  std::formatter for string_view?

Now I could print out mu edges OK.

* I also made edges_t a set so I could use '!=' between two values in my test (and not bother with the ordering)

```cpp
    bool P1Test_solve_test_in_0() {
        P1Test tf{};
        tf.SetUp();
        if (to_possible_edges({0,0},tf.model[0]) != edges_t{Edge::BOTTOM,Edge::RIGHT}) return false;
        if (to_possible_shapes(to_possible_edges({0,0},tf.model[0])) != shapes_t{'F'}) return false;
        // ...
```

Now the first test PASSES and the second fails (not yet implemented)

```text
-------------------------------
Hello from day 9
-------------------------------


to_possible_edges: {"RIGHT", "BOTTOM"}
to_possible_edges: {"RIGHT", "BOTTOM"}
TEST:false
BYE!
```

OK, how can we implement to_possible_shapes?

```cpp
    shapes_t to_possible_shapes(edges_t const& edges) {
        shapes_t result{};
        std::map<char,edges_t> candidates{};
        for (auto edge : edges) {
            for (auto shape : SHAPES) {
                if (EDGES_OF[shape].contains(edge)) candidates[shape].insert(edge);
            }
        }
        for (auto candidate : candidates) {
            if (candidate.second.size() == 2) result.insert(candidate.first);
        }
        std::print("\nto_possible_shapes:{}",result);
        return result;
    }
```

Now my tests for possible according to example passes ok!

* I also used C++ if-statement statement-list option to print spacing new-lines between tests.

```cpp
    bool P1Test_solve_test_in_0() {
        P1Test tf{};
        tf.SetUp();
        if (std::print("\n\ntest:");to_possible_edges({0,0},tf.model[0]) != edges_t{Edge::BOTTOM,Edge::RIGHT}) return false;
        if (std::print("\n\ntest:");to_possible_shapes(to_possible_edges({0,0},tf.model[0])) != shapes_t{'F'}) return false;
        if (std::print("\n\ntest:");to_possible_shapes(to_possible_edges({0,2},tf.model[0])) != shapes_t{'7'}) return false;
        if (std::print("\n\ntest:");to_repaired(tf.model[0]) != tf.repaired[0]) return false;
        if (std::print("\n\ntest:");solve_for(1,tf.model[0]) != "290521") return false;
        return true;
    }
```

```text
-------------------------------
Hello from day 9
-------------------------------



test:
to_possible_edges: {"RIGHT", "BOTTOM"}

test:
to_possible_edges: {"RIGHT", "BOTTOM"}
to_possible_shapes:{'F'}

test:
to_possible_edges: {"LEFT", "BOTTOM"}
to_possible_shapes:{'7'}

test:
to_repaired
R:0 x C:0
TEST:false
BYE!
```

I think it works that it print false on failure and nothing on pass?

Now, can I also detect possible between two shapes?

* The tile between 'F' and '7' must be a '-'.

```text
F.7#
....
```

NO! My code can NOT handle this!

* I added the test for the example for (0,1) between 'F' and '7'.

```cpp
        // ...
        auto expected = tf.model[0];
        expected[0][0] = 'F';
        expected[0][2] = '7';
        if (std::print("\n\ntest:intermediate?");to_possible_shapes(to_possible_edges({0,1},expected)) != shapes_t{'-'}) return false;
        // ...

```

* But my to_possible_edges does not pick up on left and right possible edges.

```text
test:intermediate?
to_possible_edges: {"BOTTOM"}
to_possible_shapes:{}
TEST:false
```

OK, so I looked up edge with position instead of direction!

* So I fixed and also renamed look-up

```cpp
    edges_t to_possible_edges(vec_t pos,Model const& model) {

        // ...

        // auto edge = EDGE_AT[{nr,nc}]; WRONG
        auto edge = EDGE_IN_DIR[{dr,dc}];

        // ...
```

So now I get all the shape options.

```text
test:intermediate?
LEFT-RIGHT F->{"RIGHT", "BOTTOM"}
RIGHT-LEFT 7->{"LEFT", "BOTTOM"}
to_possible_edges: {"LEFT", "RIGHT", "BOTTOM"}
to_possible_shapes:{'-', '7', 'F'}
TEST:false
BYE!
```

So I somehow need to pick the one I now KNOW work.

* That is, I should not CARE that I may, in the future' connect to BOTTOM?

NO! That does not work.

* I identify the corners because it only have two edges to connect to.

  * And here we do NOT care if the neighbor is known or open for future shape?
  * Or DO we require the neighbor to be future defined?
  * NO, both works (as long as there is s shape that fits the connectable edges we are fine)

So what is 'new' is that we now have three connectable edges?

* But only two known connectable edges.
* We have three connectable edges (one future defined and two already known)

I am tempted to try to distinguish between 'future possible' and 'known available'?

* Then the corner shapes are defined because it has exactly two possible edges.
* So we have no options but to chose a trace that does the connection.

Now I feed my reasoning to chatGPT and it suggested something along the same lines.

* It suggests I should separate aspects of neighbor edges

  * Required: A connection must exist.
  * Possible: A connection may exist.
  * Forbidden: A connection cannot exist.

* But this is kind-of the opposite of how I thought about it until now?

  * The 'required' matches my 'known' (but looking from the neighbor to investigated tile)?
  * The 'possible' matches my 'future possible' from a not yet defined  neighbor '.'
  * The 'forbidden' matches a '#' neighbor.

Now I suppose from the rule that all traces are edge-to-edge (no junctions) that 'required' makes sense?

* A neighbor may 'require' that the tile we investigate DOES connect?
* While a '.' only offers a future connection.

Maybe our algorithm can be based on what neighbors requires from us?

* A '.' OFFERS a future connection (A TRUE possible)
* A shape REQUIRES a connection from its neighbors.

So what happens if I make to_possible_edges return two sets of edges?

* One set of 'may' connections?
* One set of 'required' connections?

I then should rename it to to_candidate_edges?

DARN! I made it work on the first try?

* I made the now named to_candidate_edges return a tuple of possible and required edges

```cpp
    using edge_candidates_t = std::tuple<edges_t,edges_t>; // possible,required
    edge_candidates_t to_candidate_edges(vec_t pos,Model const& model) {
        edges_t possible{};
        edges_t required{};
        auto const R = model.size();
        auto const C = (model.size()>0)?model[0].size():0; 
        auto [r,c] = pos;
        for (auto [dr,dc] : std::array<vec_t,4>{{{0,-1},{-1,0},{0,1},{1,0}}}) {
            auto nr = r+dr;
            auto nc = c+dc;

            if (nr<0) continue;
            if (nc<0) continue;
            if (nr>=R) continue;
            if (nc>=C) continue;
            char neighbor = model[nr][nc];

            // auto edge = EDGE_AT[{nr,nc}]; WRONG
            auto edge = EDGE_IN_DIR[{dr,dc}];
            switch (neighbor) {
                case '#': continue;
                case '.': 
                    possible.insert(EDGE_IN_DIR[{dr,dc}]);
                break;
                default:
                    std::print("\n{}-{} {}->{}",edge,ADJACENT_TO[edge],neighbor,EDGES_OF[neighbor]);
                    if (EDGES_OF[neighbor].contains(ADJACENT_TO[edge])) {
                        required.insert(edge);
                    }
                break;
                // ...
            }

        }
        edge_candidates_t result{possible,required};
        std::print("\nto_candidate_edges: {}",result);
        return result;
    }
```

* Then I made to_possible_shapes process both possible and required

```cpp
    shapes_t to_possible_shapes(edge_candidates_t const& edge_candidates) {
        shapes_t result{};
        std::map<char,std::pair<int,int>> candidates{};
        auto const& [possible,required] = edge_candidates;
        for (auto shape : SHAPES) {
            for (auto maybe_edge : possible) {
                if (EDGES_OF[shape].contains(maybe_edge)) ++candidates[shape].first;
            }
            for (auto must_edge : required) {
                if (EDGES_OF[shape].contains(must_edge)) ++candidates[shape].second;
            }
        }
        for (auto candidate : candidates) {
            auto [provided_count,required_count] = candidate.second;
            if (std::max(provided_count,required_count) == 2) result.insert(candidate.first);
        }
        std::print("\nto_possible_shapes:{}",result);
        return result;
    }
```

* It now counts possible and required separately for each shape.
* And a shape with exactly 2 possible OR required connections gets picked as 'possible'

Now I have not yet thought through if this is overkill?

* Will I ever get several candidates for a '.' tile?

YES! If a '.' is surrounded by ALL '.' it will in fact be possible to place any shape in there?

I also had a discussion with chatGPT but I felt it was confused?

I think I will sleep on it and see if and how I cab design an algorithm from what I have?

* My intuition is I may be able to use a priority queue based on possible shapes for a position?
* Then I can fill in those that can only be a single possible shape?
* Then iterate until I ran out of 'single possible shape' positions?

What I have to warp my head around is how to expand my search space?

* Do I expand to neighbors of the tile I 'repair'?
* Or do I place all tiles to repair on the queue and somehow make the priority queue reshuffle as their state gets updated?

I would actually be surprised if what worked?

* Surely the priority queue orders the inserted state on push (and not on pull)?
* Or if it does a search on pull, then I can make the queue reshuffle as I process tiles to repair?

## 20261209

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

{% endraw %}
