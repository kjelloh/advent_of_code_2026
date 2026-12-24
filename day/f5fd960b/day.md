# --- Day 10: Icy Expanse ---

## 20261224

OK. Time to apply the known best path for each robot to navigate the constellation through the maze!

* Can I reuse the best-path algorithm from part 1?
* Well, almost?
* I used a Dijkstra so it generates shortest distance to each reachable position.
* But we want a map of shortest distance to the target.

So maybe it is better to just hand-roll a new one for part 2?

* We actually only need a flood-fill end-to-start (and all reachable).

So I am still not satisfied with how to 'talk about' this simple flood fill

* I named the result type to_end_map_t (to mirror the aim to create a map for distance to shelter for each gris position.
* But I find my code a bit to wordy?
* Still, it seems to work?

```cpp
    to_end_map_t flood_fill(auto const& region,vec_t start,vec_t end) {
        size_t R = region.size();
        size_t C = region[0].size();
        to_end_map_t best{};
        using state_t = std::tuple<vec_t,size_t>; // map pos -> distance traveled
        best[start] = 0;
        std::deque<state_t> q{};
        q.push_front({start,0});
        while (q.size() > 0) {
            auto current = q.front();
            q.pop_front();
            auto [at,distance] = current;
            auto [r,c] = at;

            // End?
            if (at == end) {
                std::print("\nEND:{} {}",at,distance);
                break;
            }

            // Explore
            for (auto dp : DPS) {
                auto [dr,dc] = dp;
                auto nr = r + dr;
                auto nc = c + dc;
                vec_t next{nr,nc};

                // Valid?
                if (nr<0) continue;
                if (nc<0) continue;
                if (nr>=R) continue;
                if (nc>=C) continue;
                if (region[nr][nc] == '#') continue;

                // New?
                size_t next_distance = distance+1;
                auto iter = best.find(next);
                if (iter == best.end()) {
                    q.push_front({next,next_distance});
                    best[next] = next_distance;
                }
            }
        }

        return best;
    }
```

And I can start my robot constellation search with creating this map for all three shelters.

```cpp
    auto solve_robots = [](auto const& region,vecs_t robots,vecs_t shelters) -> size_t {

        to_end_map_t to_end_map{};
        for (uint i=0;i<shelters.size();++i) {
            auto map = flood_fill(region,shelters[i],robots[i]);
            to_end_map.insert(map.begin(),map.end());
        }

        // ...

```

WAIT!

* I need to map also all dead ends!
* Now I break when I have flood filled to the robot.
* But to guide my constellation search I need distances for all grid positions!

```cpp
            // // End?
            // if (at == end) {
            //     std::print("\nEND:{} {}",at,distance);
            //     break;
            // }

```

OK. Now I can look up the known distance to the shelter at any position.

* We can use this knowledge to prune harder?

```cpp
    size_t min_to_end = std::accumulate(
        next.begin()
        ,next.end()
        ,size_t{std::numeric_limits<size_t>::max()}
        ,[to_end_map](auto acc,auto pos){
            acc = std::max(acc,to_end_map.at(pos));
            return acc;
        }
    );
        
    // Potential?
    auto iter = seen.find(next);
    if (     (next_distance + min_to_end >= best) // already worse than current best
            or (iter != seen.end() and next_distance >= iter->second) // Already worse than already seen
        ) {
        ++discarded;
        continue;
    }
```

* So I use the distance to end for the robot that is furthest away.
* We should not be able to beat that for the whole constellation?

BUT - Now my search is MUCH SLOWER!

```text
...
9733 40001 137169 96134 ([(7, 4), (5, 11), (3, 21)], 30)
10678 45588 156547 109967 END ([(7, 7), (7, 15), (7, 23)], 34)
11888 50001 171673 120668 ([(7, 1), (3, 9), (6, 23)], 28)
...
25671 150001 515753 365577 ([(7, 4), (4, 9), (7, 18)], 17)
seen:25838 elapsed:15559806500ns

result:34
```

WHY?

* Now    elapsed:15 559 806 500ns
* Before elapsed:98 598 786 667ns

AHA! We ARE BETTER in fact!

* Now:    explored: 150001 generated:  515753 :discarded: 365577
* Before: explored:2690001 generated:10006632 :discarded:7315597
* We actually now generate MUCH fewer candidates!

How do we do on the real input?

```text
...
358648 2160001 8061217 5871056 ([(4, 3), (1, 10), (6, 21), (7, 27)], 25)
358973 2170001 8098025 5898940 ([(7, 2), (5, 15), (4, 23), (3, 29)], 24)
359007 2175957 8120433 5915365 END ([(7, 7), (7, 15), (7, 23), (7, 31)], 25)
359007 2180001 8135363 5926122 ([(5, 7), (3, 14), (3, 22), (7, 29)], 24)
...
450076 3100001 11530709 8429624 ([(7, 2), (3, 14), (5, 23), (1, 29)], 21)
seen:450351 elapsed:421257207708ns

result:25
```

Still MUCH TO SLOW!!

* We now use robots sum of manhattan distance to the shelter as gravity.
* My intuition tells me this causes us to explore all constellation to get out of 'pockets'?
* That is, manhattan distance pull is diagonal (robot to the left and shelter to the right).
* But the maze may call for going up and then down.
* Which would go against the pull?
* It seems our state behaves like water gravitating to shelter(s)?
* So to find a down-then-up we need to overflow such 'pockets'?
* And this forces us to explore WAY TOO MANY constellations!

SO now we add the final touch!

* We gravitate to follow the known best path for the robots.
* We can do this by gravitating to the lowest sum of robots remaining distance?

WAIT!

* I have had a BUG in my gravity ALL ALONG!
* I compare the states (NOT THE HEURISTICS!!)

```cpp
        // Create a 'pull' for the priority queue
        auto manhattan_gravity = [vec_diff,&end](state_t const& lhs,state_t const& rhs) -> bool {
            auto [lhs_pos,lhs_dist] = lhs;
            auto [rhs_pos,rhs_dist] = rhs;
            size_t lhs_heuristic{};
            size_t rhs_heuristic{};
            for (uint i=0;i<end.size();++i) {
                lhs_heuristic += vec_diff(end[i],lhs_pos[i]);
                rhs_heuristic += vec_diff(end[i],rhs_pos[i]);
            }
            return lhs < rhs; // BUG!! Should return lhs_heuristic < rhs_heuristic!
        };
```

Just to get a taste of how 'good' the manhattan-distance-pull could actually be, lets fix this first!

* NOTE: Never did chatGPT tell me I had an error in my gravity?!
* Maybe I never provided it?

I asked chatGPT now and got to know even MORE problems with my gravity!

* First charGPT DID find the bug that I did NOT compare the heuristics.
* Then it also told me I compare the WRONG WAY AROUND!

    * The priority queue assumes a greater-than '>' comparator!
    * TYPICAL me to assume it took the same comparator as sort?!!

* Then chatGPT also though I was to harsh to use the sum?

    * It said that given all robots may in fact be able to move in tandem.
    * A more optimistic heuristic would be the max distance of any robot?

Lets first correct the two bugs.

```cpp
        // Create a 'pull' for the priority queue
        auto manhattan_gravity = [vec_diff,&end](state_t const& lhs,state_t const& rhs) -> bool {
            auto [lhs_pos,lhs_dist] = lhs;
            auto [rhs_pos,rhs_dist] = rhs;
            size_t lhs_heuristic{};
            size_t rhs_heuristic{};
            for (uint i=0;i<end.size();++i) {
                lhs_heuristic += vec_diff(end[i],lhs_pos[i]);
                rhs_heuristic += vec_diff(end[i],rhs_pos[i]);
            }
            return lhs_heuristic > rhs_heuristic;
        };

```

Now we can observe what happens to our three robot example?

```text
...
17124 100001 344118 243076 ([(7, 3), (1, 12), (3, 22)], 32)
17418 102686 353197 249545 END ([(7, 7), (7, 15), (7, 23)], 34)
18063 110001 378595 267877 ([(7, 1), (7, 15), (3, 17)], 32)
...
26012 230001 791592 561480 ([(2, 3), (7, 11), (2, 19)], 15)
seen:26016 elapsed:23123222000ns

result:34
```

* Now:    explored:230001 generated:791592 discarded:561480
* Before: explored:150001 generated:515753 discarded:365577
* Now:    seen:26016 elapsed:23 123 222 000ns
* Before: seen:25838 elapsed:15 559 806 500ns

WHAT! This is MUCH WORSE?!

I now got some valuable suggestions from chatGPT.

* It confirms my gravity is now the actual manhattan distance applied correctly.
* But it turns out my bug caused a BETTER search!

So applying an ACTUAL manhattan distance pull is NOT a good gravity for this puzzle!

* With my bug we prioritized LARGER states (larger row, then column, then distance)
* Somehow this worked better?

OK, too complicated to dig into now.

I think I now want to try what I think is the correct solution?

* I want the 'gravity' to pull towards the known best path.
* I can first try the sum?
* Then compare with pulling towards the longest best path?

    * Is there a different?
    * If so, is it better?
    * If so, why?

```cpp
        auto shortest_path_gravity = [&to_end_map](state_t const& lhs,state_t const& rhs) -> bool {
            auto [lhs_pos,lhs_distance] = lhs;
            auto [rhs_pos,rhs_distance] = rhs;
            size_t lhs_heuristic{};
            size_t rhs_heuristic{};
            for (uint i=0;i<lhs_pos.size();++i) {
                lhs_heuristic += lhs_distance + to_end_map.at(lhs_pos[i]);
                rhs_heuristic += rhs_distance + to_end_map.at(rhs_pos[i]);
            }
            return lhs_heuristic > rhs_heuristic;
        };
        auto gravity = shortest_path_gravity;
```

This SIGNIFICANTLY shortens the search!

```text
find:[(1, 1), (1, 9), (1, 17)] -> [(7, 7), (7, 15), (7, 23)] on 9 x 25
0 1 0 0 ([(1, 1), (1, 9), (1, 17)], 0)
12053 10001 34382 22252 ([(7, 5), (5, 9), (7, 17)], 20)
13016 10903 37509 24398 END ([(7, 7), (7, 15), (7, 23)], 34)
21667 20001 68829 47124 ([(3, 3), (3, 14), (3, 20)], 29)
seen:25673 elapsed:2826338542ns

result:34
```

But om the real input we still don't cut off enough of the search space!

```text
find:[(1, 1), (1, 9), (1, 17), (1, 25)] -> [(7, 7), (7, 15), (7, 23), (7, 31)] on 9 x 33
0 1 0 0 ([(1, 1), (1, 9), (1, 17), (1, 25)], 0)
17032 10001 36241 19005 ([(7, 5), (3, 15), (1, 17), (5, 29)], 18)
31968 20001 73027 40680 ([(6, 1), (2, 11), (3, 19), (6, 25)], 13)
34491 21775 79559 44651 END ([(7, 7), (7, 15), (7, 23), (7, 31)], 25)
45781 30001 109918 63622 ([(7, 5), (3, 15), (2, 19), (7, 25)], 17)
...
```

* So it now finds the best path 25 almost immediately!
* But then it continues to explore more candidates without really getting anywhere?
* Maybe it is my 'stale?' check that is to dismissive?

```cpp
    // Stale?
    auto iter = seen.find(at);
    if (iter != seen.end() and (distance != iter->second)) {
        ++discarded;
        continue;
    } 
```

* Maybe I should update the seen for the path when I find a path to end?

OK, AGAIN chatGPT pointed out a bug in by gravity function.

* I sum the traveled distance of the constellation once per robot when adding the remaining distance to end!

```cpp
        auto shortest_path_gravity = [&to_end_map](state_t const& lhs,state_t const& rhs) -> bool {
            auto [lhs_pos,lhs_distance] = lhs;
            auto [rhs_pos,rhs_distance] = rhs;
            size_t lhs_heuristic = lhs_distance;
            size_t rhs_heuristic = rhs_distance;
            for (uint i=0;i<lhs_pos.size();++i) {
                lhs_heuristic +=  to_end_map.at(lhs_pos[i]);
                rhs_heuristic +=  to_end_map.at(rhs_pos[i]);
            }
            return lhs_heuristic > rhs_heuristic;
        };

```

BUT - This made my search WORSE!

```text
find:[(1, 1), (1, 9), (1, 17), (1, 25)] -> [(7, 7), (7, 15), (7, 23), (7, 31)] on 9 x 33
0 1 0 0 ([(1, 1), (1, 9), (1, 17), (1, 25)], 0)
110 37 125 15 END ([(7, 7), (7, 15), (7, 23), (7, 31)], 29)
150 56 188 36 END ([(7, 7), (7, 15), (7, 23), (7, 31)], 28)
208 102 345 120 END ([(7, 7), (7, 15), (7, 23), (7, 31)], 27)
221 132 448 179 END ([(7, 7), (7, 15), (7, 23), (7, 31)], 26)
9047 10001 36941 24115 ([(7, 7), (1, 13), (2, 19), (7, 29)], 20)
14247 20001 74241 49751 ([(5, 6), (2, 13), (1, 20), (6, 29)], 25)
18899 25926 96140 65368 END ([(7, 7), (7, 15), (7, 23), (7, 31)], 25)
...
```

* Before: 34491 21775 79559 44651 END ([(7, 7), (7, 15), (7, 23), (7, 31)], 25)
* After:  18899 25926 96140 65368 END ([(7, 7), (7, 15), (7, 23), (7, 31)], 25)

WOW! I did it AGAIN!!

* I mirror what I need to do to make parts work together!
* Now I find the max robot remaining by init to MAX!
* I must of course init to zero!!

```cpp
    size_t min_to_end = std::accumulate(
        next.begin()
        ,next.end()
        ,size_t{std::numeric_limits<size_t>::max()}
        ,[to_end_map](auto acc,auto pos){
            acc = std::max(acc,to_end_map.at(pos));
            return acc;
        }
    );
    auto iter = seen.find(next);
    if (     (next_distance + min_to_end >= best) // already worse than current best
            or (iter != seen.end() and next_distance >= iter->second) // Already worse than already seen
        ) {
        ++discarded;
        continue;
    }

```

* It is the NAMING 'min_to_end' that affected me!
* I want to check for  (distance + optimistic remaining) greater than any best.
* I think I rename it to optimistic_to_end?

```cpp
    size_t optimistic_to_end = std::accumulate(
        next.begin()
        ,next.end()
        ,size_t{0}
        ,[to_end_map](auto acc,auto pos){
            acc = std::max(acc,to_end_map.at(pos));
            return acc;
        }
    );
        
    // Potential?
    auto iter = seen.find(next);
    if (     (next_distance + optimistic_to_end >= best) // already worse than current best
            or (iter != seen.end() and next_distance >= iter->second) // Already worse than already seen
        ) {
        ++discarded;
        continue;
    }
```

I tried it on the real input.

* And now my search handles robot constellations of over three and up to ten on fairly small grids quite fast.
* But it takes FOREVER on a large grid with only two robots.

```text
...
25449 158160 483219 323208 END ([(47, 47), (47, 95)], 526)
25449 158375 483856 323659 END ([(47, 47), (47, 95)], 525)
25449 160001 488788 326907 ([(33, 35), (45, 79)], 471)
25449 170001 519171 347431 ([(7, 23), (35, 61)], 258)
28961 180001 549770 369155 ([(16, 25), (31, 69)], 272)
29906 190001 580186 389175 ([(25, 35), (40, 65)], 452)
32119 200001 610549 409749 ([(20, 25), (30, 63)], 287)
35137 210001 640799 429724 ([(29, 25), (31, 59)], 299)
35486 220001 671066 449543 ([(18, 43), (34, 63)], 420)
35824 230001 701093 469548 ([(17, 29), (30, 63)], 325)
36196 240001 731196 489383 ([(22, 29), (27, 61)], 317)
38467 247424 753744 504663 END ([(47, 47), (47, 95)], 524)
38467 250001 761554 509908 ([(9, 41), (45, 72)], 371)
38513 260001 792053 530390 ([(19, 27), (27, 65)], 280)
38632 270001 822237 550256 ([(25, 43), (33, 67)], 392)
39286 280001 852296 570240 ([(15, 24), (42, 69)], 271)
39286 280935 855232 572053 END ([(47, 47), (47, 95)], 523)
39286 281150 855869 572504 END ([(47, 47), (47, 95)], 522)
39286 290001 882805 590698 ([(22, 27), (38, 61)], 294)
39286 300001 913218 610661 ([(18, 35), (39, 63)], 433)
39286 310001 943098 630800 ([(25, 21), (28, 61)], 276)
40644 318329 968503 648076 END ([(47, 47), (47, 95)], 521)
40656 319935 973380 651302 END ([(47, 47), (47, 95)], 520)
...
```

I find this strange?

* Where can it get stuck on a large grid with only two robots?
* Can I tweak my priority (gravity) to work better on large-grid-few-robots?
* Because it seems obvious the problem is not pruning?
* It finds shorter and shorter paths.
* Only VERY inefficient? 

I wonder if we may be better of to have the robot that has the longest remaining path pull the constellation?

* Now we prefer to explore robot constellations with the best sum of remaining distance to end.
* We should be able to try to have the robot with the longest remaining path do the pulling?
* Or even maybe the robot with the shortest remaining path?
* But then we 'tear the constellation apart'?

From the example we see the proposed best path is to keep the constellation fairly together?

* It allows the right robot to wander of to the right.
* But this also allows for the middle robot to move to its down-corridor.

Maybe I have misunderstood solutions I watched?

* Pulling the constellation to best path for each robot may NOT be a good strategy?
* WAIT! It worked reasonable well for the real input EXCEPT for the large grid!

So is there an ingredient we can add?

* So it still navigates the real input well for small-grid-many-robots?
* But enhances the large-grid-two-robots case?

I now tried to use a heuristic that had the furthest away robot to the pull.

```cpp
    auto shortest_path_gravity = [&to_end_map](state_t const& lhs,state_t const& rhs) -> bool {
        auto [lhs_pos,lhs_distance] = lhs;
        auto [rhs_pos,rhs_distance] = rhs;
        size_t lhs_heuristic = lhs_distance;
        size_t rhs_heuristic = rhs_distance;
        size_t max_lhs{};
        size_t max_rhs{};
        for (uint i=0;i<lhs_pos.size();++i) {
            // lhs_heuristic +=  to_end_map.at(lhs_pos[i]);
            // rhs_heuristic +=  to_end_map.at(rhs_pos[i]);
            max_lhs = std::max(max_lhs,to_end_map.at(lhs_pos[i]));
            max_rhs = std::max(max_rhs,to_end_map.at(rhs_pos[i]));

        }
        lhs_heuristic += max_lhs;
        rhs_heuristic += max_rhs;
        return lhs_heuristic > rhs_heuristic;
    };
```

It now DOES find an answer for the full input!

* It is stills SLOW on the large two-robot grid.
* But I get the correct answer!

It is still opaque to me how I can understand why the change had this effect?

## 20261223

I get a hunch I have actually not understood A* very deep?

* I imagined it was a 'gravity guided' search?
* Which I still think it is.
* But now I also realize it may also come with a neat way to cut down the search space?

    * Like it should use a heuristic to optimistically estimate remaining distance to end?
    * So if we can define a distance that we KNOW is larger than any best distance?
    * Then we can cut of the search when we have no way to reach end within that distance?

Now A* seems to call this an 'optimistic total distance' which confuses me?

* I would have thought we want our estimate to be pessimistic?
* In that we must be sure the actual best distance is for sure BETTER.
* This allows us to cut of a candidate that just can't be the best.
* So why call it an optimistic estimate? 
* The reasoning seems to be something like this.

    * Suppose we found one total distance start to end to be 20 steps.
    * Suppose we have traveled 15 steps abd estimate the best distance to the target to be 8.
    * Then we can not do better that 15 + 8 = 23 steps.
    * This is already more than teh found 20 step path.

OK, So the reason we want an 'optimistic' estimate is to know when we can't beat a found path length!

* We want to cut of alternatives that can't beat a found path start-to-end.
* Thus we need an optimistic estimate to KNOW any path to end from where we are is LONGER.
* With this we can safely give up when our optimistic estimate is worse than any best known one.

So my confusion stems from cutting off before we know any best distance and when we have at least path found?

It seems chatGPT agrees with me here?

* We want the estimate used for picking nest estimates 'best' to be pessimistic!

    * In this way we are sure to explore ones that can be 'best'.

* But we want the estimate used to give up to be optimistic!

    * In this way we can discard candidates and be suer the one we keep contains the 'best'

Now question is if A* then requires different estimates for exploring and for pruning the search space?

* It seems a normal A* use the same heuristic in both cases?

    * It estimates the nest most promising based on 'paid + remains estimate'
    * Once at least one is found it prunes any 'paid + remains estimate' that can't beat the known.

So we will have time to get back to this when I tweak my search for this puzzle.

* Now I first want to make 'seen' covert what is in and what goes in to the queue.

I now updated explore to look up next in seen only once +öus add queued ones to seen.

```cpp
            // Explore
            for (auto next : vecs_neighbors(region,at)) {
                ++generated;
                auto next_distance = distance +1;

 
                // Potential?
                auto iter = seen.find(next);
                if (iter != seen.end() and (next_distance >= iter->second)) {
                    ++discarded;
                    continue;
                }
                q.push({
                     next
                    ,next_distance
                });
                seen[next] = next_distance;

            }

```

But now my search terminates almost immediately and finds NOTHING!

* I think this is because I still have the seen check also after popping a candidate from the queue?

```cpp
        while (q.size() > 0) {
            auto current = q.top(); q.pop();
            // auto current = q.front(); q.pop();

            auto [at,distance] = current;

            // seen a better?
            if (distance >= best) continue;
            if (seen.contains(at)) {
                auto seen_distance = seen[at];
                if (distance >= seen_distance) {
                    ++discarded;
                    continue; // discard
                }
            }
            seen[at] = distance;
            // ...
```

* But this does NOT work anymore as we already 'seen' all we put on the queue!

I removed the main loop check for seen.

* BUT Now my search is MUCH WORSE!

```text
...
11953 240001 824845 568204 ([(5, 1), (6, 15), (7, 17)], 32)
12361 250001 859634 593198 ([(6, 1), (5, 13), (1, 20)], 51)
12540 257336 884675 610451 END ([(7, 7), (7, 15), (7, 23)], 34)
12582 260001 893765 616751 ([(6, 1), (5, 9), (7, 19)], 32)
13023 270001 928017 640108 ([(7, 1), (3, 14), (3, 23)], 66)
13244 280001 963526 664924 ([(5, 1), (3, 15), (4, 17)], 33)
13444 290001 997412 689509 ([(6, 1), (3, 9), (5, 23)], 61)
14023 300001 1031725 713679 ([(6, 1), (1, 11), (4, 17)], 109)
...
```

* AHA! We now longer prune those with distance larger than known best!

So if we have a best we can safely ignore pushing worse candidates to the queue (Now need to explore those)

```cpp
                // Potential?
                auto iter = seen.find(next);
                if (          (iter != seen.end()) 
                          and (     (next_distance >= iter->second)
                                 or (best <= iter->second))) {
                    ++discarded;
                    continue;
                }
```

But now my search does NOT find the 34 step path anymore?!!

```text
find:[(1, 1), (1, 9), (1, 17)] -> [(7, 7), (7, 15), (7, 23)] on 9 x 25
0 1 0 0 ([(1, 1), (1, 9), (1, 17)], 0)
1005 5053 16861 9116 END ([(7, 7), (7, 15), (7, 23)], 60)
2448 10001 34167 19908 ([(7, 6), (5, 11), (5, 23)], 39)
4199 20001 68923 43204 ([(7, 4), (5, 9), (5, 19)], 44)
5520 30001 103796 65890 ([(7, 4), (7, 10), (1, 21)], 35)
6770 40001 138754 89637 ([(6, 3), (5, 13), (3, 22)], 56)
7851 50001 172537 113862 ([(5, 7), (7, 10), (6, 23)], 63)
9372 60001 206298 138920 ([(5, 5), (5, 15), (7, 17)], 28)
9759 70001 239493 164398 ([(7, 6), (5, 9), (1, 21)], 29)
10552 80001 273441 188020 ([(6, 3), (3, 15), (7, 18)], 45)
11707 90001 308363 212682 ([(6, 1), (6, 9), (2, 19)], 36)
12618 100001 343328 237929 ([(7, 1), (6, 9), (3, 21)], 41)
14577 110001 378482 263119 ([(4, 1), (5, 9), (1, 19)], 46)
15800 120001 413284 289051 ([(3, 1), (2, 9), (1, 18)], 53)
17878 130001 447825 312087 ([(3, 5), (4, 9), (1, 18)], 74)
21344 140001 482314 334584 ([(3, 4), (3, 11), (7, 22)], 33)
26380 150001 516358 360259 ([(1, 3), (1, 9), (3, 20)], 31)
27502 160001 551290 387291 ([(5, 3), (5, 9), (6, 21)], 35)
27539 170001 585957 415215 ([(5, 2), (6, 9), (3, 22)], 22)
27578 180001 620139 440115 ([(6, 5), (4, 9), (1, 21)], 25)
seen:27578 elapsed:4362574541ns

result:60
```

* So why does my prune now discard the 34 step path to the end?

WOW! I am really BAD at this!

* The seen[next] is only the best seen SO FAR!
* This is irrelevant for what our current next may enable us to find.

We need to be careful what we prune!

* We can prune a next that is already worse than a known best.
* And We can prune a next that is a more costly way to reach seen!

```cpp
    // Potential?
    auto iter = seen.find(next);
    if (     (next_distance >= best) // already worse than current best
            or (iter != seen.end() and next_distance >= iter->second) // Already worse than already seen
        ) {
        ++discarded;
        continue;
    }
```

Now the search works again.

* But we have NOT improved the search space at all!

```text
...
24924 210001 723531 512795 ([(7, 5), (7, 10), (2, 19)], 23)
24973 220001 757763 537249 ([(2, 1), (1, 9), (6, 21)], 22)
seen:25293 elapsed:5463361750ns

result:34
```

* From  20261221 we had...

```text
...
24867 250001 861012 560502 ([(5, 3), (1, 9), (6, 17)], 22)
25252 260001 894924 586290 ([(1, 1), (1, 9), (1, 21)], 18)
seen:25269 elapsed:10509179708ns

result:34
```

But I now understand I still need to prune 'stale' candidates from the queue!

* So even if we now 'see' what is on the queue.
* We still have the situation that a candidate may have gone stale while waiting in the queue!
* It is stale if the distance it carries is still the best seen distance.

```cpp
        while (q.size() > 0) {
            auto current = q.top(); q.pop();
            // auto current = q.front(); q.pop();

            auto [at,distance] = current;

            // Stale?
            auto iter = seen.find(at);
            if (iter != seen.end() and (distance != iter->second)) {
                ++discarded;
                continue;
            } 
            // ...
```

* But we still explore 25293 constellations.

```text
find:[(1, 1), (1, 9), (1, 17)] -> [(7, 7), (7, 15), (7, 23)] on 9 x 25
0 1 0 0 ([(1, 1), (1, 9), (1, 17)], 0)
1005 2122 7031 4017 END ([(7, 7), (7, 15), (7, 23)], 51)
1084 2209 7326 4199 END ([(7, 7), (7, 15), (7, 23)], 50)
1354 2586 8617 5018 END ([(7, 7), (7, 15), (7, 23)], 45)
1383 2612 8700 5046 END ([(7, 7), (7, 15), (7, 23)], 44)
1400 2642 8802 5094 END ([(7, 7), (7, 15), (7, 23)], 43)
1418 2675 8920 5153 END ([(7, 7), (7, 15), (7, 23)], 42)
1440 2710 9044 5214 END ([(7, 7), (7, 15), (7, 23)], 41)
1453 2758 9207 5283 END ([(7, 7), (7, 15), (7, 23)], 40)
1482 2843 9501 5401 END ([(7, 7), (7, 15), (7, 23)], 39)
1520 2896 9680 5475 END ([(7, 7), (7, 15), (7, 23)], 38)
1799 3550 11930 7147 END ([(7, 7), (7, 15), (7, 23)], 37)
2283 4829 16430 10221 END ([(7, 7), (7, 15), (7, 23)], 36)
2283 4874 16581 10316 END ([(7, 7), (7, 15), (7, 23)], 35)
4425 10001 34333 23223 ([(6, 3), (6, 13), (1, 23)], 31)
7137 20001 68456 47656 ([(6, 5), (1, 13), (3, 20)], 27)
8292 30001 102766 71912 ([(7, 4), (7, 11), (3, 22)], 31)
9784 40001 137163 96081 ([(5, 3), (7, 13), (3, 22)], 27)
10328 42139 144631 101570 END ([(7, 7), (7, 15), (7, 23)], 34)
12106 50001 171725 120651 ([(7, 1), (3, 15), (1, 21)], 30)
15150 60001 206659 144573 ([(3, 5), (7, 9), (1, 18)], 28)
18508 70001 240833 168122 ([(1, 6), (7, 10), (1, 19)], 30)
20770 80001 274895 192656 ([(1, 6), (3, 14), (1, 20)], 29)
21700 90001 308813 217090 ([(2, 3), (1, 13), (2, 17)], 17)
22910 100001 342926 241341 ([(1, 3), (4, 11), (6, 17)], 26)
24027 110001 377873 266709 ([(1, 3), (3, 12), (1, 17)], 25)
24861 120001 412314 291805 ([(5, 5), (6, 13), (3, 22)], 25)
24943 130001 446944 316650 ([(5, 6), (5, 9), (6, 23)], 24)
25102 140001 481365 341188 ([(6, 5), (1, 12), (7, 18)], 19)
seen:25293 elapsed:3884457750ns

result:34
```

* Before we spent 5463361750ns
* Now we spend    3884457750ns

WOW! These algorithm are a MYSTERY!

* How can we explore the same count of constellations but to it FASTER?

AHA! I now still count all candidates PUSHED but I now DISCARD MORE OF THEM?!

* Now I    explore:140001, generate:481365 and discard:341188
* Before I explore:220001, generate:757763 and discard:537249
* That is actually quite an improvement?!

On the real input I now get:

```text
...
320931 1920001 7165824 5223055 ([(3, 3), (1, 9), (1, 23), (6, 27)], 24)
321041 1927144 7192369 5242746 END ([(7, 7), (7, 15), (7, 23), (7, 31)], 25)
321041 1930001 7202961 5250320 ([(7, 4), (4, 9), (1, 17), (7, 31)], 23)
...
410174 2690001 10006632 7315597 ([(4, 1), (1, 13), (5, 20), (1, 29)], 12)
seen:410723 elapsed:98598786667ns
```

Where we before had (pure DFS):

```text
...
330001 ([(3, 3), (7, 11), (1, 18), (5, 31)], 25)
331227 END ([(7, 7), (7, 15), (7, 23), (7, 31)], 25)
seen:331227 elapsed:7145270167ns

result:25
```

AHA! It was pure luck with our DFS!

* It terminates on the first reach of END and it happened to be the best one!
* While our new search finds better and better paths to end.
* And also our new one must keep searching to exhaust search space to know it found the best one!

Now I imagine some next steps.

* I can try and add an estimate of what the best remaining distance can be.
    * And then prune if this can't beat current best.
    * Or maybe even give up on a remaining that just CAN'T be the best?
    * This latter would enable us to prune even before we found even one?
    * But then, what could possible be a safe estimate given we navigate a constellation through a maze?
    * Is there even possible to define such an estimate for our case?
* I can make the gravity pull along the known best path for each robot?
    * It seems this is the design others have applied to this puzzle?

AHA! We DO have an optimistic remaining distance!

* We can't beat the shortest remaining distance for ONE robot!
* We can be SURE the remaining distance for the robot constellation is at BEST the remaining for one robot.
* In fact, it can at BEST be the remaining for the robot with the longest remaining best distance!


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

And NOW we actually find teh correct number of robots for the third region three robot example.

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

So now, what happens if we apply some 'gravity' to guide our search?

* But first some harder pruning of next candidates?
* It seems I can discard also candidates with the same distnace as one I already seen?

```cpp
    if (seen.contains(next) and (seen[next] <= next_distance)) continue;
    // if (seen.contains(next) and (seen[next] < next_distance)) continue;
```

Now this did NOTHING to the example.

* I think I need to start timing the search to get more info on the effects of any change?
* OK. I see now visible difference on the example between pruning on > or on >=.
* On real input first region: 
    * elapsed:7101816500ns (>=)
    * elapsed:7108409292ns (>=)
    * elapsed:7100968250ns (>)

No, this has no significant impact between pruning on > or >=?

OK, now engage gravity-guided search.

* I engaged manhattan gravity through priority queue and this was WORSE!

```text
16525 END ([(7, 7), (7, 15), (7, 23)], 36)
16568 END ([(7, 7), (7, 15), (7, 23)], 35)
20001 ([(7, 4), (1, 10), (1, 17)], 30)
30001 ([(5, 6), (6, 13), (1, 19)], 32)
40001 ([(5, 7), (3, 13), (1, 23)], 31)
50001 ([(7, 3), (1, 12), (2, 17)], 32)
60001 ([(5, 6), (6, 9), (4, 23)], 30)
70001 ([(5, 2), (2, 15), (7, 18)], 29)
80001 ([(5, 1), (6, 13), (3, 23)], 31)
83378 END ([(7, 7), (7, 15), (7, 23)], 34)
90001 ([(7, 1), (2, 9), (1, 21)], 29)
100001 ([(5, 1), (1, 13), (4, 23)], 23)
110001 ([(6, 3), (6, 9), (3, 21)], 22)
120001 ([(3, 3), (7, 9), (6, 23)], 20)
130001 ([(3, 3), (5, 12), (7, 17)], 33)
140001 ([(1, 6), (6, 13), (1, 20)], 29)
150001 ([(3, 3), (5, 11), (7, 17)], 33)
160001 ([(3, 4), (6, 9), (5, 21)], 28)
170001 ([(1, 6), (1, 12), (3, 21)], 12)
180001 ([(2, 3), (3, 9), (1, 22)], 19)
190001 ([(1, 3), (1, 10), (1, 19)], 26)
200001 ([(2, 3), (3, 9), (1, 20)], 11)
210001 ([(7, 3), (5, 11), (7, 23)], 33)
220001 ([(3, 4), (3, 11), (1, 23)], 30)
230001 ([(7, 5), (6, 13), (3, 20)], 27)
240001 ([(5, 1), (1, 11), (1, 20)], 15)
250001 ([(5, 3), (1, 9), (6, 17)], 22)
260001 ([(1, 1), (1, 9), (1, 21)], 18)
seen:25269 elapsed:10196649708ns

result:34
```

The things seems to be that now it takes LONGER to fund the 34 length one?

* I imagine it may be due to the construction of the example?
* What now happens to the real input first section?

NO! Much much worse!

* What was the best path for the first section again?
    * 25
* With pure DFS I can find it in reasonable time.

```text
...
270001 ([(6, 7), (1, 10), (2, 21), (5, 29)], 24)
280001 ([(1, 1), (4, 15), (1, 23), (5, 29)], 24)
290001 ([(5, 6), (3, 14), (2, 23), (2, 31)], 24)
300001 ([(5, 3), (7, 12), (3, 23), (3, 26)], 24)
310001 ([(5, 6), (5, 12), (2, 21), (5, 25)], 25)
320001 ([(7, 7), (5, 15), (6, 21), (5, 31)], 25)
330001 ([(3, 3), (7, 11), (1, 18), (5, 31)], 25)
331227 END ([(7, 7), (7, 15), (7, 23), (7, 31)], 25)
seen:331227 elapsed:7145270167ns

result:25
```

But with my manhattan-guided search I seem to get lost in quite long dead ends?

```text
@:[(1, 1), (1, 9), (1, 17), (1, 25)] S:[(7, 7), (7, 15), (7, 23), (7, 31)]

find:[(1, 1), (1, 9), (1, 17), (1, 25)] -> [(7, 7), (7, 15), (7, 23), (7, 31)] on 9 x 33
1 ([(1, 1), (1, 9), (1, 17), (1, 25)], 0)
10001 ([(7, 6), (5, 15), (2, 23), (1, 26)], 51)
20001 ([(7, 6), (5, 14), (5, 20), (7, 28)], 49)
30001 ([(7, 6), (7, 15), (2, 17), (6, 27)], 41)
40001 ([(7, 6), (6, 15), (3, 22), (7, 27)], 84)
50001 ([(7, 6), (5, 15), (2, 17), (3, 25)], 41)
60001 ([(7, 6), (5, 14), (3, 22), (7, 25)], 30)
70001 ([(7, 6), (3, 15), (3, 19), (7, 28)], 56)
80001 ([(7, 6), (5, 15), (5, 19), (1, 27)], 41)
90001 ([(7, 6), (5, 14), (2, 19), (3, 30)], 38)
...
```

That is INTERESTING!

* Maybe this means with my guide I actually lead the search astray?
* It gets lured into dead ends that leads nowhere?

You know what, I would like to log also how many I have seen?

* I made the log print seen.size() instead of the loop counter.
* I now realize that my manhattan-gravity makes the search find many long ways to END straight off.

```text
@:[(1, 1), (1, 9), (1, 17)] S:[(7, 7), (7, 15), (7, 23)]

find:[(1, 1), (1, 9), (1, 17)] -> [(7, 7), (7, 15), (7, 23)] on 9 x 25
1 ([(1, 1), (1, 9), (1, 17)], 0)
652 END ([(7, 7), (7, 15), (7, 23)], 62)
723 END ([(7, 7), (7, 15), (7, 23)], 61)
759 END ([(7, 7), (7, 15), (7, 23)], 60)
759 END ([(7, 7), (7, 15), (7, 23)], 59)
759 END ([(7, 7), (7, 15), (7, 23)], 58)
...
```

* But that is of no help as we find consecutive shorter and shorter paths.
* Which is of NO USE to our pruning!

Now for the real input we don't even find any ENDs.

```text
find:[(1, 1), (1, 9), (1, 17), (1, 25)] -> [(7, 7), (7, 15), (7, 23), (7, 31)] on 9 x 33
1 ([(1, 1), (1, 9), (1, 17), (1, 25)], 0)
1131 ([(7, 6), (5, 15), (2, 23), (1, 26)], 51)
2030 ([(7, 6), (5, 14), (5, 20), (7, 28)], 49)
2319 ([(7, 6), (7, 15), (2, 17), (6, 27)], 41)
2763 ([(7, 6), (6, 15), (3, 22), (7, 27)], 84)
3257 ([(7, 6), (5, 15), (2, 17), (3, 25)], 41)
3736 ([(7, 6), (5, 14), (3, 22), (7, 25)], 30)
4190 ([(7, 6), (3, 15), (3, 19), (7, 28)], 56)
4516 ([(7, 6), (5, 15), (5, 19), (1, 27)], 41)
...
```

WAIT!

* There ius something fishy going on here?
* I know I log each 10 000 iteration!

```cpp
    if (loop_count++ % 10000 == 0) std::print("\n{} {}",seen.size(),current);
```

* But the seen only goes up with less than 1000?

So my seen is a mapping from the position of robots to a distance.

```cpp
    std::map<vecs_t,size_t> seen{}; // pos -> distance
```

So chatGPT suggested I count generated, discarded and expanded.

I added counting and logging to my code.

```cpp
        size_t explored{};
        size_t generated{};
        size_t discarded{};

        while (q.size() > 0) {
            // ...

            if (seen.contains(at)) {
                auto seen_distance = seen[at];
                if (distance >= seen_distance) {
                    ++discarded;
                    continue; // discard
                }
            }
            // ...

            seen[at] = distance;
            ++explored;

            // ...

            if (loop_count++ % 10000 == 0) std::print("\n{} {} {} {} {}",seen.size(),explored,generated,discarded,current);

            // ...

            // Explore
            for (auto next : vecs_neighbors(region,at)) {
                ++generated;

                // Potential?
                if (seen.contains(next) and (seen[next] <= next_distance)) {
                    ++discarded;
                    continue;
                }

                // ...

            }


        }
```

Now the log (example) is really INTERESTING!

```text
find:[(1, 1), (1, 9), (1, 17)] -> [(7, 7), (7, 15), (7, 23)] on 9 x 25
1 1 0 0 ([(1, 1), (1, 9), (1, 17)], 0)
652 6644 22281 11055 END ([(7, 7), (7, 15), (7, 23)], 62)
723 6762 22693 11261 END ([(7, 7), (7, 15), (7, 23)], 61)
759 6943 23345 11608 END ([(7, 7), (7, 15), (7, 23)], 60)
759 7070 23791 11837 END ([(7, 7), (7, 15), (7, 23)], 59)
759 7197 24237 12066 END ([(7, 7), (7, 15), (7, 23)], 58)
...
8601 70001 240388 146546 ([(5, 2), (2, 15), (7, 18)], 29)
9379 80001 275020 169149 ([(5, 1), (6, 13), (3, 23)], 31)
9799 83378 286659 176932 END ([(7, 7), (7, 15), (7, 23)], 34)
10865 90001 309223 190426 ([(7, 1), (2, 9), (1, 21)], 29)
11746 100001 343844 213214 ([(5, 1), (1, 13), (4, 23)], 23)
...
24867 250001 861012 560502 ([(5, 3), (1, 9), (6, 17)], 22)
25252 260001 894924 586290 ([(1, 1), (1, 9), (1, 21)], 18)
seen:25269 elapsed:10509179708ns

result:34
```

* So when we have seen 652 robot positions

    * We have explored 6644 states
    * Generated 22 281 
    * And discarded 11 055

Maybe this is due to the large search space?

* Our state is the three robot positions in concert paired with a distance to this position.
* Our seen is a mapping from the robots concert position to a seen distance.

AHA! This is a BUG!

```cpp
    std::map<vecs_t,size_t> seen{}; // pos -> distance

    // while q ...

            // seen a better?
            if (distance >= best) continue;
            if (seen.contains(at)) {
                auto seen_distance = seen[at];
                if (distance >= seen_distance) {
                    ++discarded;
                    continue; // discard
                }
            }
            seen[at] = distance;

```

* The state reflects that we can have the robots in the same locations but getting there through another path (distance)
* On the other hand, we can use seen to record the shortest path to a robot constellation?
    * Then we would be able to stop back-tracking through a longer path?!

How do we do this?

* It seems we do not take care to update seen with the 'best' value so far?
* Or does it work?
* If we have seen it, AND it is better than what we currently are exploring, we discard it
* So seen only gets updated for 'better' distances'?

Now I extracted some insight from chatGPT.

* It proposed my algorithm is a best-first search.
* And as such the first encounter of a robot constellation will always be the best one?
* So it suggested my search algorithm could be condensed!

```cpp
std::queue<state_t> q;

std::map<vecs_t, size_t> seen;

seen[begin] = 0;
q.push({begin, 0});

while (!q.empty()) {

    auto [at, distance] = q.front();
    q.pop();

    if (at == end)
        return distance;

    for (auto next : vecs_neighbors(region, at)) {

        if (seen.contains(next))
            continue;

        seen[next] = distance + 1;
        q.push({next, distance + 1});
    }
}
```

Now I will not use this until I grasped if and how it works on this specific problem.

Before it arrived at this conclusion it commented on my reasoning.

* My code does update seen correctly (longer than seen is discarded and seen is not updated.)
* But I may have many stale states in the queue.

    * Because I check seen for states from the queue.
    * I do NOT check nor update when I push to the queue.

* If I make seen reflect what is in the queue I can avoid pushing stale candidates!

```cpp
std::map<vecs_t, size_t> seen{};

seen[begin] = 0;
q.push({begin, 0});

while (!q.empty()) {

    auto current = q.top();
    q.pop();

    auto [at, distance] = current;

    // Ignore stale queue entries
    if (seen[at] != distance)
        continue;

    if (distance >= best)
        continue;

    if (at == end) {
        best = distance;
        continue;
    }

    for (auto next : vecs_neighbors(region, at)) {

        auto next_distance = distance + 1;

        if (next_distance >= best)
            continue;

        auto it = seen.find(next);

        if (it != seen.end() && it->second <= next_distance)
            continue;

        seen[next] = next_distance;

        q.push({next, next_distance});
    }
}
```

* So with this we 'see' what is in the queue and discard to push worse candidates.
* We check if what we take from queue is still the best.

Now, I am NOT sure this works for this puzzle?

* As we concluded earlier we use a heuristic to pick the 'best'.
* So we don't actually know when we first encounter a constellation is it really IS the best one.  

AHA! I now get from chatGPT that A* applies an optimistic heuristic of remaining distnace to end.

* So given we can trust the actual distance left to end is GREATER than our heuristic.
* ANd given we have found at least ONE path to end.
* Then we can safely prune all candidates on the queue with heuristic distance GREATER than the known one.
* The key is to compare the most optimistic total distance with the best one we know so far.

Now, this pruning against a known end is good and all.

* But I have not yet found the any END for my real input.

But if I can change so that seen reflects what is in the queue?

* Then I can at least prune candidates that are worse than those already in the queue!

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
