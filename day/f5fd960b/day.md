# --- Day 10: Icy Expanse ---

## 20261221

I think I have an understanding what I need to add to make the search 'cut through' the enormous search space.

* A 'pull' in the right direction!

This is basically what an A* does?

* The best pull is probably a trace of the distance to the goal on the grid.
* In that way the search can always guess on the next best try by picking the overall shortest distance to the goal.

But before I do that I want to try if a simple 'birds eye' distance may be enough? 

* The crudest 'nudge' could maybe be the manhattan distance to the goal?
* The next better one could be a pythagoras distance 'pull'?
* Finally, if none of those is enough to reduce the search space enough we go for the path-distance-trail?

So I imagine I can make the queue into a priority queue and play with the heuristic?

* It turned out to be a little convoluted to add a manhattan-distance-gravity but I think I managed.

```cpp
    auto vec_diff = [](vec_t lhs,vec_t rhs){
        return (lhs.first - rhs.first) + (lhs.second - rhs.second);
    };

    // Create a 'pull' for the priority queue
    auto gravity = [vec_diff,&end](state_t const& lhs,state_t const& rhs) -> bool {
        auto [lhs_pos,lhs_dist] = lhs;
        auto [rhs_pos,rhs_dist] = rhs;
        size_t lhs_heuristic{};
        size_t rhs_heuristic{};
        for (uint i=0;i<end.size();++i) {
            lhs_heuristic += vec_diff(end[i],lhs_pos[i]);
            rhs_heuristic += vec_diff(end[i],rhs_pos[i]);
        }
        return lhs < rhs;
    };
    using unvisited_t = std::vector<state_t>;
    std::priority_queue<state_t,unvisited_t,decltype(gravity)> q(gravity);

```

* The complexity is of course all indirections.
* And the assumption that the robots and the end positions line up pairwise.

OH! I see, I still have the algorithm to try longer and longer paths until we are 'there'?

* That is most certainly NOT what we want to use with our 'gravity guided' (A*) search?!

There also seems to be a bug in the code?

```text
1100001 next:([(5, 2), (5, 8), (3, 15), (5, 20), (5, 26), (5, 31), (3, 39), (5, 45), (5, 50), (3, 56), (5, 62), (1, 69)], 19)
```

* This means we are exploring x,y with y up to 69?!!
* But looking at the input..., OK, yes it is 72 wide so we are still on the grid OK.

Anyhow, I need to make the search simply continue until end!

So Now I removed the iteration on max_path.

* But now it terminates on the first reach of end.
* And this is NOT correct!
* We now need to exhaust the search space to know we have found the shortest path!

We simply remove the break in 'best?' check.

```cpp
    // There?
    if (at == end) {
        best = std::min(distance,best);
        std::print("\nEND {}",current);
        found = true;
        // break;
    }

```

And NOW we actually find teh correct number of robots for the example.

* But we are SLOW!!
* Either our 'gravity' does nothing to pull the search faster to end candidates?
* Or we have a bug in our algorithm?

Is there a way we can ensure our gravity at least has an impact?

* Well, I print the seen-count at the end.
* But this indicates a change if we do NOT count skipped (known to be worse) states?

Which I actually do!

```cpp
    if (distance > best) continue;

    // seen a better?
    if (seen.contains(at)) {
        auto seen_distance = seen[at];
        if (seen_distance < distance) continue; // skip / give up

    }
    seen[at] = distance;
```

So do we 'see' (explore) more states without our gravity?

* I wonder If I can 'disable' gravity by having it return true for any input?
* That may cause the priority queue to just pick any without any priority?
* Or does that disable its ability to sort the vector?
* Maybe I can disable the gravity by always returning false?

Hm... I asked chatGPT.

* It said we must ensure weak ordering.
* This seams to mean exactly one of a < b, a == b, or a > b must be true?
* So if my gravity always returns true this means a < b an a > b are BOTH true.
    * And a == b is always false (not a < b AND not a > b)
* But with gravity always returning false this becomes a valid weak ordering.
    * Then both a < b and a > b are false.
    * And consequently a == b always true (neither < nor > is true)

With my current gravity I get a log ending with 25 817 seen states (last three robot example).

```text
find:[(1, 1), (1, 9), (1, 17)] -> [(7, 7), (7, 15), (7, 23)] on 9 x 25
1 next:([(1, 1), (1, 9), (1, 17)], 0)
END ([(7, 7), (7, 15), (7, 23)], 60)
END ([(7, 7), (7, 15), (7, 23)], 59)
END ([(7, 7), (7, 15), (7, 23)], 58)
END ([(7, 7), (7, 15), (7, 23)], 57)
END ([(7, 7), (7, 15), (7, 23)], 56)
END ([(7, 7), (7, 15), (7, 23)], 55)
END ([(7, 7), (7, 15), (7, 23)], 54)
END ([(7, 7), (7, 15), (7, 23)], 53)
END ([(7, 7), (7, 15), (7, 23)], 52)
END ([(7, 7), (7, 15), (7, 23)], 51)
END ([(7, 7), (7, 15), (7, 23)], 50)
END ([(7, 7), (7, 15), (7, 23)], 45)
END ([(7, 7), (7, 15), (7, 23)], 44)
END ([(7, 7), (7, 15), (7, 23)], 43)
END ([(7, 7), (7, 15), (7, 23)], 42)
END ([(7, 7), (7, 15), (7, 23)], 41)
END ([(7, 7), (7, 15), (7, 23)], 40)
END ([(7, 7), (7, 15), (7, 23)], 39)
END ([(7, 7), (7, 15), (7, 23)], 38)
END ([(7, 7), (7, 15), (7, 23)], 37)
10001 next:([(7, 5), (3, 13), (4, 17)], 34)
END ([(7, 7), (7, 15), (7, 23)], 36)
END ([(7, 7), (7, 15), (7, 23)], 35)
20001 next:([(7, 6), (7, 9), (3, 22)], 34)
30001 next:([(5, 5), (7, 10), (3, 23)], 33)
40001 next:([(5, 6), (1, 11), (1, 22)], 29)
50001 next:([(5, 3), (4, 9), (1, 18)], 32)
60001 next:([(5, 5), (1, 11), (3, 17)], 25)
70001 next:([(5, 2), (2, 15), (2, 19)], 33)
80001 next:([(6, 1), (7, 13), (3, 19)], 33)
END ([(7, 7), (7, 15), (7, 23)], 34)
90001 next:([(5, 1), (1, 11), (4, 23)], 28)
100001 next:([(4, 1), (3, 15), (3, 22)], 35)
110001 next:([(7, 5), (3, 15), (3, 23)], 33)
120001 next:([(2, 1), (1, 9), (1, 22)], 26)
130001 next:([(2, 5), (3, 9), (4, 17)], 32)
140001 next:([(1, 6), (4, 9), (7, 21)], 35)
150001 next:([(1, 5), (7, 9), (7, 21)], 24)
160001 next:([(2, 5), (5, 12), (3, 19)], 32)
170001 next:([(3, 7), (5, 9), (7, 23)], 23)
180001 next:([(1, 5), (1, 12), (1, 18)], 32)
190001 next:([(3, 4), (3, 9), (7, 17)], 20)
200001 next:([(1, 3), (1, 10), (1, 22)], 18)
210001 next:([(3, 3), (5, 12), (1, 23)], 31)
220001 next:([(3, 1), (3, 12), (5, 21)], 34)
230001 next:([(1, 3), (3, 14), (3, 20)], 29)
240001 next:([(5, 2), (7, 15), (7, 23)], 34)
250001 next:([(5, 5), (5, 9), (1, 23)], 26)
260001 next:([(7, 1), (2, 9), (7, 17)], 17)
270001 next:([(5, 1), (3, 13), (7, 22)], 31)
seen:25817

result:34
```

With gravity always returning false my search NEVER ENDS?!

* So YES, it DOES have an effect after all!
* I wonder how the queue behaves?

    * Do we get a bfs or a dfs (oer something in between)?

```text
@:[(1, 1), (1, 9), (1, 17)] S:[(7, 7), (7, 15), (7, 23)]

find:[(1, 1), (1, 9), (1, 17)] -> [(7, 7), (7, 15), (7, 23)] on 9 x 25
1 next:([(1, 1), (1, 9), (1, 17)], 0)
10001 next:([(2, 1), (1, 9), (1, 18)], 748)
20001 next:([(1, 6), (7, 15), (2, 19)], 876)
30001 next:([(6, 1), (1, 13), (1, 18)], 997)
40001 next:([(7, 4), (1, 12), (1, 19)], 980)
50001 next:([(4, 1), (3, 9), (7, 19)], 980)
60001 next:([(6, 1), (1, 12), (1, 17)], 968)
70001 next:([(1, 7), (1, 12), (7, 23)], 948)
80001 next:([(2, 7), (1, 11), (1, 18)], 943)
90001 next:([(1, 1), (1, 9), (4, 17)], 939)
100001 next:([(7, 7), (2, 9), (6, 17)], 950)
110001 next:([(1, 1), (2, 9), (7, 17)], 935)
120001 next:([(7, 4), (1, 13), (3, 21)], 946)
130001 next:([(3, 4), (7, 10), (7, 21)], 932)
140001 next:([(6, 1), (7, 9), (1, 18)], 873)
150001 next:([(7, 4), (1, 12), (6, 17)], 925)
160001 next:([(6, 5), (1, 12), (7, 18)], 920)
170001 next:([(1, 1), (4, 9), (7, 19)], 908)
180001 next:([(2, 3), (7, 12), (7, 19)], 874)
190001 next:([(2, 7), (6, 9), (3, 17)], 874)
200001 next:([(5, 6), (1, 12), (1, 17)], 911)
210001 next:([(5, 1), (1, 15), (4, 17)], 862)
```

I wonder if this is now equal to a search using an ordinary queue?

* I chnged to using an std::deque with push and pop front (a DFS)
* With an ordinary queue it also NEVER ENDS!

```text
@:[(1, 1), (1, 9), (1, 17)] S:[(7, 7), (7, 15), (7, 23)]

find:[(1, 1), (1, 9), (1, 17)] -> [(7, 7), (7, 15), (7, 23)] on 9 x 25
1 next:([(1, 1), (1, 9), (1, 17)], 0)
10001 next:([(7, 4), (1, 11), (3, 19)], 6654)
20001 next:([(7, 4), (7, 10), (1, 22)], 8578)
30001 next:([(5, 2), (7, 10), (6, 17)], 8541)
40001 next:([(1, 7), (3, 9), (2, 17)], 8531)
50001 next:([(6, 1), (5, 9), (1, 17)], 8527)
60001 next:([(7, 6), (7, 11), (3, 20)], 8526)
70001 next:([(7, 7), (7, 10), (3, 19)], 8507)
80001 next:([(1, 5), (5, 12), (5, 17)], 8486)
90001 next:([(3, 5), (7, 11), (2, 19)], 8455)
100001 next:([(6, 1), (7, 13), (1, 20)], 8455)
110001 next:([(7, 6), (6, 9), (1, 18)], 8442)
120001 next:([(7, 1), (7, 11), (2, 17)], 8433)
130001 next:([(7, 1), (7, 13), (2, 17)], 8421)
140001 next:([(7, 7), (5, 15), (7, 18)], 8416)
150001 next:([(2, 1), (7, 10), (7, 18)], 8401)
160001 next:([(3, 1), (3, 15), (7, 17)], 8397)
170001 next:([(7, 5), (5, 11), (4, 17)], 8383)
180001 next:([(1, 5), (7, 9), (7, 17)], 8398)
190001 next:([(2, 3), (5, 12), (5, 17)], 8377)
200001 next:([(1, 1), (4, 9), (3, 17)], 8367)
...
```

I wonder if a normal queue for BFS would behave?

```cpp
        // ...
        std::queue<state_t> q{};
        while (q.size() > 0) {
            auto current = q.front(); q.pop();

            // ...

                    // Explore
                    q.push({
                        next
                        ,distance+1
                    });

```

* WOW! Now it finishes quickly!

```text
@:[(1, 1), (1, 9), (1, 17)] S:[(7, 7), (7, 15), (7, 23)]

find:[(1, 1), (1, 9), (1, 17)] -> [(7, 7), (7, 15), (7, 23)] on 9 x 25
1 next:([(1, 1), (1, 9), (1, 17)], 0)
10001 next:([(5, 5), (6, 9), (3, 22)], 21)
20001 next:([(5, 5), (6, 15), (6, 17)], 29)
END ([(7, 7), (7, 15), (7, 23)], 34)
seen:25673

result:34
```

I am still a little confused?

* On the example the plain dfs is the quickest.
* On the real input it still never ends.
    * Or rather, I don't have time to wait...
* But what do we have with a priority queue?
    * It seems we then have a guided BFS?
    * Or is it now a DFS as it always picks 'best' candidates first?
    * But then, this also seems like 'Dijkstra' (which is a BFS)?

So I now have a chance to gain some intuition about these search algorithms?

I asked chatGPT and got possibly valuable answers.

* But I also got overwhelmed!
* But I picked up one clue about at least three ways to explore.
    * Breath first search (always explore all in frontier. I effect flood-fill-like search)
    * Depth first search (suites mazes that limits 'beam-search' down corridors with back-tracking from dead ends)
    * Best first search (Like Dijkstra for step dependant cost or A* with a heuristic 'guess' about how far end is)

I realize some things now.

* I have to remove my Dijsktra from the search!

    * For one all steps cost 1 (Dijkstra adds nothing for search where all steps cost are equal)
    * Secondly, we don't know what the best step is!
    * So Dijkstra invariant 'we always pick known-best as next to explore' is impossible!

* I need to hone in on an A* like search

    * Which was my understanding already when I began above!
    * Now A* is a 'best first guess' guided algorithm.
    * So it is not a pure DFS, nor a BFS.

* We then use the 'gravity' to 'pull' the search down the most promising paths first.
* If we do this successfully we will 'cut through' to at least one path to the end.
* And once we have done that we can prune further searches from exploring longer paths than the one found.
* Now our algorithm can explore better and better paths until the search space is exhausted.

So that is the plan.

* First I remove the 'Dijkstra-mechanism' that server no purpose.

    * I remove the 'tracked' look-up for best-book-keeping

    ```cpp
        // std::map<vecs_t,std::tuple<size_t,vecs_t>> tracked{}; // dijkstra pos -> distance,prev
        // tracked[start] = std::make_tuple(
        //     std::numeric_limits<size_t>::max()
        //     ,vecs_t{}
        // );

    ```

    * Then I do not need to manage it

    ```cpp
        // // expand tracked
        // if (not tracked.contains(next)) {
        //     // init
        //     tracked[next] = std::make_tuple(
        //         std::numeric_limits<size_t>::max() 
        //         ,vecs_t{}
        //     );
        // }

    ```    

    * And we remove the Dijsktra way of picking what to explore

    ```cpp
        // // Better?
        // auto& entry = tracked[next];
        // auto& [best,prev] = entry; // refs for in-place mutation below
        // if (distance < best) {
        //     best = distance; // mutate ref
        //     prev = at; // mutate ref

        //     // std::print("\n{} <- {} tracked:{}",next,at,entry);

        //     // Explore
        //     q.push({
        //         next
        //         ,distance+1
        //     });

        // }

    ```    

Now I wan tto take the time to grasp how to think about picking what to explore?

* For one it seems I could be tempted to just queue any reachable?

    * And then have the priority queue do the picking for us?

* Or actually use our 'seen best' to determine what is actually worth it?

Now I got confused and tried to push only 'better?'.

```cpp
                // Potential?
                if (seen.contains(next)) {
                    if (distance + 1 < seen[next]) {
                        q.push({
                            next
                            ,distance+1
                        });
                    } 
                }

```

But this does not work of course!

* We will only push if we seen it before but we have a better candidate.
* So I added a filter or else push as new candidate

```cpp
    // Potential?
    if (seen.contains(next) and (seen[next] < distance+1)) continue;
    q.push({
        next
        ,distance+1
    });
```

This works but is still slow.

```text
...
380001 next:([(5, 6), (5, 11), (7, 23)], 32)
390001 next:([(3, 1), (4, 11), (5, 20)], 32)
400001 next:([(7, 6), (6, 15), (3, 21)], 33)
410001 next:([(5, 6), (7, 15), (3, 20)], 33)
420001 next:([(6, 5), (5, 12), (6, 21)], 33)
430001 next:([(4, 1), (1, 15), (1, 23)], 33)
END ([(7, 7), (7, 15), (7, 23)], 34)
END ([(7, 7), (7, 15), (7, 23)], 34)
440001 next:([(1, 7), (5, 15), (3, 20)], 34)
END ([(7, 7), (7, 15), (7, 23)], 34)
END ([(7, 7), (7, 15), (7, 23)], 34)
END ([(7, 7), (7, 15), (7, 23)], 34)
END ([(7, 7), (7, 15), (7, 23)], 34)
450001 next:([(5, 6), (3, 12), (5, 21)], 34)
460001 next:([(7, 5), (1, 9), (6, 21)], 34)
END ([(7, 7), (7, 15), (7, 23)], 35)
END ([(7, 7), (7, 15), (7, 23)], 35)
470001 next:([(5, 6), (3, 11), (5, 21)], 35)
480001 next:([(7, 5), (5, 11), (5, 20)], 35)
seen:25673

result:34
```

* Now this is worse than pure DFS?
* NO! Before I had a Dijsktra guided search!

    * So now I removed the Dijsktra mechanism I no longer have any 'gravity' (guide)
    * So in fact - what I see is now PURE DFS!

OK, This is instructive!

* I can now take the time and prune out the multiple finds of paths with the same length!
* AS soon as I have found a 34 step long path I can explore only 33 step and shorter paths!
* Now it seems more efficient to actually not push such candidates?

    * I currently have a discard for seen < distance+1
    * So if we have seen 34 we actually don't push candidates with same or longer distances!

```cpp
    if (seen.contains(next) and (seen[next] < distance+1)) continue;
```

AHA! The reason we still see candidates with longer paths is because we already have them on the queue!

* So we need to prune stale candidates also!
* Currently I check for end and then prune afterwards

```cpp
            auto [at,distance] = current;

            // There?
            if (at == end) {
                best = std::min(distance,best);
                std::print("\nEND {}",current);
                found = true;
            }

            if (distance > best) continue;

```

* But we should prune before the end-check
* And we should also only log what we actually explore (log after pruning)

```cpp
            auto [at,distance] = current;
            if (distance > best) continue;

            if (loop_count++ % 10000 == 0) std::print("\n{} next:{}",loop_count,current);

```

Now we see no log of candidates with longer paths after one is found.

```text
...
410001 next:([(5, 6), (7, 15), (3, 20)], 33)
420001 next:([(6, 5), (5, 12), (6, 21)], 33)
430001 next:([(4, 1), (1, 15), (1, 23)], 33)
END ([(7, 7), (7, 15), (7, 23)], 34)
END ([(7, 7), (7, 15), (7, 23)], 34)
440001 next:([(1, 7), (5, 15), (3, 20)], 34)
END ([(7, 7), (7, 15), (7, 23)], 34)
END ([(7, 7), (7, 15), (7, 23)], 34)
END ([(7, 7), (7, 15), (7, 23)], 34)
END ([(7, 7), (7, 15), (7, 23)], 34)
450001 next:([(5, 6), (3, 12), (5, 21)], 34)
460001 next:([(7, 5), (1, 9), (6, 21)], 34)
seen:25673
```

* But we still find END with the same distance as ones we already found.

How is that possible?

* First 'next' in the log is confusing?
* I think I want 'next' to be used for pushed candidates (NOT current from queue)

With some tweaking of logging it now reads better?

```text
...
410001 ([(5, 6), (7, 15), (3, 20)], 33)
420001 ([(6, 5), (5, 12), (6, 21)], 33)
430001 ([(4, 1), (1, 15), (1, 23)], 33)
433084 END ([(7, 7), (7, 15), (7, 23)], 34)
436659 END ([(7, 7), (7, 15), (7, 23)], 34)
440001 ([(1, 7), (5, 15), (3, 20)], 34)
442908 END ([(7, 7), (7, 15), (7, 23)], 34)
443535 END ([(7, 7), (7, 15), (7, 23)], 34)
445026 END ([(7, 7), (7, 15), (7, 23)], 34)
445064 END ([(7, 7), (7, 15), (7, 23)], 34)
450001 ([(5, 6), (3, 12), (5, 21)], 34)
460001 ([(7, 5), (1, 9), (6, 21)], 34)
seen:25673

result:34
```

So now, why do we reach END on the same distance several time?

* So I have a single best variable to keep track of current best.
* I do not use seen for this?

AHA. I do not check for 'seen a better?' until AFTER checking for end.

* So I should move the seen-check together with the best-check cut-off?

```cpp
    // seen a better?
    if (distance > best) continue;
    if (seen.contains(at)) {
        auto seen_distance = seen[at];
        if (distance > seen_distance) continue; // discard
    }
    seen[at] = distance;
```

Now I have some ideas on how I should do this?

* As I only want ANY best path I can prune on >= best.

    * And YES - that shortened the search GREATLY!

    ```text
    find:[(1, 1), (1, 9), (1, 17)] -> [(7, 7), (7, 15), (7, 23)] on 9 x 25
    1 ([(1, 1), (1, 9), (1, 17)], 0)
    10001 ([(5, 5), (7, 9), (3, 22)], 21)
    20001 ([(7, 6), (7, 15), (7, 18)], 29)
    25225 END ([(7, 7), (7, 15), (7, 23)], 34)
    seen:25225

    result:34
    ```

    * Now we have seen roughly as many as before?
    * But it seems we actually now totally cut of the search space when we found 34?
    * But this could be due to the design of the example?

How dows this now behave on the input?

* Remember, I still have a pure DFS (No gravity to guide the search!)
* AND YES - we still don't cut through on the real input!

But this is GOOD! I am getting a feel for how this works!

## 20261210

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

Now for part 2 ALL robots react at the same time to the same instruction!

* Every robot move if they can.
* We are looking for the fewest instructions to broadcast to get ALL robots in their shelter!

So in a way we have something that behaves like [Swedish BRIO marble labyrinth game](https://en.wikipedia.org/wiki/Labyrinth_(marble_game))?

* The whole board can be tilted left, right, up, down.
* A marble rolls by gravity as allowed to by the labyrinth walls.

Only, we have three 'marbles' (robots') in play at the same time!

Ok, maybe that does not help. Still, an interesting reflection I think.

OH NO! I see a mistake from part 1!

* I have mixed robots for shelters!

```cpp
    if (region[r][c] == '@') shelters.push_back(std::make_pair(r,c));
    if (region[r][c] == 'S') robots.push_back(std::make_pair(r,c));
```

* Now for part 1 this had no effect.
* I am not sure if it will have any effect on part 2
    
    * On the one hand it is the same best-path forward as backwards?
    * On the other hand, if the possible choices starts out few, then ...
    * Hm, NO I imagine we will not cut of exploring dead-ends regardless of if we arrive there early or late?
    * We still cut off only for path that are longer then current best.
    * On the other hand, my current search is a dfs (push back and pop front)!
    * So as soon as we have one path, then dead-ends may be avoided when they get longer than the one we have found.

* So given we use a dfs for part 2, does it matter if we go robot-to-shelter or teh reverse?

I got the idea to see if the log size changes for different configurations of part 1?

* If I fix so I identify robots and shelters as define I get 4535 lines of log
* If I keep the mix-up (in effect searching from shelter to robot) I get 5137 lines of log?!
* If I keep the mixup (search in reverse) and do a bfs (push and pop front) I get 4173 lines of log
* If I then fix to search robot to shelter as defined with bfs (push and pop front) I get 4150 lines of log

So something changes (larger search space going in reverse?)!

* AND: bfs in the correct order produces the shortest log!
* Does this matter?

OK, I will leave these thoughts there for now. If I get into problems in part 2 I know I can tweak these details?!

Can we use dijkstra dfs also for part 2? What needs to change?

* We need to change visited to the combination of all robot positions at once.

    * Only then do we now we have 'been is the same state' before.

* We need to expand the steps to take to the union of all robots possible steps.
* We still count the number of steps as 'distance'

I suppose we can just go for it and see how it behaves?

What can we reuse (or refactor out) from part 1?

* The mechanism to generate 'next' positions to explore stays the same for a robot.

    * So we can factor that out into a helper function and re-use.
    * The design of the dijkstra can be reused (but with changed 'position' and next mechanism)

OH! Maybe I need to change less that I imagined?

* In part 2 the 'position' is the tuple of the robots positions.
* This makes 'next' for part 2 to become the union of the steps the robots can take

    * Oh! Each robot can go in a different set of optional steps.
    * But then, false alarm - A right step is a right step the same time for all robots (no permutation of step combinations allowed).

Do I dare to refactor part 1 dijkstra to swap out what changes for part 2?

* It could be a good exercise?
* It could also be another of my urge to be 'fancy' which turns into a mess?

You know what?

* It is better if I first get part 2 to work.
* THEN - refactor that to also work for part 1?

As it turns out I feel part 2 dijkstra so far seems to be quite similar to part 1?

* First I initiated solve_robots (based on solve robot) that takes vecs_t insetad of vec_t

    ```cpp
        using vecs_t = std::vector<vec_t>;
        auto solve_robots = [](auto const& region,vecs_t robots,vecs_t shelters) -> size_t {

    ```

    * That is, the aggregation of robot positions instead of a single robot position.

* The initiation (setup) of dijkstra now gets almost too simple?

    ```cpp
            // ...

            auto start = robots;
            auto end = shelters;

            std::print("\n{} -> {}",start,end);
            std::map<vecs_t,std::tuple<size_t,vecs_t>> tracked{}; // dijkstra pos -> distance,prev
            tracked[start] = std::make_tuple(
                std::numeric_limits<size_t>::max()
                ,vecs_t{}
            );
            using state_t = std::tuple<vecs_t,size_t>; // pos,distance
            std::deque<state_t> q{};
            q.push_back(std::make_tuple(start,0)); // at start traveled 0 steps
            std::set<vecs_t> visited{};

            // ...

    ```

    * It is basically part 1 but using vecs_t instead of vec_t?

    Now the next mechanism requires some careful thinking.

    * We can take a step in a direction if AT LEAST ONE robot can take the step.
    * But we then also must NOT step the robots that can NOT take the step (blocked for that step)

    * I came up with the following 

    ```cpp
        auto vecs_neighbors = [](auto const& region,vecs_t at) -> std::vector<vecs_t> {
        std::vector<vecs_t> result{};

        // explore steps
        for (auto step : DPS) {
            auto [dx,dy] = step;

            auto next = at; // default no step possible

            // step those possible
            for (int i=0;i<at.size();++i) {

                auto [x,y] = at[i];

                auto nx = x+dx;
                auto ny = y+dy;

                auto ch = region[nx][ny];

                if (ch == '#') continue;

                // valid step candidate from at[i]
                next[i] = std::make_pair(nx,ny);

            }

            if (next != at) result.push_back(next); // a step was possible

        }

        std::print("\nnext:{}",result);

        return result;
    }; // vecs_neighbors

    ```

    * The trick is to NOT generate a candidate where no robot was able to step.
    * My quick solution to this was to check for a change before pushing.

I now implemented a naive dijkstra that did NOT find the 21 step shortest path for the first example.

```cpp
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

            // visited?
            if (visited.contains(at)) continue;
            visited.insert(at);

            // Explore
            for (auto next : vecs_neighbors(region,at)) {

                // expand tracked
                if (not tracked.contains(next)) {
                    // init
                    tracked[next] = std::make_tuple(
                        std::numeric_limits<size_t>::max() 
                        ,vecs_t{}
                    );
                }

                // Better?
                auto& entry = tracked[next];
                auto& [best,prev] = entry; // refs for in-place mutation below
                if (distance < best) {
                    best = distance; // mutate ref
                    prev = at; // mutate ref

                    std::print("\n{} <- {} tracked:{}",next,at,entry);

                    // Explore
                    q.push_front({
                        next
                        ,distance+1
                    });
                }
            }
        } // while q

```

Now when I think about this a little bit I realize I have the wrong 'visited'!

* When we step the three robots in tandem we can come to the same 'position' with different distances!
* So we can't give up just because the robots are in a position combination we have seen.
* We must also check if we came there with a distance we have seen.

It seems we should protect against back-tracking while still allow for a better path to a position we have visited?

OK, now I am in this situation again where I simply can'ät grasp how the algorithm explores the search space!

* At the end of the loop I print how many member seen has.
* And it says 681.
* The strange thing is that this does NOT change  if I remove the seen-check!
* What is going on!

OH WAIT!

* I break the first time I reach end!
* But I can't do that! I may very well end up there using a really BAD path!

So I actually should exhaust all paths that still has a chance to get to end with a shorter path?

* So I change the seen-mechanism so I allow coming back through a shorter path (skip worse paths)

```cpp
        std::map<vecs_t,size_t> seen{}; // pos -> distance
        // while q

            // ...

            // seen a better?
            if (seen.contains(at)) continue;
            seen[at] = distance;

```

* And I actually remove the break on reaching end?

No! I cant actually remove it.

* I need to record the 'best so far'

```cpp
    // There?
    if (at == end) {
        result = std::min(distance,result);
        std::print("\nEND {}",current);
    }
```

I logged this and I actually find END only once?!! WHY?

* It must mean I ignore paths that are in fact better?

Now I expect I well never end if I remove the check for seen?

* YES. If I remove the seen-check I never end.
* This makes sense as I then allow coming back to the same state over and over.

WAIT! I have another safe break.

* Maybe we can come up with a path length limit that is just FOR SURE to large?
* Can we hope for the manhattan distance start to end?
* Or limit to the heigh+width of the region?

OK, I still get result=0 But looking into the log I see that now we actually DO find the 21 step length path!

* But I see a bug in my code!

```cpp
    size_t result{0};

    // ...

    // while q

        // ...

        // There?
        if (at == end) {
            result = std::min(distance,result);
            std::print("\nEND {}",current);
        }

        // // seen a better?
        // if (seen.contains(at)) continue;
        seen[at] = distance;
        if (distance > INVALID_PATH_LENGTH) continue; // Give up on evidently to long path

```

* I set result to 0 and then compare if distance to found END is better!
* *SIGH* This is not the first time...
* So I renamed and initiated to max size_t to be able to reduce it while we go

```cpp
        size_t best{std::numeric_limits<size_t>::max()};
        // ...
        size_t INVALID_PATH_LENGTH = X*Y;

        // while q

            // There?
            if (at == end) {
                best = std::min(distance,best);
                std::print("\nEND {}",current);
            }

            // // seen a better?
            // if (seen.contains(at)) continue;
            seen[at] = distance;
            if (distance > INVALID_PATH_LENGTH) continue; // Give up on evidently to long path

```

But now our search space is way TOO LARGE.

* So how can we reduce it even more.
* We use a hard coded confinement on length X*Y = 7*19 = 133
* While we KNOW in the first example the shortest path is 21.
* What can be a 'safe' limit?

Or, what now happens if I put back the back-trace confinement on seen distance?

* I tried to skip when same pos but longer path.
* I also tried skipping paths already longer than a best found

```cpp
    if (distance > best) continue;

    // seen a better?
    if (seen.contains(at)) {
        auto seen_distance = seen[at];
        if (seen_distance < distance) continue; // skip / give up

    }
    seen[at] = distance;

```

But STILL nothing reduces the search space!

* What am I missing?
 What happens if I change to a dfs?

 * Then maybe I can by pure luck fund a best early and thus drastically further searching then on? 

 WAIT! I already have a dfs (push and pop front)!

 * Is this why my skip based on best has no effect?
 * It grows teeth only after the first best is found!

 So will a bfs work better?

 OH my! YES!!

 It now manages to solve all three regions in the example.

 BUT: It still never ends on the real input.

 * WHat more ways to reduce the search space can I imagine?
 * Can I memoize something?
 * Can I throw more threads on it?
    * Could be a fun exercise if nothing else?
* Do I dare to lower the max path length cut-off?

First I want to change the logging to I can inspect the processing of the real input.

```cpp
        size_t loop_count{};
        while (q.size() > 0) {
            auto current = q.front();
            q.pop_front();

            if (loop_count++ % 10000 == 0) std::print("\n{} next:{}",best,current);
            // ...
```

* I can now see that as soon as one best is found the speed up is dramatic!
* A Problem is that only the first region of the real input finds a best in a reasonable time.
* So for the example our current pruning relies on finding a best and the finish quickly from there.
* And a bfs on the example took a very long time finding any best.

You know what? If I look at the real input I start to wonder?

* Is it in fact so that all path to S only go left and down?

Let'ä take a gamble!

NO. That did not work.

* ANd in hindsight how could it have?
* We are combining all the robots into an aggregate.
* ANd that aggregate needs to try and move in all directions even if for a single robot left and rights would be enough.

OK, what else?

Maybe I can iterate over longer and longer cut offs?

* I can loop over longer and longer max length and make the dijkstra set a found flag and break on its first hit on end?

This works but I need to also change the way we search.

* Now we should dare the bfs again.
* A reduction on max path may allow us to flood-fill our way to end in reasonable time?

OK, it works on the example.

* But it still takes just too long time to find any path to end.
* So coming up from below does not solve the problem of the huge search space!

I wonder if this problem would benefit from some heuristics on how we search?

* Would some A-star approach work?
* It is not evident how we could know what steps to 'prefer' when we move the convoluted robot-herd around?

WAIT!

* We may be able to transform the maze into 'steps' of the corridors?
* If a robot is at the entrance of a corridor it will have to pass the whole corridor until it can make a new turn! 

How hard would it be to locate all junctions?

* AHA! Junctions are where you can go in more than two directions?
* So what we can do is to pre-calculate the shortest paths between junctions.
* Then make a graph with edges weighted with the distance between junctions.

Now we are to find the best way to 'step' between junctions until all robots are at their shelter junction!
