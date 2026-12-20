# --- Day 11: Sprawling Warehouse ---

## 20261220

I now think I see hwo this solution space grows when we execute the program backwards from 2026.

* We probably encounter instructions where the value we want can come as 'modified' and as 'untouched'
* And from then on we have two values.
* This can now repeat for each of the two values, and then we have four.
* What I then see happen is that the wanted values aggregate into intervals.
* And the problem becomes to iterate back to the first instruction and then have all the values as intervals! 

But first - Can I now run the example program on example input and get all produce a single range with 2026 in it?

* Almost!

```text
instr:11
  in:[(2385, 2386), (2387, 2387)] 
  ["acc", "=", "acc", "+", "-359"]
  [(2385, 2386), (2387, 2387)],[]
  [(2026, 2027), (2028, 2028)]
  out:[(2026, 2027), (2028, 2028)]
```

* I wonder where we go wrong?
* It seems somewhere we keep one value too much?
* Like a split where a value should in fact NOT survive (or be in 'the other part' of the split?)

So how should I tackle this?

* Test the split function more thoroughly?
* Or ask charGPT analyze my log?

It looks suspicious that we actually had only one value at step 7?

```text
instr:7
  in:[(2380, 2381)] 
  ["acc", "=", "acc", "+", "1", "if", "acc", ">", "2380"]
  [(2381, 2381)],[(2380, 2381)]
  [(2382, 2382)]
  out:[(2380, 2381), (2382, 2382)]
```

* We should modify above 2380 which is the empty set!
* But we end up adding one to 2381?
* But 2381 is NOT in the input set!
* So split has a bug!

Lets make this into a test?

So I took the effort to make a test (and refactored out single instruction execution to make this explicit test.

```cpp
```

* And now I found that I applied eval to an empty interval.
* So I fixed this with and also added a helper to test for non-empty.

```cpp
    bool not_empty(interval_t const& interval) {
        auto [begin,end] = interval;
        return (begin>end);
    }

    intervals_t eval(intervals_t const& in,instr_t const& instr) {
        intervals_t result = in;
        for (auto& interval : result) {
            if (not_empty(interval)) {
                auto& [begin,end] = interval;
                begin = ::eval(begin,instr);
                end = ::eval(end,instr);
            }
        }
        return result;
    }
```

* But this also means I have no filtering out of empty intervals in the intervals_t container?

You know what? I think it would be better to not even keep an empty interval around?

* Then eval can stay clean (only call on valid intervals)?

I decide to go back to running the program to see if it is the empty interval that causes the error?

WAIT! The output IS correct!

* The interval (2026,2027) IS the single value 2026!
* And the interval (2028,2028) is EMPTY!

So maybe we can live with it?

* And prune later when and if we get overwhelmed by empty intervals?

OK, I ended up patching the 'split interval' in to_split with guards against empty interval.

```cpp
    // begin <= Y and Y < end
    if (op == '<') {
        // Y excluded in lower, included in upper
        // Makes to_modify exclude Y
        if (begin < Y) lower.push_back(make_interval(begin,Y)); // Exclude Y
        if (Y < end) upper.push_back(make_interval(Y,end)); // Include Y
    }
    else {
        // Y INCLUDED in lower, EXCLUDED in upper
        // Makes swap correctly have to_modify exclude Y
        if (begin < Y+1) lower.push_back(make_interval(begin,Y+1)); // Include Y
        if (Y+1 < end) upper.push_back(make_interval(Y+1,end)); // Exclude Y
    }
```

It is NOT pretty - but may work for now?

Now I find another bug when we mirror!

* So WHY? 

    ```text
    instr:5
    in:[(1553, 1555)] 
    ["acc", "=", "3937", "-", "acc"]
    untouched:[]
    to_modify:[(1553, 1555)]
    out:[]
    out:[(2384, 2382)]
    ```
* AHA! Yes, begin is closer to zero so when mirror it becomes end.
* ANd vice versa.

AHA! NO, it was NOT that easy!

* We must also make begin INCLUDE and end EXCLUDE!

It seems my choice to use close-open intervals came to bite me for the mirror operation?

* But I managed to figure out what to do I think?

```cpp
    intervals_t eval(intervals_t const& in,instr_t const& instr) {
        intervals_t result = in;
        for (auto& interval : result) {
            // trust all intervals non-empty
            auto& [begin,end] = interval;
            begin = ::eval(begin,instr);
            end = ::eval(end,instr);
            if (begin > end) {
                // Try pivot around zero
                // positive: [10,20) -> [-10,-20) 
                // Should be elements -19,-18,-17,...,-10 = [-19,-9)
                // Negative: [-19,-9) -> [19,9)
                // Should be elements 10,11,...19 = [10,20)
                // So swap and add one in both ends AFTER swap?

                std::swap(begin,end);
                ++begin;
                ++end;
            }
        }
        return result;
    }
```

NOW the example program runs to 2026 for ALL input ok.

* Fingers crossed the interval-logic is now bug free?

I now have the following plan.

* I can record the intervals of each step of the program for the example.
* I can design a 'rexecute' that runs the program in reverse.
* Then I can have 'rexecute' compare with the recorded intervals?
    * Each step 'backwards' should re-cerate the intervals we had going forward?!

So I wrote the code to register intermediate results running the program forward.

```cpp
        // Run forward to register intermediate results
        std::vector<intervals_t> expected_in{};
        expected_in.push_back(in);
        for (auto const& instr : program) {
            auto out = execute(in,instr);
            expected_in.push_back(out);
            in = out;
        }
```

Which gets me the expected intervals after each instruction.

```text
0 [(412, 413), (415, 417), (421, 425), (429, 431), (433, 434), (438, 439), (441, 443), (447, 451), (455, 457), (459, 461), (463, 465), (469, 473), (477, 479), (481, 482), (486, 487), (489, 491), (495, 499), (503, 505), (507, 508)]
1 [(460, 461), (463, 465), (469, 473), (477, 479), (481, 482), (486, 487), (489, 491), (495, 499), (503, 505), (507, 508)]
2 [(1078, 1079), (1074, 1076), (1066, 1070), (1060, 1062), (1057, 1058), (1052, 1053), (1048, 1050), (1040, 1044), (1034, 1036), (1031, 1032)]
3 [(1031, 1032), (1034, 1036), (1040, 1044), (1048, 1050), (1052, 1053)]
4 [(1544, 1545), (1547, 1549), (1553, 1557), (1561, 1563), (1565, 1566)]
5 [(1544, 1545), (1547, 1549), (1553, 1555), (1557, 1558)]
6 [(2393, 2394), (2389, 2391), (2383, 2385), (2380, 2381)]
7 [(2380, 2381), (2383, 2385)]
8 [(2380, 2381), (2384, 2386)]
9 [(2384, 2386)]
10 [(2384, 2386)]
11 [(2385, 2386)]
12 [(2026, 2027)]
```

Now I can device a reverse executor that takes the final out and re-creates the intervals backwards.

```cpp
        auto out = expected_in.back();
        for (int i = program.size()-1;i>=0;--i) {
            auto expected = expected_in[i];

            auto instr = program[i];
            auto in = rexecute(out,instr);

            std::print("\n{} in:{} vs {}",i,in,expected);

            if (in != expected) break;

            out = in;
        }
```

Now to the tricky part.

* How do we write rexecute of an instruction.

    * It shall take an out and recreate the in

    ```cpp
        intervals_t rexecute(intervals_t const& out,instr_t const& instr) {
            std::print("\n  out:{} \n  {}",out,instr);
            auto [to_modify,untouched] = to_split(out,instr);
            std::print("\n  untouched:{}\n  to_modify:{}",untouched,to_modify);
            auto in = reval(to_modify,instr);
            std::print("\n  reval:{}",in);
            for (auto const& interval : untouched) {
                extend_intervals(in,interval);
            }
            std::print("\n  in:{}",in);
            return in;
        }
    ```

    * So we also needs a reval on out intervals to recreate in intervals

    ```cpp
        intervals_t reval(intervals_t const& out,instr_t const& instr) {
            intervals_t result = out;
            for (auto& interval : result) {
                // trust all intervals non-empty
                auto& [begin,end] = interval;
                begin = ::reval(begin,instr);
                end = ::reval(end,instr);
                if (begin > end) {
                    // Try pivot around zero
                    // positive: [10,20) -> [-10,-20) 
                    // Should be elements -19,-18,-17,...,-10 = [-19,-9)
                    // Negative: [-19,-9) -> [19,9)
                    // Should be elements 10,11,...19 = [10,20)
                    // So swap and add one in both ends AFTER swap?

                    std::swap(begin,end);
                    ++begin;
                    ++end;
                }
            }
            return result;
        }

    ```

    * Where I could reuse the reval on a single acc from before.

Now this works for the last instruction ok.

```text
  out:[(2026, 2027)] 
  ["acc", "=", "acc", "+", "-359"]
  untouched:[]
  to_modify:[(2026, 2027)]
  reval:[(2385, 2386)]
  in:[(2385, 2386)]
11 in:[(2385, 2386)] vs [(2385, 2386)]
```

But then it fails for an instruction with a condition.

```text
  out:[(2385, 2386)] 
  ["acc", "=", "4769", "-", "acc", "if", "acc", "<", "2385"]
  untouched:[(2385, 2386)]
  to_modify:[]
  reval:[]
  in:[(2385, 2386)]
10 in:[(2385, 2386)] vs [(2384, 2386)]
```

That makes sense as the condition acts on in and not out!

```cpp
    // to_split dows not do the correct thing on out!
    auto [to_modify,untouched] = to_split(out,instr);

```

* So I wonder if we need a new to_split?
* Or if we can transform out so that to_split picks out to_modify and untouched 'backwards'?

So we are now at the crux of the matter!

* This is what I have failed to grasp all along!
* How do we determine the input intervals given we know what we want out?

I think I will try this?

* First reverse evaluate the WHOLE lot I want out!
* Then split this potential input as defined by the instruction condition.
* The keep only the input that would be modified and add the part of the output that we need to pass though!

That should do it?

```cpp
    intervals_t rexecute(intervals_t const& out,instr_t const& instr) {
        std::print("\n  out:{} \n  {}",out,instr);
        // 1. firs reverse eval all wanted out
        auto candidate_in = reval(out,instr);
        std::print("\n  reval:{}",candidate_in);
        // Then split to get what actually would be modified
        auto [to_modify,_1] = to_split(candidate_in,instr);
        // Then split the out we wnt to pass through
        auto [_2,untouched] = to_split(out,instr);
        std::print("\n  untouched:{}\n  to_modify:{}",untouched,to_modify);
        // Assemble the in we need
        auto in = to_modify;
        for (auto const& interval : untouched) {
            extend_intervals(in,interval);
        }
        std::print("\n  in:{}",in);
        return in;
    }
```

Well, now we get al the way back to instruction 8.

```text
  out:[(2384, 2386)] 
  ["acc", "=", "4765", "-", "acc", "if", "acc", "<", "2382"]
  reval:[(2380, 2382)]
  untouched:[(2384, 2386)]
  to_modify:[(2380, 2382)]
  in:[(2380, 2382), (2384, 2386)]
8 in:[(2380, 2382), (2384, 2386)] vs [(2380, 2381), (2384, 2386)]
```

* So when we executed forward we had in = [(2380, 2381), (2384, 2386)]
* But we re-created [2380,2382) = one to many!
* This must have something to do wih the mirroring we are doing?
* Something failed with the split?
* We get to_modify:[(2380, 2382)] but the condition is < 2382!
* WHAT?

NO! I did it again. We have closed-open intervals!

* So [2380,2382) IS all < 2382 OK
* The the error is reval creating the additional candidate 2381?

AHA! This can actually be OK?

* When we backtrack to create our wish list we do NOT KNOW if it is possible all the way back?
* So we determine that 2381 is possible for THIS STEP.
* But it may be impossible upstream?

So we need to tweak the filter for our failure.

* We fail only if we propose to few in values?

So this is getting hairy but I seem to have gotten the check somewhat correct?

```cpp
            // All of expected is covered by our generated in
            bool enough = std::ranges::all_of(
                 expected
                ,[&in](auto required){
                    bool result = std::ranges::any_of(
                         in
                        ,[&required](auto candidate){
                            auto [required_begin,required_end] = required;
                            auto [candidate_begin,candidate_end] = candidate;
                            return (required_begin >= candidate_begin) and (required_end <= candidate_end);
                        }
                    );
                    return result;
                }
            );
            if (not enough) break;
```

Because now we get all the way back to instruction 6!

But I now realize my check is NOT enough!

* The one I wrote only checks for each required interval being covered by my generated in.
* But is is in fact sufficient of required is 'covered' by my generated in.
* On the other hand can it ever be fully covered by in without 'in' intervals enclosing all required intervals?

Hm... this puzzle was REALLY intricate!

Anyhow, I already have interval logic to extend intervals.

* So if I extend my generated in with required?
* Then the extended intervals list should remain the same?
* It should NOT be possible to extend my proposed in with the required one!

This became MUST nicer!

```cpp
            bool sufficient{};
            {
                auto covered = in;
                for (auto const& required : expected) {
                    extend_intervals(covered,required);
                }
                sufficient = (covered == in);
            }
            if (not sufficient) break;
```

Now we generate in all the way back to instruction 6.

After I fixed a logging bug and nicer output I can analyze what went wrong?

```text
  out:[(2380, 2381), (2383, 2385)] 
  ["acc", "=", "4773", "-", "acc", "if", "acc", ">", "2385"]
  reval:[(2393, 2394), (2389, 2391)]
  untouched:[(2380, 2381), (2383, 2385)]
  to_modify:[(2393, 2394), (2389, 2391)]
  in:[(2380, 2381), (2383, 2385), (2393, 2394)]
6 vs [(2393, 2394), (2389, 2391), (2383, 2385), (2380, 2381)]
  ==> not sufficient
```

* WAIT! There is something wrong with expected?!
* It is NOT sorted?

AHA! When I mirror an interval I screw up the sorting!

* So where should I sort?

I added to eval and reval.

```cpp
        std::ranges::sort(result);
```

And now my rexecute is able to reproduce ALL the example input OK!

I made teh code solve part 2 ok!

* But it is SUPER SLOW!!
* I imagine I have all these sorting and swapping and what not?

But at least I was able to struggle through to finally understand where the splitting and expanding came from!

So on the whole a nice experience and room for improvement!

## 20261219

I think I have grasped a bit more about this puzzle?

* If we have a wanted set of intervals to be produced by an  instruction.
* The the instruction will produce parts of them from the instruction itself.
    * That is, all values that passes the check will be transformed.
    * Which we can model as a transformation of the input intervals 'in range' by the predicate.
* The other part comes from intervals passing though untouched.
    * That is, for all values that is caught by the check will pass through unchanged.
    * Which we can model as 'cutting out' the intervals that is in the 'uncaught' range?

OK, I am building an understanding and terminology to be able to talk about the algorithm we are after?

But first, lets see what we get if we build a program executor that processes intervals.

* I added breaks to run only up to selected steps of the program and on selected input intervals.

```cpp

    // execute

    for (int i=start;i<program.size();++i) {
        // ...
        if (i==0) break; // Explore restricted number of steps
        ...

    }


    // for intervals
    for (uint i=0;i<in.size();++i) {
        auto const& interval = in[i];
        std::print("\n\n{}",interval);
        auto out = execute(intervals_t{interval},program);

        if (i==0) break; // Explore a restricted number of intervals
    }

```

This allowd me to focus on the first interval and the first instruction in the program.

```text
instr:0
  in:[(412, 413)] 
  ["acc", "=", "acc", "+", "48", "if", "acc", "<", "460"]
  untouched
  out:[(412, 413)]
```

* So we see the whole range fall into the 'transform range' (below 460)

It seems we need to re-design the current execution code.

```cpp
    auto candidate = eval(in,instr);
    if (do_eval(in,instr)) {
        out = candidate;
        std::print("\n  transformed");
    }
    else {
        out = in;
        std::print("\n  untouched");
    }
```

We need something that does something to the intervals?

* eval shall only be applied to the intervals in the 'do modify' intervals?
* And the intervals not affected shall be 'untouched'.

How can we talk about this?

* We have the in intervals.
* It seems we need to first split into two sub-sets?

    * One subset for the intervals to modify?
    * And the other subset for the intervals to leave untouched?

Let's try to write the code like that and see what we get?

* We can make a function that splits the in intervals?

{% raw %}
```cpp

    std::tuple<intervals_t,intervals_t> to_split(intervals_t const& in,instr_t const& instr) {
        return {{},{}};
    }

    // ...

    // execute
        // ...
        auto [to_modify,untouched] = to:split(in,instr);
        // ...

```
{% endraw %}

* Now we can modify only the intervals affected by instruction

I now needed the 'coalesce' function to merge the mutated intervals with the untouched ones.

* But the algorithm I got from chatGPT needed some examination to make sense of?!

```cpp
    void coalesce_intervals(intervals_t& intervals) {
        if (intervals.empty()) return;

        std::ranges::sort(intervals); // Ensure sorted

        auto out = intervals.begin(); // start

        // iterate out+1,end
        for (auto it = out + 1; it != intervals.end(); ++it) {
            auto& [begin, end] = *out;
            auto& [next_begin, next_end] = *it;

            if (next_begin <= end) {
                // adjacent or overlaps
                // Shove end to next end
                end = std::max(end, next_end);
            }
            else {
                // next is its own thing
                ++out; // move out to next
                *out = *it; // mutate next to next - WHAT?
            }
        }

        // erase last out if it was consumed by previous adjacent or overlapping interval:s
        intervals.erase(std::next(out), intervals.end());
    }
```

* I see that we have to iterators out and it.
* out seems to always point at the next unique interval?
    * It moves to 'it' when the interval it points at is separate.
* But 'it' moves each loop.
    * So 'it' is always at the interval to investigate.
    * And out always points at current last unique interval.
* This explains the last erase.
    * It is there to remove all intervals above out that has been examined.
    * So if out is NOT at the last interval here, all above out is now stale (consumed into lower intervals)

I think I want to use other names to express this more clearly?

```cpp
    // In-place compact intervals to only unique intervals
    void coalesce_intervals(intervals_t& intervals) {
        if (intervals.empty()) return;

        std::ranges::sort(intervals); // Sort on begin, then end

        auto last_unique = intervals.begin(); // working surviving interval

        // Invariant: Everything from intervals.begin() through last_unique
        //            contains the coalesced result so far

        // Iterate merge candidates
        for (auto candidate = last_unique + 1; candidate != intervals.end(); ++candidate) {
            auto& [_, last_unique_end] = *last_unique;
            auto& [candidate_begin, candidate_end] = *candidate;

            // candidate extends?
            if (candidate_begin <= last_unique_end) {
                // Yes (extend to largest end)
                last_unique_end = std::max(last_unique_end, candidate_end);
            }
            else {
                // No (use candidate as next last unique)
                ++last_unique;
                // assign
                *last_unique = *candidate;
            }
        }

        // Erase unconsumed candidate tail
        intervals.erase(last_unique+1, intervals.end());
    } // coalesce_intervals

```

* This expresses the algorithm 'in-place' compaction of sorted intervals.
* I chose to use '_' placeholder for unused last_unique begin (We do not need to adjust it)

Now I can implement extend_intervals to assemble modified and untouched intervals.

* I worked with the proposal I got yesterday and came up with something I understand.

```cpp
    void extend_intervals(intervals_t& intervals, interval_t new_interval) {
        // Tuple begin,end lexicographical order makes lower_bound work as we want
        auto iter = std::ranges::lower_bound(
             intervals
            ,new_interval
        );
        intervals.insert(iter,new_interval);
        coalesce_intervals(intervals);
    }

    void extend_intervals(intervals_t& intervals, int64_t new_value) {
        return extend_intervals(
             intervals
            ,make_interval(new_value,new_value+1)
        );
    }

```

With 'insert sorted' I could remove sort from the coalesce function.

So now I can merge the modified and untouched ranges.

```cpp
// for instr in program
    // ...
    out = do_eval(to_modify,instr);
    for (auto const& interval : untouched) {
        extend_intervals(out,interval);
    }
    // ...
```

No we can tackle split?

* I made a 'naive' one first?

```cpp
    std::tuple<intervals_t,intervals_t> to_split(intervals_t in,instr_t const& instr) {
        std::tuple<intervals_t,intervals_t> result{};
        if (instr.size() > 5) {
            // if acc ...
            int64_t Y = stoll(instr[8]);
            if (instr[7] == "<") {
                // acc < Y
                // std::partition, std::lower_bound, std::upper_bound?
                auto iter = std::partition(
                     in.begin()
                    ,in.end()
                    ,[Y](auto const& interval){
                        auto const& [begin,end] = interval;
                        return begin < Y; // Before partition point
                    }
                );
                result = {intervals_t(in.begin(),iter),intervals_t(iter,in.end())};
            }
            else {
                // acc > Y
                // std::partition, std::lower_bound, std::upper_bound?
                auto iter = std::partition(
                     in.begin()
                    ,in.end()
                    ,[Y](auto const& interval){
                        auto const& [begin,end] = interval;
                        return begin > Y; // Before partition point
                    }
                );
                result = {intervals_t(in.begin(),iter),intervals_t(iter,in.end())};
            }
        }
        return result;
    } // to_split
```

* It does NOT check for an interval that gets split by Y.
* I also do now like that the only difference between the cases is the '>' ir '<' of the comparator?

How can I improve on this?

* I asked chatGPT to understand the split a little deeper.
* I now understand that std::partition is NOT what I want

    * It does NOT preserve my interval ordering (it just swaps in-place to create the partition around the pivot.

* And a I already realized it dow not handle when Y splits an interval.

So chatGPT gave me some suggestions.

* It proposed a common split_at that just splits into lower and upper.
* I am not sure though as I also need to keep track of if I am to leave lower or upper untouched?

I think I start with a plain loop to find where the pivot actually is.

{% raw %}
```cpp
    // tuple to_modify,untouched
    std::tuple<intervals_t,intervals_t> to_split(intervals_t const& in,instr_t const& instr) {

        intervals_t to_modify{};
        intervals_t untouched{};

        if (instr.size() <= 5) return {{},in};

        {
            intervals_t lower{};
            intervals_t upper{};

            //  5  6  7  8  
            // if acc op Y
            int64_t Y = stoll(instr[8]);
            char op = instr[7][0];
            for (auto const& interval : in) {
                auto const& [begin,end] = interval;

                // interval [10,20) Y=20 ALL 10..19 is in lower
                if (end <= Y) lower.push_back(interval);
                else if (begin > Y) upper.push_back(interval); // Wll in interval > Y
                else {
                    // begin <= Y and Y < end
                    lower.push_back(make_interval(begin,Y)); // exclude Y
                    upper.push_back(make_interval(Y+1,end)); // Exclude Y
                }
            }

            to_modify = std::move(lower);
            untouched = std::move(upper);
            if (op == '>') std::swap(to_modify,untouched);

        }

        return {to_modify,untouched};
    } // to_split

```
{% endraw %}

* This was my best first effort 
* But when asking chatGPT I realize I have an off-by-one problem.

    * For 'acc < Y' we actually need upper to CONTAIN Y and above!
    * For 'acc > Y' we actually need lower to CONTAIN Y and below!

* The problem I have is to first split into lower and upper as-if by '<'

I now tried this.

```cpp
        // interval [10,20) Y=20 ALL 10..19 is in lower
        if (end <= Y) lower.push_back(interval);
        else if (begin > Y) upper.push_back(interval); // Wll in interval > Y
        else {
            // begin <= Y and Y < end
            lower.push_back(make_interval(begin,Y)); // Exclude Y
            upper.push_back(make_interval(Y,end)); // Include Y
        }
```

* Now for 'acc < Y' we should get lower correct?

    * 'end <= Y' for whole interval lower
    * 'make_interval(begin,Y)' for part lower (Y excluded)
    * 'make_interval(Y,end)' for part upper (Y included)

* But what happens for 'acc > Y'?

    * We still split in 'lower < Y' and 'upper >= Y'
    * The we swap so lower becomes upper (i.e., >= Y)!
    * That is NOT correct!

Now chatGPT suggest adjusting Y so it works for 'acc > Y'

```cpp
// Integer comparison: translate > Y into >= Y+1.
    if (op == '>') {
        ++Y;
    }
```

* Now lower will INCLUDE original Y for '>' and upper will not.
* So when swapping we get original Y NOT in lower bit in upper

But still, this is confusing?

I tried to write it more explicit.

{% raw %}
```cpp
    // tuple to_modify,untouched
    std::tuple<intervals_t,intervals_t> to_split(intervals_t const& in,instr_t const& instr) {

        intervals_t to_modify{};
        intervals_t untouched{};

        if (instr.size() <= 5) return {{},in};

        {
            intervals_t lower{};
            intervals_t upper{};

            //  5  6  7  8  
            // if acc op Y
            int64_t Y = stoll(instr[8]);
            char op = instr[7][0];
            for (auto const& interval : in) {
                auto const& [begin,end] = interval;

                // interval [10,20) Y=20 ALL 10..19 is in lower
                if (end <= Y) lower.push_back(interval);
                else if (begin > Y) upper.push_back(interval); // Wll in interval > Y
                else {
                    // begin <= Y and Y < end
                    if (op == '<') {
                        // Y excluded in lower, included in upper
                        // Makes to_modify exclude Y
                        lower.push_back(make_interval(begin,Y)); // Exclude Y
                        upper.push_back(make_interval(Y,end)); // Include Y
                    }
                    else {
                        // Y INCLUDED in lower, EXCLUDED in upper
                        // Makes swap correctly have to_modify exclude Y
                        lower.push_back(make_interval(begin,Y+1)); // Include Y
                        upper.push_back(make_interval(Y+1,end)); // Exclude Y
                    }
                }
            }

            to_modify = std::move(lower);
            untouched = std::move(upper);
            if (op == '>') std::swap(to_modify,untouched);

        }

        return {to_modify,untouched};
    } // to_split
```
{% endraw %}

* I asked chatGPT and first it said I still had an off-by-one error.
* Then is reasoned step-by-step and concluded that actually, this seems correct?

I suppose I will get the chance to debug this later?

* I am too lazy to write explicit test for this!
* Maybe I should?
* What would it take?

So I took the time to make a little tester.

```cpp
    bool test_2() {
        std::string ps = R"(acc = acc + 48 if acc < 460)";
        std::istringstream iss{ps};
        auto program = parse(iss);
        bool result{true};
        if (result) {
            intervals_t in{
                 {400,410}
                ,{470,480}
            };
            auto out = execute(in,program);
            result = out == intervals_t{
                 {448,458}
                ,{470,480}
            };
        }
        return result;
    }
```

And I could not help myself but I also implemented eval.

```cpp
    intervals_t eval(intervals_t const& in,instr_t const& instr) {
        intervals_t result = in;
        for (auto& interval : result) {
            auto& [begin,end] = interval;
            begin = ::eval(begin,instr);
            end = ::eval(end,instr);
        }
        return result;
    }
```

I did the quick think and just applied part 1 eval on each interval boundaries.

* I winder if I will get in trouble for being inefficient?
* But works for now.

I quickly discovered something I had not yet wrapped my head around.

* Of course I can get the modified intervals overlap with the untouched ones!
* So thats why I first tried it on intervals where this did bnot happen.

```text
instr:0
  in:[(400, 410), (470, 480)] 
  ["acc", "=", "acc", "+", "48", "if", "acc", "<", "460"]
  [(400, 410)],[(470, 480)]
  [(448, 458)]
  out:[(448, 458), (470, 480)]
true
```

* So below 460 we have to_modify interval (400, 410) (410 is end so 400..409)
* And above untouched (470,480)
* So out is the first interval modified to +48 ok.
* And the second interval is untouched and still its own thing.

But then I tried input intervals where the modified counterpart will overlap with the untouched!

```cpp
            intervals_t in{
                 {420,430}
                ,{470,480}
            };
            auto out = execute(in,program);
            result = out == intervals_t{
                 {468,480}
            };
```

And this also seem to work (but BOY, this REALLY screws with your head!)?

```text
instr:0
  in:[(420, 430), (470, 480)] 
  ["acc", "=", "acc", "+", "48", "if", "acc", "<", "460"]
  [(420, 430)],[(470, 480)]
  [(468, 478)]
  out:[(468, 480)]
true
```

* The modified becomes [(468, 478)]
* The untouched remains [(470, 480)]
* So the coalesced is then [(468, 480)] ok

I now let the program run another instruction.

* And found one of my NORMAL buds (mirror thinking)
* The to_split returned in as untouched instead of to_modify for instruction without condition!

{% raw %}
```cpp
        // if (instr.size() <= 5) return {{},in};
        if (instr.size() <= 5) return {in,{}};
```
{% endraw %}

But now second instruction runs ok too.

```text
instr:0
  in:[(412, 413)] 
  ["acc", "=", "acc", "+", "48", "if", "acc", "<", "460"]
  [(412, 413)],[]
  [(460, 461)]
  out:[(460, 461)]

instr:1
  in:[(460, 461)] 
  ["acc", "=", "1538", "-", "acc"]
  [(460, 461)],[]
  [(1078, 1077)]
  out:[(1078, 1077)]
```

I wonder if the whole program will run to 2026 now?

## 20261218

Although it is late in the evening I am now inspired to pick this problem apart.

* I am pretty sure it is a range combination problem.
* And I seem to remember there are some sort-plus-eliminate-enclosed concatenation I may come to use?
* Maybe I get a chance to get my head around range concatenation now?

Still, It is yet somewhat opaque how and where the ranges 'spring to life'?

So where were we?

* I am logging the path of values through the program.
* For now I log mutated and passed values.

What is I just assume the result can be expressed as ranges?

* Then I can first sort the known example values into ranges.
* Then run these ranges through the program?
* Maybe then I can gain some insight?

First, I wonder if I should go with open or closed ranges?

* I seem to remember open ranges (like C++ zero indexed begin..end with end excluded) is da-shit?

I now think the term I want to use is 'interval'.

* In C++ ranges are something iterable?

I went with a closed-open interval with simple overflow check (these puzzles can get nasty).

```cpp
    using interval_t = std::tuple<int64_t,int64_t>;
    interval_t make_interval(int64_t begin,int64_t end) {
        const int64_t MAX_VALUE = std::numeric_limits<int64_t>::max() - 100;
        const int64_t MIN_VALUE = std::numeric_limits<int64_t>::min() + 100;
        if (begin < MIN_VALUE or begin > MAX_VALUE) throw std::runtime_error(
            std::format("Out of range begin:{}",begin)
        );
        if (end < MIN_VALUE or end > MAX_VALUE) throw std::runtime_error(
            std::format("Out of range end:{}",end)
        );
        return {begin,end};
    }

    using intervals_t = std::vector<interval_t>;
    void extend_intervals(intervals_t& intervals,int64_t value) {
        // Assume sorted
        bool consumed{false};
        for (auto& interval : intervals) {
            auto& [begin,end] = interval;
            if (value == begin-1) {
                --begin;
                consumed=true;
            }
            else if (value==end) {
                ++end;
                consumed=true;
            }
            else if (begin <= value and value < end) {
                consumed = true;
            }
        }
        if (not consumed) {
            intervals.push_back({value,value+1});
        }

        // return sorted
        std::ranges::sort(intervals);
    }
```

And I added a test function.

```cpp
    bool test_1(program_t const& program) {
        intervals_t intervals{};
        for (auto in : expected) {
            extend_intervals(intervals,in);
        }
        std::print("\nintervals:{}",intervals);
        return false;
    }
```

It seems to work? But I do NOT trust myself with these algorithms full of edge cases.

* So I asked chatGPT to comment on the code.
* And it came up with some valuable observations.

    * I should apply the overflow checks also in the extend_intervals.
    * I do not break in the loop after having consumed a value.
    * This could cause the value to extend adjacent intervals.
    * Also, I do NOT handle intervals that gets overlapping after extend.

I wonder - Maybe I can run the program forward with the intervals I now have?

* It seems If I can runt the program on intervals?
* Then I should end up with a single interval with only one value 2026 in it?
* And from there I can design an executor that runs the program backwards?
* In which case I should be able to reproduce the input intervals I started with?

ANyhow, I now get a print of the intervals the known values represent.

```text
intervals:[(412, 413), (415, 417), (421, 425), (429, 431), (433, 434), (438, 439), (441, 443), (447, 451), (455, 457), (459, 461), (463, 465), (469, 473), (477, 479), (481, 482), (486, 487), (489, 491), (495, 499), (503, 505), (507, 508)]
```

It seems the operation I lack in my extend intervals function is called 'coalesce intervals'?

* So far I have aimed for a sorted, disjoint, non-adjacent list of intervals.
* chatGPT seems to think coalesce is the proper term to 'clean up' intervals after mutation?
* But if I google I get the impression coalesce is more something used in Database SQL?
* I wonder if I should go with merge after all?
* On the other hand [Wikipedia Coalescing (computer science)](https://en.wikipedia.org/wiki/Coalescing_(computer_science))
* Seems to refer to keeping free memory blocks as large as possible after free?
* So this seems to rime very well with my intervals needs?

I think I got a valuable hint from chatGPT about a way to process intervals?

```cpp
void extend_intervals(intervals_t& intervals, int64_t value) {
    auto it = intervals.begin();

    while (it != intervals.end() && it->second < value) {
        ++it;
    }

    if (it == intervals.end()) {
        intervals.emplace_back(value, value + 1);
        return;
    }

    if (it->first <= value && value < it->second) {
        return;
    }

    if (it->second == value) {
        ++it->second;
    }
    else if (it->first == value + 1) {
        --it->first;
    }
    else {
        intervals.insert(it, {value, value + 1});
        return;
    }

    // Merge adjacent intervals.
    auto next = std::next(it);

    while (next != intervals.end() && it->second >= next->first) {
        it->second = std::max(it->second, next->second);
        next = intervals.erase(next);
    }
}
```

I find it inspiring and insightful as it keeps intervals sorted and also merge adjacent in-place.

* And the erase inside the loop seems to be used to make the loop on-tracks on mutated vector?

WAIT! It is actually worth looking into!

```cpp
while (next != intervals.end() && it->second >= next->first) {
    it->second = std::max(it->second, next->second);
    next = intervals.erase(next);
}
```

* Will loop until next is intervals end ok.
* BUT: My intervals is NOT a pair (which the code seems to assume?)
* Also: The loop only attends to a single adjacent (after single value extend)

What if I need to extend with an interval?

* Which I expect I will have too?

I now got more interesting code suggestions from chatGPT.

```cpp
void coalesce_intervals(intervals_t& intervals) {
    if (intervals.empty())
        return;

    std::ranges::sort(intervals);

    auto out = intervals.begin();

    for (auto it = std::next(out); it != intervals.end(); ++it) {
        auto& [begin, end] = *out;
        auto& [next_begin, next_end] = *it;

        if (next_begin <= end) {
            end = std::max(end, next_end);
        }
        else {
            ++out;
            *out = *it;
        }
    }

    intervals.erase(std::next(out), intervals.end());
}
```

With this I can make single value extend and interval extend using the same flow?

```cpp
void extend_intervals(intervals_t& intervals, interval_t interval) {
    intervals.push_back(interval);
    coalesce_intervals(intervals);
}

void extend_intervals(intervals_t& intervals, int64_t value) {
    intervals.emplace_back(value, value + 1);
    coalesce_intervals(intervals);
}
```

Now I feel I should also make me a helper to print the intervals as closed-open?

```cpp
    void print_intervals(intervals_t const& intervals) {
        std::print("\n[");
        for (int i=0;i<intervals.size();++i) {
            auto interval = intervals[i];
            auto [begin,end] = interval;
            std::print("\n  {}[{},{})",(i==0)?" ":",",begin,end);
        }
        std::print("\n]");
    }
```

* A nice touch is that it lists with separating ',' before each new member (as I like it).
* And with ```[begin,end)``` to indicate closed-open (So I remember when reading)

```text
[
   [412,413)
  ,[415,417)
  ,[421,425)
  ,[429,431)
  ,[433,434)
  ,[438,439)
  ,[441,443)
  ,[447,451)
  ,[455,457)
  ,[459,461)
  ,[463,465)
  ,[469,473)
  ,[477,479)
  ,[481,482)
  ,[486,487)
  ,[489,491)
  ,[495,499)
  ,[503,505)
  ,[507,508)
]
```

Now, can I make this work?

I took the program execute for single input value and made one that took intervals instead.

```cpp
    intervals_t eval(intervals_t& in,instr_t const& instr) {
        // TODO: What happens to intervals by the instruction?
        return in;
    }

    bool do_eval(intervals_t& in,instr_t const& instr) {
        // TODO: How can we determine if (what) intervals gets evaluated?
        return false;
    }

    using path_t = std::vector<std::string>;
    std::tuple<intervals_t,path_t> execute(intervals_t in,program_t const& program,size_t start=0) {
        auto out = in;
        path_t path{};
        for (int i=start;i<program.size();++i) {
            auto instr = program[i];
            auto candidate = eval(in,instr);
            if (do_eval(in,instr)) {
                out = candidate;
                path.push_back(std::format("{}",in));
            }
            else {
                path.push_back(std::format("!{}",in));
            }
            in = out;
        }
        path.push_back(std::format("{}",out));
        return std::make_tuple(out,path);
    } // execute

```

Now maybe that was one step to big to begin with?

* Maybe I should first try executing with a single interval?

## 20261214

I realized that all conditions can be rewritten on the same form above-or-below-splitpoint.

* out = in + X, if acc < Y
    * in = out - X
    * out - X < Y
    * out < Y + X
* out = X - in, if acc < Y
    * in = X -out
    * X - out < Y
    * X - Y < out
    * Y - X > out
    * out < Y - X
* out = in + X, if acc > Y
    * in = out - X
    * out - X > Y
    * out > Y + X
* out = X - in, if acc > Y
    * in = X -out
    * X - out > Y
    * X - Y > out
    * Y - X < out
    * out > Y - X

So when backtracking out -> in we can determine the in-splitting

* out < Y + X, in = out - X
* out < Y - X, in = X - out
* out > Y + X, in = out - X
* out > Y - X, in = X - out

Four cases of split.


## 20261212

Hm...

I have now slept on it and I am starting to have a hunch this is something of a graph problem?

* Each instruction maps an acc value in a range to a new acc value in another range?
    * out = in + X : Is an edge from an in-range to an out range offset +X
    * out = X - in : Is an edge from an in range to an out range offset X-in.
* Then we have some form of range-splitting
    * if acc < Y : maps mutated 'in' to range below Y, and in unchanged to a range above Y
    * if acc > Y : maps mutated 'in' to range above Y, and 'in' unchanged to a range below Y
    * And maps 'in'ä == Y to NOTHING.

If we can somehow travel such a graph the problem would become a 'connected graph' problem?

* We would then like to start at the vertex '2026'
* And explore vertices in the graph 'connected' to it.

But I still hesitate to see what each vertex and edge actually 'is'?

* I may get some feel for it if I run the program from each known 'connected' values stated in the example?
* I could start off by listing what 'edges' we travel?
* And I can at least start by listing the 'path' as each instruction as 'mutation' or 'pass-through'?

E.g., '0,1,3,5,6,9,11'

* Where we first just list the instructions we actually executed (follow mutated value chain)

Then perhaps some more elaborated path: '0:M,1:M,2:=,3:M,4:=,...' // M mutated, = pass-through

First I verified all example inout executes to 2026 ok.

```cpp
        // Test example
        std::vector<int> expected{412, 415, 416, 421, 422, 423, 424, 429, 430, 433, 438, 441, 442, 447,
448, 449, 450, 455, 456, 459, 460, 463, 464, 469, 470, 471, 472, 477,
478, 481, 486, 489, 490, 495, 496, 497, 498, 503, 504, 507};
        for (auto in : expected) {
            auto out = execute(in,program);
            if (out != 2026) {
                std::print("\nERROR: in:{} produced out:{}",in,out);
                return 0;
            }
            std::print("\nin:{} -> out:{} ok",in,out);
        }
```

Then I made execute return the traveled path.

```cpp
using path_t = std::vector<std::string>;
std::tuple<int64_t,path_t> execute(int64_t in,std::vector<std::vector<std::string>> const& program,size_t start=0) {
    int64_t out{in};
    path_t path{};
    for (int i=start;i<program.size();++i) {
        auto instr = program[i];
        auto candidate = eval(in,instr);
        if (do_eval(in,instr)) {
            out = candidate;
            path.push_back(std::to_string(i));
        }
        // std::print("\n\t{} ->  acc:{}",instr,acc);
        // std::print("\n{}: {} -> {} {}",i,in,out,instr);
        in = out;
    }
    return std::make_tuple(out,path);
}
```

And we can no see what instructions was actually executed for each input value.

```text
in:412 -> out:2026 ok path:["0", "1", "2", "3", "5", "6", "8", "11"]
in:415 -> out:2026 ok path:["0", "1", "2", "3", "5", "6", "7", "10", "11"]
in:416 -> out:2026 ok path:["0", "1", "2", "3", "5", "6", "7", "11"]
in:421 -> out:2026 ok path:["0", "1", "2", "3", "5", "7", "11"]
in:422 -> out:2026 ok path:["0", "1", "2", "3", "5", "7", "10", "11"]
in:423 -> out:2026 ok path:["0", "1", "2", "3", "4", "5", "6", "7", "10", "11"]
in:424 -> out:2026 ok path:["0", "1", "2", "3", "4", "5", "6", "7", "11"]
in:429 -> out:2026 ok path:["0", "1", "2", "3", "4", "5", "7", "11"]
in:430 -> out:2026 ok path:["0", "1", "2", "3", "4", "5", "7", "10", "11"]
in:433 -> out:2026 ok path:["0", "1", "2", "3", "4", "5", "8", "11"]
in:438 -> out:2026 ok path:["0", "1", "3", "4", "5", "8", "11"]
in:441 -> out:2026 ok path:["0", "1", "3", "4", "5", "7", "10", "11"]
in:442 -> out:2026 ok path:["0", "1", "3", "4", "5", "7", "11"]
in:447 -> out:2026 ok path:["0", "1", "3", "4", "5", "6", "7", "11"]
in:448 -> out:2026 ok path:["0", "1", "3", "4", "5", "6", "7", "10", "11"]
in:449 -> out:2026 ok path:["0", "1", "3", "5", "7", "10", "11"]
in:450 -> out:2026 ok path:["0", "1", "3", "5", "7", "11"]
in:455 -> out:2026 ok path:["0", "1", "3", "5", "6", "7", "11"]
in:456 -> out:2026 ok path:["0", "1", "3", "5", "6", "7", "10", "11"]
in:459 -> out:2026 ok path:["0", "1", "3", "5", "6", "8", "11"]
in:460 -> out:2026 ok path:["1", "2", "3", "5", "6", "8", "11"]
in:463 -> out:2026 ok path:["1", "2", "3", "5", "6", "7", "10", "11"]
in:464 -> out:2026 ok path:["1", "2", "3", "5", "6", "7", "11"]
in:469 -> out:2026 ok path:["1", "2", "3", "5", "7", "11"]
in:470 -> out:2026 ok path:["1", "2", "3", "5", "7", "10", "11"]
in:471 -> out:2026 ok path:["1", "2", "3", "4", "5", "6", "7", "10", "11"]
in:472 -> out:2026 ok path:["1", "2", "3", "4", "5", "6", "7", "11"]
in:477 -> out:2026 ok path:["1", "2", "3", "4", "5", "7", "11"]
in:478 -> out:2026 ok path:["1", "2", "3", "4", "5", "7", "10", "11"]
in:481 -> out:2026 ok path:["1", "2", "3", "4", "5", "8", "11"]
in:486 -> out:2026 ok path:["1", "3", "4", "5", "8", "11"]
in:489 -> out:2026 ok path:["1", "3", "4", "5", "7", "10", "11"]
in:490 -> out:2026 ok path:["1", "3", "4", "5", "7", "11"]
in:495 -> out:2026 ok path:["1", "3", "4", "5", "6", "7", "11"]
in:496 -> out:2026 ok path:["1", "3", "4", "5", "6", "7", "10", "11"]
in:497 -> out:2026 ok path:["1", "3", "5", "7", "10", "11"]
in:498 -> out:2026 ok path:["1", "3", "5", "7", "11"]
in:503 -> out:2026 ok path:["1", "3", "5", "6", "7", "11"]
in:504 -> out:2026 ok path:["1", "3", "5", "6", "7", "10", "11"]
in:507 -> out:2026 ok path:["1", "3", "5", "6", "8", "11"]
```

Now I think it would be interesting to see what input values travels the 'same path' to 2026?

```cpp
        std::set<path_t> paths{};
        for (auto in : expected) {
            auto [out,path] = execute(in,program);
            paths.insert(path);
            if (out != 2026) {
                std::print("\nERROR: in:{} produced out:{}",in,out);
                return 0;
            }
            std::print("\nin:{} -> out:{} ok path:{}",in,out,path);
        }
        std::print("\n{} in produces {} different paths \n = {}",expected.size(),paths.size(),paths);
```

And to my surprise all paths are unique '40 in produces 40 different paths '!

I now printed the set of paths (to get a listing with paths sorted)

```text
40 in produces 40 different paths
["0", "1", "2", "3", "4", "5", "6", "7", "10", "11"]
["0", "1", "2", "3", "4", "5", "6", "7", "11"]
["0", "1", "2", "3", "4", "5", "7", "10", "11"]
["0", "1", "2", "3", "4", "5", "7", "11"]
["0", "1", "2", "3", "4", "5", "8", "11"]
["0", "1", "2", "3", "5", "6", "7", "10", "11"]
["0", "1", "2", "3", "5", "6", "7", "11"]
["0", "1", "2", "3", "5", "6", "8", "11"]
["0", "1", "2", "3", "5", "7", "10", "11"]
["0", "1", "2", "3", "5", "7", "11"]
["0", "1", "3", "4", "5", "6", "7", "10", "11"]
["0", "1", "3", "4", "5", "6", "7", "11"]
["0", "1", "3", "4", "5", "7", "10", "11"]
["0", "1", "3", "4", "5", "7", "11"]
["0", "1", "3", "4", "5", "8", "11"]
["0", "1", "3", "5", "6", "7", "10", "11"]
["0", "1", "3", "5", "6", "7", "11"]
["0", "1", "3", "5", "6", "8", "11"]
["0", "1", "3", "5", "7", "10", "11"]
["0", "1", "3", "5", "7", "11"]
["1", "2", "3", "4", "5", "6", "7", "10", "11"]
["1", "2", "3", "4", "5", "6", "7", "11"]
["1", "2", "3", "4", "5", "7", "10", "11"]
["1", "2", "3", "4", "5", "7", "11"]
["1", "2", "3", "4", "5", "8", "11"]
["1", "2", "3", "5", "6", "7", "10", "11"]
["1", "2", "3", "5", "6", "7", "11"]
["1", "2", "3", "5", "6", "8", "11"]
["1", "2", "3", "5", "7", "10", "11"]
["1", "2", "3", "5", "7", "11"]
["1", "3", "4", "5", "6", "7", "10", "11"]
["1", "3", "4", "5", "6", "7", "11"]
["1", "3", "4", "5", "7", "10", "11"]
["1", "3", "4", "5", "7", "11"]
["1", "3", "4", "5", "8", "11"]
["1", "3", "5", "6", "7", "10", "11"]
["1", "3", "5", "6", "7", "11"]
["1", "3", "5", "6", "8", "11"]
["1", "3", "5", "7", "10", "11"]
["1", "3", "5", "7", "11"]
```

So now I imagine it would be interesting to see what value produces each path?

```text
(412, ["0", "1", "2", "3", "5", "6", "8", "11"])
(415, ["0", "1", "2", "3", "5", "6", "7", "10", "11"])
(416, ["0", "1", "2", "3", "5", "6", "7", "11"])
(421, ["0", "1", "2", "3", "5", "7", "11"])
(422, ["0", "1", "2", "3", "5", "7", "10", "11"])
(423, ["0", "1", "2", "3", "4", "5", "6", "7", "10", "11"])
(424, ["0", "1", "2", "3", "4", "5", "6", "7", "11"])
(429, ["0", "1", "2", "3", "4", "5", "7", "11"])
(430, ["0", "1", "2", "3", "4", "5", "7", "10", "11"])
(433, ["0", "1", "2", "3", "4", "5", "8", "11"])
(438, ["0", "1", "3", "4", "5", "8", "11"])
(441, ["0", "1", "3", "4", "5", "7", "10", "11"])
(442, ["0", "1", "3", "4", "5", "7", "11"])
(447, ["0", "1", "3", "4", "5", "6", "7", "11"])
(448, ["0", "1", "3", "4", "5", "6", "7", "10", "11"])
(449, ["0", "1", "3", "5", "7", "10", "11"])
(450, ["0", "1", "3", "5", "7", "11"])
(455, ["0", "1", "3", "5", "6", "7", "11"])
(456, ["0", "1", "3", "5", "6", "7", "10", "11"])
(459, ["0", "1", "3", "5", "6", "8", "11"])
(460, ["1", "2", "3", "5", "6", "8", "11"])
(463, ["1", "2", "3", "5", "6", "7", "10", "11"])
(464, ["1", "2", "3", "5", "6", "7", "11"])
(469, ["1", "2", "3", "5", "7", "11"])
(470, ["1", "2", "3", "5", "7", "10", "11"])
(471, ["1", "2", "3", "4", "5", "6", "7", "10", "11"])
(472, ["1", "2", "3", "4", "5", "6", "7", "11"])
(477, ["1", "2", "3", "4", "5", "7", "11"])
(478, ["1", "2", "3", "4", "5", "7", "10", "11"])
(481, ["1", "2", "3", "4", "5", "8", "11"])
(486, ["1", "3", "4", "5", "8", "11"])
(489, ["1", "3", "4", "5", "7", "10", "11"])
(490, ["1", "3", "4", "5", "7", "11"])
(495, ["1", "3", "4", "5", "6", "7", "11"])
(496, ["1", "3", "4", "5", "6", "7", "10", "11"])
(497, ["1", "3", "5", "7", "10", "11"])
(498, ["1", "3", "5", "7", "11"])
(503, ["1", "3", "5", "6", "7", "11"])
(504, ["1", "3", "5", "6", "7", "10", "11"])
(507, ["1", "3", "5", "6", "8", "11"])
```

Well, there goes the hope that the start values should arrange themselves in neat ranges with this listing!

But what if we sort the list on input values?

```text
(412, ["0", "1", "2", "3", "5", "6", "8", "11"])
(415, ["0", "1", "2", "3", "5", "6", "7", "10", "11"])
(416, ["0", "1", "2", "3", "5", "6", "7", "11"])
(421, ["0", "1", "2", "3", "5", "7", "11"])
(422, ["0", "1", "2", "3", "5", "7", "10", "11"])
(423, ["0", "1", "2", "3", "4", "5", "6", "7", "10", "11"])
(424, ["0", "1", "2", "3", "4", "5", "6", "7", "11"])
(429, ["0", "1", "2", "3", "4", "5", "7", "11"])
(430, ["0", "1", "2", "3", "4", "5", "7", "10", "11"])
(433, ["0", "1", "2", "3", "4", "5", "8", "11"])
(438, ["0", "1", "3", "4", "5", "8", "11"])
(441, ["0", "1", "3", "4", "5", "7", "10", "11"])
(442, ["0", "1", "3", "4", "5", "7", "11"])
(447, ["0", "1", "3", "4", "5", "6", "7", "11"])
(448, ["0", "1", "3", "4", "5", "6", "7", "10", "11"])
(449, ["0", "1", "3", "5", "7", "10", "11"])
(450, ["0", "1", "3", "5", "7", "11"])
(455, ["0", "1", "3", "5", "6", "7", "11"])
(456, ["0", "1", "3", "5", "6", "7", "10", "11"])
(459, ["0", "1", "3", "5", "6", "8", "11"])
(460, ["1", "2", "3", "5", "6", "8", "11"])
(463, ["1", "2", "3", "5", "6", "7", "10", "11"])
(464, ["1", "2", "3", "5", "6", "7", "11"])
(469, ["1", "2", "3", "5", "7", "11"])
(470, ["1", "2", "3", "5", "7", "10", "11"])
(471, ["1", "2", "3", "4", "5", "6", "7", "10", "11"])
(472, ["1", "2", "3", "4", "5", "6", "7", "11"])
(477, ["1", "2", "3", "4", "5", "7", "11"])
(478, ["1", "2", "3", "4", "5", "7", "10", "11"])
(481, ["1", "2", "3", "4", "5", "8", "11"])
(486, ["1", "3", "4", "5", "8", "11"])
(489, ["1", "3", "4", "5", "7", "10", "11"])
(490, ["1", "3", "4", "5", "7", "11"])
(495, ["1", "3", "4", "5", "6", "7", "11"])
(496, ["1", "3", "4", "5", "6", "7", "10", "11"])
(497, ["1", "3", "5", "7", "10", "11"])
(498, ["1", "3", "5", "7", "11"])
(503, ["1", "3", "5", "6", "7", "11"])
(504, ["1", "3", "5", "6", "7", "10", "11"])
(507, ["1", "3", "5", "6", "8", "11"])
```

Still look like 'all over the place'?

* But maybe that makes sens as we can 'activate' in+X and X-in paths?

I wonder what we get if we trace also the 'inactive' instructions?

* I made path with '!' for instruction index not evaluated (disabled)

```cpp
        if (do_eval(in,instr)) {
            out = candidate;
            path.push_back(std::to_string(i));
        }
        else {
            path.push_back(std::format("!{}",std::to_string(i)));
        }
```

Now we have an interesting path list.

```text
(412, ["0", "1", "2", "3", "!4", "5", "6", "!7", "8", "!9", "!10", "11"])
(415, ["0", "1", "2", "3", "!4", "5", "6", "7", "!8", "!9", "10", "11"])
(416, ["0", "1", "2", "3", "!4", "5", "6", "7", "!8", "!9", "!10", "11"])
(421, ["0", "1", "2", "3", "!4", "5", "!6", "7", "!8", "!9", "!10", "11"])
(422, ["0", "1", "2", "3", "!4", "5", "!6", "7", "!8", "!9", "10", "11"])
(423, ["0", "1", "2", "3", "4", "5", "6", "7", "!8", "!9", "10", "11"])
(424, ["0", "1", "2", "3", "4", "5", "6", "7", "!8", "!9", "!10", "11"])
(429, ["0", "1", "2", "3", "4", "5", "!6", "7", "!8", "!9", "!10", "11"])
(430, ["0", "1", "2", "3", "4", "5", "!6", "7", "!8", "!9", "10", "11"])
(433, ["0", "1", "2", "3", "4", "5", "!6", "!7", "8", "!9", "!10", "11"])
(438, ["0", "1", "!2", "3", "4", "5", "!6", "!7", "8", "!9", "!10", "11"])
(441, ["0", "1", "!2", "3", "4", "5", "!6", "7", "!8", "!9", "10", "11"])
(442, ["0", "1", "!2", "3", "4", "5", "!6", "7", "!8", "!9", "!10", "11"])
(447, ["0", "1", "!2", "3", "4", "5", "6", "7", "!8", "!9", "!10", "11"])
(448, ["0", "1", "!2", "3", "4", "5", "6", "7", "!8", "!9", "10", "11"])
(449, ["0", "1", "!2", "3", "!4", "5", "!6", "7", "!8", "!9", "10", "11"])
(450, ["0", "1", "!2", "3", "!4", "5", "!6", "7", "!8", "!9", "!10", "11"])
(455, ["0", "1", "!2", "3", "!4", "5", "6", "7", "!8", "!9", "!10", "11"])
(456, ["0", "1", "!2", "3", "!4", "5", "6", "7", "!8", "!9", "10", "11"])
(459, ["0", "1", "!2", "3", "!4", "5", "6", "!7", "8", "!9", "!10", "11"])
(460, ["!0", "1", "2", "3", "!4", "5", "6", "!7", "8", "!9", "!10", "11"])
(463, ["!0", "1", "2", "3", "!4", "5", "6", "7", "!8", "!9", "10", "11"])
(464, ["!0", "1", "2", "3", "!4", "5", "6", "7", "!8", "!9", "!10", "11"])
(469, ["!0", "1", "2", "3", "!4", "5", "!6", "7", "!8", "!9", "!10", "11"])
(470, ["!0", "1", "2", "3", "!4", "5", "!6", "7", "!8", "!9", "10", "11"])
(471, ["!0", "1", "2", "3", "4", "5", "6", "7", "!8", "!9", "10", "11"])
(472, ["!0", "1", "2", "3", "4", "5", "6", "7", "!8", "!9", "!10", "11"])
(477, ["!0", "1", "2", "3", "4", "5", "!6", "7", "!8", "!9", "!10", "11"])
(478, ["!0", "1", "2", "3", "4", "5", "!6", "7", "!8", "!9", "10", "11"])
(481, ["!0", "1", "2", "3", "4", "5", "!6", "!7", "8", "!9", "!10", "11"])
(486, ["!0", "1", "!2", "3", "4", "5", "!6", "!7", "8", "!9", "!10", "11"])
(489, ["!0", "1", "!2", "3", "4", "5", "!6", "7", "!8", "!9", "10", "11"])
(490, ["!0", "1", "!2", "3", "4", "5", "!6", "7", "!8", "!9", "!10", "11"])
(495, ["!0", "1", "!2", "3", "4", "5", "6", "7", "!8", "!9", "!10", "11"])
(496, ["!0", "1", "!2", "3", "4", "5", "6", "7", "!8", "!9", "10", "11"])
(497, ["!0", "1", "!2", "3", "!4", "5", "!6", "7", "!8", "!9", "10", "11"])
(498, ["!0", "1", "!2", "3", "!4", "5", "!6", "7", "!8", "!9", "!10", "11"])
(503, ["!0", "1", "!2", "3", "!4", "5", "6", "7", "!8", "!9", "!10", "11"])
(504, ["!0", "1", "!2", "3", "!4", "5", "6", "7", "!8", "!9", "10", "11"])
(507, ["!0", "1", "!2", "3", "!4", "5", "6", "!7", "8", "!9", "!10", "11"])
```

But now I wonder if in fact we DO have similar paths?

NO, still 40 unique paths.

```text
40 in produces 40 different paths
["!0", "1", "!2", "3", "!4", "5", "!6", "7", "!8", "!9", "!10", "11"]
["!0", "1", "!2", "3", "!4", "5", "!6", "7", "!8", "!9", "10", "11"]
["!0", "1", "!2", "3", "!4", "5", "6", "!7", "8", "!9", "!10", "11"]
["!0", "1", "!2", "3", "!4", "5", "6", "7", "!8", "!9", "!10", "11"]
["!0", "1", "!2", "3", "!4", "5", "6", "7", "!8", "!9", "10", "11"]
["!0", "1", "!2", "3", "4", "5", "!6", "!7", "8", "!9", "!10", "11"]
["!0", "1", "!2", "3", "4", "5", "!6", "7", "!8", "!9", "!10", "11"]
["!0", "1", "!2", "3", "4", "5", "!6", "7", "!8", "!9", "10", "11"]
["!0", "1", "!2", "3", "4", "5", "6", "7", "!8", "!9", "!10", "11"]
["!0", "1", "!2", "3", "4", "5", "6", "7", "!8", "!9", "10", "11"]
["!0", "1", "2", "3", "!4", "5", "!6", "7", "!8", "!9", "!10", "11"]
["!0", "1", "2", "3", "!4", "5", "!6", "7", "!8", "!9", "10", "11"]
["!0", "1", "2", "3", "!4", "5", "6", "!7", "8", "!9", "!10", "11"]
["!0", "1", "2", "3", "!4", "5", "6", "7", "!8", "!9", "!10", "11"]
["!0", "1", "2", "3", "!4", "5", "6", "7", "!8", "!9", "10", "11"]
["!0", "1", "2", "3", "4", "5", "!6", "!7", "8", "!9", "!10", "11"]
["!0", "1", "2", "3", "4", "5", "!6", "7", "!8", "!9", "!10", "11"]
["!0", "1", "2", "3", "4", "5", "!6", "7", "!8", "!9", "10", "11"]
["!0", "1", "2", "3", "4", "5", "6", "7", "!8", "!9", "!10", "11"]
["!0", "1", "2", "3", "4", "5", "6", "7", "!8", "!9", "10", "11"]
["0", "1", "!2", "3", "!4", "5", "!6", "7", "!8", "!9", "!10", "11"]
["0", "1", "!2", "3", "!4", "5", "!6", "7", "!8", "!9", "10", "11"]
["0", "1", "!2", "3", "!4", "5", "6", "!7", "8", "!9", "!10", "11"]
["0", "1", "!2", "3", "!4", "5", "6", "7", "!8", "!9", "!10", "11"]
["0", "1", "!2", "3", "!4", "5", "6", "7", "!8", "!9", "10", "11"]
["0", "1", "!2", "3", "4", "5", "!6", "!7", "8", "!9", "!10", "11"]
["0", "1", "!2", "3", "4", "5", "!6", "7", "!8", "!9", "!10", "11"]
["0", "1", "!2", "3", "4", "5", "!6", "7", "!8", "!9", "10", "11"]
["0", "1", "!2", "3", "4", "5", "6", "7", "!8", "!9", "!10", "11"]
["0", "1", "!2", "3", "4", "5", "6", "7", "!8", "!9", "10", "11"]
["0", "1", "2", "3", "!4", "5", "!6", "7", "!8", "!9", "!10", "11"]
["0", "1", "2", "3", "!4", "5", "!6", "7", "!8", "!9", "10", "11"]
["0", "1", "2", "3", "!4", "5", "6", "!7", "8", "!9", "!10", "11"]
["0", "1", "2", "3", "!4", "5", "6", "7", "!8", "!9", "!10", "11"]
["0", "1", "2", "3", "!4", "5", "6", "7", "!8", "!9", "10", "11"]
["0", "1", "2", "3", "4", "5", "!6", "!7", "8", "!9", "!10", "11"]
["0", "1", "2", "3", "4", "5", "!6", "7", "!8", "!9", "!10", "11"]
["0", "1", "2", "3", "4", "5", "!6", "7", "!8", "!9", "10", "11"]
["0", "1", "2", "3", "4", "5", "6", "7", "!8", "!9", "!10", "11"]
["0", "1", "2", "3", "4", "5", "6", "7", "!8", "!9", "10", "11"]
```

But we now have kind of a 'binary' pattern?

```cpp
        using bit_path_t = std::bitset<12>;
        std::vector<bit_path_t> bit_paths;
        for (auto const& path : paths) {
            bit_path_t bit_path{};
            for (int i=0;i<path.size();++i) {
                auto e = path[i];
                bit_path[i] = e.contains("!")?false:true;
            }
            std::print("\n{} {}",bit_path.to_string(),path);
        }
```

Now we can see each path as a binary number with a zero for 'pass through' instructions.

```text
100010101010 ["!0", "1", "!2", "3", "!4", "5", "!6", "7", "!8", "!9", "!10", "11"]
110010101010 ["!0", "1", "!2", "3", "!4", "5", "!6", "7", "!8", "!9", "10", "11"]
100101101010 ["!0", "1", "!2", "3", "!4", "5", "6", "!7", "8", "!9", "!10", "11"]
100011101010 ["!0", "1", "!2", "3", "!4", "5", "6", "7", "!8", "!9", "!10", "11"]
110011101010 ["!0", "1", "!2", "3", "!4", "5", "6", "7", "!8", "!9", "10", "11"]
100100111010 ["!0", "1", "!2", "3", "4", "5", "!6", "!7", "8", "!9", "!10", "11"]
100010111010 ["!0", "1", "!2", "3", "4", "5", "!6", "7", "!8", "!9", "!10", "11"]
110010111010 ["!0", "1", "!2", "3", "4", "5", "!6", "7", "!8", "!9", "10", "11"]
100011111010 ["!0", "1", "!2", "3", "4", "5", "6", "7", "!8", "!9", "!10", "11"]
110011111010 ["!0", "1", "!2", "3", "4", "5", "6", "7", "!8", "!9", "10", "11"]
100010101110 ["!0", "1", "2", "3", "!4", "5", "!6", "7", "!8", "!9", "!10", "11"]
110010101110 ["!0", "1", "2", "3", "!4", "5", "!6", "7", "!8", "!9", "10", "11"]
100101101110 ["!0", "1", "2", "3", "!4", "5", "6", "!7", "8", "!9", "!10", "11"]
100011101110 ["!0", "1", "2", "3", "!4", "5", "6", "7", "!8", "!9", "!10", "11"]
110011101110 ["!0", "1", "2", "3", "!4", "5", "6", "7", "!8", "!9", "10", "11"]
100100111110 ["!0", "1", "2", "3", "4", "5", "!6", "!7", "8", "!9", "!10", "11"]
100010111110 ["!0", "1", "2", "3", "4", "5", "!6", "7", "!8", "!9", "!10", "11"]
110010111110 ["!0", "1", "2", "3", "4", "5", "!6", "7", "!8", "!9", "10", "11"]
100011111110 ["!0", "1", "2", "3", "4", "5", "6", "7", "!8", "!9", "!10", "11"]
110011111110 ["!0", "1", "2", "3", "4", "5", "6", "7", "!8", "!9", "10", "11"]
100010101011 ["0", "1", "!2", "3", "!4", "5", "!6", "7", "!8", "!9", "!10", "11"]
110010101011 ["0", "1", "!2", "3", "!4", "5", "!6", "7", "!8", "!9", "10", "11"]
100101101011 ["0", "1", "!2", "3", "!4", "5", "6", "!7", "8", "!9", "!10", "11"]
100011101011 ["0", "1", "!2", "3", "!4", "5", "6", "7", "!8", "!9", "!10", "11"]
110011101011 ["0", "1", "!2", "3", "!4", "5", "6", "7", "!8", "!9", "10", "11"]
100100111011 ["0", "1", "!2", "3", "4", "5", "!6", "!7", "8", "!9", "!10", "11"]
100010111011 ["0", "1", "!2", "3", "4", "5", "!6", "7", "!8", "!9", "!10", "11"]
110010111011 ["0", "1", "!2", "3", "4", "5", "!6", "7", "!8", "!9", "10", "11"]
100011111011 ["0", "1", "!2", "3", "4", "5", "6", "7", "!8", "!9", "!10", "11"]
110011111011 ["0", "1", "!2", "3", "4", "5", "6", "7", "!8", "!9", "10", "11"]
100010101111 ["0", "1", "2", "3", "!4", "5", "!6", "7", "!8", "!9", "!10", "11"]
110010101111 ["0", "1", "2", "3", "!4", "5", "!6", "7", "!8", "!9", "10", "11"]
100101101111 ["0", "1", "2", "3", "!4", "5", "6", "!7", "8", "!9", "!10", "11"]
100011101111 ["0", "1", "2", "3", "!4", "5", "6", "7", "!8", "!9", "!10", "11"]
110011101111 ["0", "1", "2", "3", "!4", "5", "6", "7", "!8", "!9", "10", "11"]
100100111111 ["0", "1", "2", "3", "4", "5", "!6", "!7", "8", "!9", "!10", "11"]
100010111111 ["0", "1", "2", "3", "4", "5", "!6", "7", "!8", "!9", "!10", "11"]
110010111111 ["0", "1", "2", "3", "4", "5", "!6", "7", "!8", "!9", "10", "11"]
100011111111 ["0", "1", "2", "3", "4", "5", "6", "7", "!8", "!9", "!10", "11"]
110011111111 ["0", "1", "2", "3", "4", "5", "6", "7", "!8", "!9", "10", "11"]
```

I wonder what the path would look like if we track acc as it passes through?

```cpp

// execute

        // ...
        if (do_eval(in,instr)) {
            out = candidate;
            path.push_back(std::to_string(in));
        }
        else {
            path.push_back(std::format("!{}",std::to_string(in)));
        }

    // }

    path.push_back(std::to_string(out));

```

* I added the final out to the path (for looks and to not get confused)

Now we can see how the acc mutates through the program.

```text
100101101110 ["!460", "460", "1078", "1031", "!1544", "1544", "2393", "!2380", "2380", "!2385", "!2385", "2385", "2026"]
110011101110 ["!463", "463", "1075", "1034", "!1547", "1547", "2390", "2383", "!2384", "!2384", "2384", "2385", "2026"]
100011101110 ["!464", "464", "1074", "1035", "!1548", "1548", "2389", "2384", "!2385", "!2385", "!2385", "2385", "2026"]
100010101110 ["!469", "469", "1069", "1040", "!1553", "1553", "!2384", "2384", "!2385", "!2385", "!2385", "2385", "2026"]
110010101110 ["!470", "470", "1068", "1041", "!1554", "1554", "!2383", "2383", "!2384", "!2384", "2384", "2385", "2026"]
110011111110 ["!471", "471", "1067", "1042", "1555", "1547", "2390", "2383", "!2384", "!2384", "2384", "2385", "2026"]
100011111110 ["!472", "472", "1066", "1043", "1556", "1548", "2389", "2384", "!2385", "!2385", "!2385", "2385", "2026"]
100010111110 ["!477", "477", "1061", "1048", "1561", "1553", "!2384", "2384", "!2385", "!2385", "!2385", "2385", "2026"]
110010111110 ["!478", "478", "1060", "1049", "1562", "1554", "!2383", "2383", "!2384", "!2384", "2384", "2385", "2026"]
100100111110 ["!481", "481", "1057", "1052", "1565", "1557", "!2380", "!2380", "2380", "!2385", "!2385", "2385", "2026"]
100100111010 ["!486", "486", "!1052", "1052", "1565", "1557", "!2380", "!2380", "2380", "!2385", "!2385", "2385", "2026"]
110010111010 ["!489", "489", "!1049", "1049", "1562", "1554", "!2383", "2383", "!2384", "!2384", "2384", "2385", "2026"]
100010111010 ["!490", "490", "!1048", "1048", "1561", "1553", "!2384", "2384", "!2385", "!2385", "!2385", "2385", "2026"]
100011111010 ["!495", "495", "!1043", "1043", "1556", "1548", "2389", "2384", "!2385", "!2385", "!2385", "2385", "2026"]
110011111010 ["!496", "496", "!1042", "1042", "1555", "1547", "2390", "2383", "!2384", "!2384", "2384", "2385", "2026"]
110010101010 ["!497", "497", "!1041", "1041", "!1554", "1554", "!2383", "2383", "!2384", "!2384", "2384", "2385", "2026"]
100010101010 ["!498", "498", "!1040", "1040", "!1553", "1553", "!2384", "2384", "!2385", "!2385", "!2385", "2385", "2026"]
100011101010 ["!503", "503", "!1035", "1035", "!1548", "1548", "2389", "2384", "!2385", "!2385", "!2385", "2385", "2026"]
110011101010 ["!504", "504", "!1034", "1034", "!1547", "1547", "2390", "2383", "!2384", "!2384", "2384", "2385", "2026"]
100101101010 ["!507", "507", "!1031", "1031", "!1544", "1544", "2393", "!2380", "2380", "!2385", "!2385", "2385", "2026"]
100101101111 ["412", "460", "1078", "1031", "!1544", "1544", "2393", "!2380", "2380", "!2385", "!2385", "2385", "2026"]
110011101111 ["415", "463", "1075", "1034", "!1547", "1547", "2390", "2383", "!2384", "!2384", "2384", "2385", "2026"]
100011101111 ["416", "464", "1074", "1035", "!1548", "1548", "2389", "2384", "!2385", "!2385", "!2385", "2385", "2026"]
100010101111 ["421", "469", "1069", "1040", "!1553", "1553", "!2384", "2384", "!2385", "!2385", "!2385", "2385", "2026"]
110010101111 ["422", "470", "1068", "1041", "!1554", "1554", "!2383", "2383", "!2384", "!2384", "2384", "2385", "2026"]
110011111111 ["423", "471", "1067", "1042", "1555", "1547", "2390", "2383", "!2384", "!2384", "2384", "2385", "2026"]
100011111111 ["424", "472", "1066", "1043", "1556", "1548", "2389", "2384", "!2385", "!2385", "!2385", "2385", "2026"]
100010111111 ["429", "477", "1061", "1048", "1561", "1553", "!2384", "2384", "!2385", "!2385", "!2385", "2385", "2026"]
110010111111 ["430", "478", "1060", "1049", "1562", "1554", "!2383", "2383", "!2384", "!2384", "2384", "2385", "2026"]
100100111111 ["433", "481", "1057", "1052", "1565", "1557", "!2380", "!2380", "2380", "!2385", "!2385", "2385", "2026"]
100100111011 ["438", "486", "!1052", "1052", "1565", "1557", "!2380", "!2380", "2380", "!2385", "!2385", "2385", "2026"]
110010111011 ["441", "489", "!1049", "1049", "1562", "1554", "!2383", "2383", "!2384", "!2384", "2384", "2385", "2026"]
100010111011 ["442", "490", "!1048", "1048", "1561", "1553", "!2384", "2384", "!2385", "!2385", "!2385", "2385", "2026"]
100011111011 ["447", "495", "!1043", "1043", "1556", "1548", "2389", "2384", "!2385", "!2385", "!2385", "2385", "2026"]
110011111011 ["448", "496", "!1042", "1042", "1555", "1547", "2390", "2383", "!2384", "!2384", "2384", "2385", "2026"]
110010101011 ["449", "497", "!1041", "1041", "!1554", "1554", "!2383", "2383", "!2384", "!2384", "2384", "2385", "2026"]
100010101011 ["450", "498", "!1040", "1040", "!1553", "1553", "!2384", "2384", "!2385", "!2385", "!2385", "2385", "2026"]
100011101011 ["455", "503", "!1035", "1035", "!1548", "1548", "2389", "2384", "!2385", "!2385", "!2385", "2385", "2026"]
110011101011 ["456", "504", "!1034", "1034", "!1547", "1547", "2390", "2383", "!2384", "!2384", "2384", "2385", "2026"]
100101101011 ["459", "507", "!1031", "1031", "!1544", "1544", "2393", "!2380", "2380", "!2385", "!2385", "2385", "2026"]
```

OK, so far soo good. But where do I go from here?

* Is my path now 'traveled edges' in an imagined graph?
* Then, what are my vertices?
* Or maybe my path are visited vertices?
* Well, at least the final member of the path, as it stands, is teh value 2026.
* And: The start vertex is a value.
* But a '!...' is not a value?

    * It stands for an instruction that did NOT execute.
    * So it is kind-of an indication of an 'edge' from value to same value?

Yes, that could be a way forward?

* I could make my path list acc-values 'visited'
* The '!' marking is then not required as the path shows a 'step' (edge?) to the same vertex?
* But it is not 'the same' vertex though, is it?
    * We are at a new instruction!

So the vertex is more like a 'state' as the pair of the current 'acc and instruction'?  

## 20261211

Today we are to run a funny looking program to produce an integer.

* We are to start with an 'ID' as the inout
* And run a 'program' that pridces an 'item number'

See the full puzzle description here [Advent of code 2926 day 11](https://adventofcode.com/2026/day/11)

An example program shows the instructions possible.

```text
acc = acc + 48 if acc < 460
acc = 1538 - acc
acc = 2109 - acc if acc > 1055
acc = acc + 513
acc = acc + -8 if acc > 1554
acc = 3937 - acc
acc = 4773 - acc if acc > 2385
acc = acc + 1 if acc > 2380
acc = 4765 - acc if acc < 2382
acc = acc + -1 if acc < 2384
acc = 4769 - acc if acc < 2385
acc = acc + -359
```

I wonder if a list of tokens could serve as the model of each instruction?

YES, it worked!

```cpp
int64_t eval(int64_t acc,auto instr) {
    auto op = instr[3];
    bool do_eval{true};
    if (instr.size()>5) {
        // if
        if (instr[6]=="acc") {
            auto rhs = std::stoll(instr[8]);
            do_eval = (instr[7] == ">")?(acc > rhs):(acc < rhs);
        }
        else {
            auto lhs = std::stoll(instr[8]);
            do_eval = (instr[7] == ">")?(lhs > acc):(lhs<acc);
        }
    }

    if (not do_eval) return acc;


    if (instr[2]=="acc") {
        auto rhs = std::stoll(instr[4]);
        acc = (instr[3] == "+")?acc+rhs:acc-rhs;
    }
    else {
        auto lhs = std::stoll(instr[2]);
        acc = (instr[3] == "+")?lhs+acc:lhs-acc;
    }

    return acc;
}

```

This produces the answer for part 1 when applied to the program and starting with ID 2026.

Now for part 2 we are to do the inverse.

* We are searching for the inputs that produces the output 2026.
* And want to know how many start values that will end up as 2026 by the program?
* AND: The input can be any number, including negative ones!

So, the search space is HUGE!

How can we look at the program and figure out if and how the search space is actually smaller?

* So the program adds or subtracts.
* And it enables or disables operations based on current value (acc)

It feels like we maybe can reason backwards to see what input that may map to 2026?

```text
-11:acc = acc + 48 if acc < 460
-10: acc = 1538 - acc
 -9: acc = 2109 - acc if acc > 1055
 -8: acc = acc + 513
 -7: acc = acc + -8 if acc > 1554
 -6: acc = 3937 - acc
 -5: acc = 4773 - acc if acc > 2385
 -4: acc = acc + 1 if acc > 2380
 -3: acc = 4765 - acc if acc < 2382
 -2: acc = acc + -1 if acc < 2384
 -1: acc = 4769 - acc if acc < 2385
  0: acc = acc + -359
```

* In step 0 we shall get 2026 if we subtract 359 form the input.
    * This mean the input is offset 359 to 'the right'
    * to get out:2026 we must have in: 2026 + 359 = 2385
* In step -1 we do nothing for in >= 2385
    * So in -1 we cut the input range to in < 2385
    * The operation is out=4769 - in.
    * That is in=4769-out.
    * To produce out:2385 we must have in: 4769-2385 = 2384
    * 2384 is < 2385 so this is possible.
* In step -2 we do nothing if in < 2384
    * The operation is out=in + -1.
    * So in=out - -1 (tricky with the sign)
    * With required out=2384 we get in=2384+1 = 2385.
    * This is NOT < 2384 so this is op is NOP.
* In step -3
    * out = 4765 - in -> in=4765-out.

But I am missing something. We expect the input range to produce required out to GROW.

* And yes it DOES.
* When we have a condition that nullifies an op we actually and the whole range for which nothing happens as possible input!

This far we have identified two things we need.

* We need to evaluate the reverse of an instruction (what in produces an out)
* And we need the notion of a range that can include +/- infinity.
* And we need to iterate the program backwards to get possible input ranges.

Lets start getting a taste of this.

* I struggled to get indexing correct.

    * But I wanted logging as 0,-1,-2...

    ```cpp
            for (int i=program.size()-1;i>=0;--i) {
                auto instr = program[i];
                int off = i-program.size()+1;
                std::print("\n{} : {}",off,instr);
            }

            // Hello from day 11
            // 0 : ["acc", "=", "acc", "+", "-359"]
            // -1 : ["acc", "=", "4769", "-", "acc", "if", "acc", "<", "2385"]
            // -2 : ["acc", "=", "acc", "+", "-1", "if", "acc", "<", "2384"]
            // -3 : ["acc", "=", "4765", "-", "acc", "if", "acc", "<", "2382"]
            // -4 : ["acc", "=", "acc", "+", "1", "if", "acc", ">", "2380"]
            // -5 : ["acc", "=", "4773", "-", "acc", "if", "acc", ">", "2385"]
            // -6 : ["acc", "=", "3937", "-", "acc"]
            // -7 : ["acc", "=", "acc", "+", "-8", "if", "acc", ">", "1554"]
            // -8 : ["acc", "=", "acc", "+", "513"]
            // -9 : ["acc", "=", "2109", "-", "acc", "if", "acc", ">", "1055"]
            // -10 : ["acc", "=", "1538", "-", "acc"]
            // -11 : ["acc", "=", "acc", "+", "48", "if", "acc", "<", "460"]    
            
    ```

Now, how can we reverse the instruction and produce, I suppose, a range of, valid inputs?

* Maybe we can start with just reversing the instruction and get it to produce single in.

    * We want to turn eval: in -> out to reval: out -> in?

To get going I started device a chain of out -> in using a reverse eval.

```cpp
        int64_t out{2026};
        int64_t in{};
        for (int i=program.size()-1;i>=0;--i) {
            auto instr = program[i];
            int off = i-program.size()+1;
            auto in = reval(out,instr);
            std::print("\n{:4} out:{:<4} {:<82} -> in:{}",off,out,instr,in);
            out = in;
        }
```

I wonder, is it possible to parse an instruction and produce a 'reversed one'?

* I refactored so eval is now separate from a new function do_eval.

```cpp
using instr_t = std::vector<std::string>;

bool do_eval(int64_t acc,instr_t instr) {
    bool do_eval{true};
    if (instr.size()>5) {
        // if
        if (instr[6]=="acc") {
            auto rhs = std::stoll(instr[8]);
            do_eval = (instr[7] == ">")?(acc > rhs):(acc < rhs);
        }
        else {
            auto lhs = std::stoll(instr[8]);
            do_eval = (instr[7] == ">")?(lhs > acc):(lhs<acc);
        }
    }
    return do_eval;
}

int64_t eval(int64_t acc,instr_t instr) {
    int64_t result{};
    if (instr[2]=="acc") {
        auto rhs = std::stoll(instr[4]);
        result = (instr[3] == "+")?acc+rhs:acc-rhs;
    }
    else {
        auto lhs = std::stoll(instr[2]);
        result = (instr[3] == "+")?lhs+acc:lhs-acc;
    }

    std::print("\neval({},{}) -> {}",acc,instr,result);

    return result;
}
```

* Then I could re-use eval with a 'reversed' instruction

```cpp
int64_t reval(int64_t out,instr_t instr) {
    int64_t in{};

    auto rinstr = instr;

    auto op = instr[3];
    if (instr[2] == "acc") {
        auto rhs = std::stoll(instr[4]);
        auto rop = (op=="+")?"-":"+";
        rinstr[3] = rop;
        rinstr[4] = std::to_string(rhs);
        in = eval(out,rinstr);
    }
    else {
        auto lhs = std::stoll(instr[2]);
        in = lhs-out;
    }
    
    return in;

}

```

* And break my loop if the reversal is not what we expect.

```cpp
        for (int i=program.size()-1;i>=0;--i) {
            auto instr = program[i];
            int off = i-program.size()+1;
            in = reval(out,instr);
            std::print("\n{:4} out:{:<4} {:<82} -> in:{}",off,out,instr,in);

            auto out_again = eval(in,instr);

            // TEST
            if (out_again != out) {
                break;
            }

            out = in;
        }

```

This passes with no breaks for all example instructions.

* But I am confused?
* It feels to easy?
* We have the expression 'out = in op k' and 'out = k op in'

    * out = in op k, in = out op -k, in = out rop k
    * out = k op in
        * out = k + in, in = out - k
        * out = k - in, in = k - out
        * But I always do out = k - in?

DARN! I dod NOT READ the instructions.

* We have only TWO expressions!
* out = in + X
* out = X - in

So now part 1 can be cleaned up.

```cpp
using instr_t = std::vector<std::string>;

bool do_eval(int64_t in,instr_t instr) {
    bool do_eval{true};
    if (instr.size()>5) {
        // if
        if (instr[6]=="acc") {
            auto Y = std::stoll(instr[8]);
            do_eval = (instr[7] == ">")?(in > Y):(in < Y);
        }
        else {
            auto Y = std::stoll(instr[8]);
            do_eval = (instr[7] == ">")?(Y > in):(Y < in);
        }
    }
    return do_eval;
}

int64_t eval(int64_t in,instr_t instr) {
    int64_t out{};
    if (instr[2]=="acc") {
        // out = in + X
        auto X = std::stoll(instr[4]);
        out = in + X;
    }
    else {
        // out = X - in
        auto X = std::stoll(instr[2]);
        out = X - in;
    }

    std::print("\neval({},{}) -> {}",in,instr,out);

    return out;
}

// ...

    if (part == 1) {
        for (auto const& instr : program) {
            auto candidate = eval(acc,instr);
            if (do_eval(acc,instr)) acc = candidate;
            std::print("\n{} ->  acc:{}",instr,acc);
        }
    }


```


And for part 2 we get a cleaner reval.

```cpp
int64_t reval(int64_t out,instr_t instr) {
    int64_t in{};

    auto op = instr[3];
    if (instr[2] == "acc") {
        // out = in + X
        // in = out - X
        auto X = std::stoll(instr[4]);
        in = out -  X;
    }
    else {
        // out = X - in
        // in = X - out
        auto X = std::stoll(instr[2]);
        in = X - out;
    }
    
    return in;

}

// ...

    if (part == 1) {
        // ...
    }
    else {
        // part 2
        int64_t out{2026};
        int64_t in{};
        for (int i=program.size()-1;i>=0;--i) {
            auto instr = program[i];
            int off = i-program.size()+1;
            in = reval(out,instr);
            std::print("\n{:4} out:{:<4} {:<82} -> in:{}",off,out,instr,in);

            // TEST
            auto out_again = eval(in,instr);
            if (out_again != out) {
                break;
            }

            out = in;
        }
    }
```

OK, so how do we backtrack taking the condition into account?

* What happens with 'out = 4769 - in if in < 2385
* AHA! The condition is already expressed as a condition on in!
* So if we backtrack in to a value 2385 or larger, then this expression is disabled?

So how can we think about this?

* Our log says '-1 out:2385 ["acc", "=", "4769", "-", "acc", "if", "acc", "<", "2385"] -> in:2384'
* So we require in:2384. And the condition is 'in < 2385'.
* So this seems to mean that the in we require is 'valid'?

I tried logging the do_eval value as we backtrack

```cpp
    // ...
    auto possible = do_eval(in,instr);
    std::print("\n{:4} out:{:<4} {:<82} -> {} in:{}",off,out,instr,possible,in);

```

And we now get some false.

```text
  0 out:2026 ["acc", "=", "acc", "+", "-359"]                                                   -> true in:2385
  -1 out:2385 ["acc", "=", "4769", "-", "acc", "if", "acc", "<", "2385"]                         -> true in:2384
  -2 out:2384 ["acc", "=", "acc", "+", "-1", "if", "acc", "<", "2384"]                           -> false in:2385
  -3 out:2385 ["acc", "=", "4765", "-", "acc", "if", "acc", "<", "2382"]                         -> true in:2380
  -4 out:2380 ["acc", "=", "acc", "+", "1", "if", "acc", ">", "2380"]                            -> false in:2379
  -5 out:2379 ["acc", "=", "4773", "-", "acc", "if", "acc", ">", "2385"]                         -> true in:2394
  -6 out:2394 ["acc", "=", "3937", "-", "acc"]                                                   -> true in:1543
  -7 out:1543 ["acc", "=", "acc", "+", "-8", "if", "acc", ">", "1554"]                           -> false in:1551
  -8 out:1551 ["acc", "=", "acc", "+", "513"]                                                    -> true in:1038
  -9 out:1038 ["acc", "=", "2109", "-", "acc", "if", "acc", ">", "1055"]                         -> true in:1071
 -10 out:1071 ["acc", "=", "1538", "-", "acc"]                                                   -> true in:467
 -11 out:467  ["acc", "=", "acc", "+", "48", "if", "acc", "<", "460"]                            -> true in:419
```

* Take '-2 out:2384 ["acc", "=", "acc", "+", "-1", "if", "acc", "<", "2384"] '

    * We require out:2384 which would mean in:2385.
    * But for this in the instruction will NOT be evaluated.
    * Which in turn means that this instruction can NOT be applied to generate out:2384.
    * So when backtracking we should just skip it?

I am confused.

* Where do we get multiple in-values?
* Is it by providing different input further up the stream to activate or deactivate downstream instructions?

Yes, that must be it?

I added so we keep out unchanged when we backtrack through a disabled instruction.

```cpp
            if (possible) out = in;
```

And now we get a start value 413.

```text
  0 out:2026 ["acc", "=", "acc", "+", "-359"]                                                   -> true in:2385
  -1 out:2385 ["acc", "=", "4769", "-", "acc", "if", "acc", "<", "2385"]                         -> true in:2384
  -2 out:2384 ["acc", "=", "acc", "+", "-1", "if", "acc", "<", "2384"]                           -> false in:2385
  -3 out:2384 ["acc", "=", "4765", "-", "acc", "if", "acc", "<", "2382"]                         -> true in:2381
  -4 out:2381 ["acc", "=", "acc", "+", "1", "if", "acc", ">", "2380"]                            -> false in:2380
  -5 out:2381 ["acc", "=", "4773", "-", "acc", "if", "acc", ">", "2385"]                         -> true in:2392
  -6 out:2392 ["acc", "=", "3937", "-", "acc"]                                                   -> true in:1545
  -7 out:1545 ["acc", "=", "acc", "+", "-8", "if", "acc", ">", "1554"]                           -> false in:1553
  -8 out:1545 ["acc", "=", "acc", "+", "513"]                                                    -> true in:1032
  -9 out:1032 ["acc", "=", "2109", "-", "acc", "if", "acc", ">", "1055"]                         -> true in:1077
 -10 out:1077 ["acc", "=", "1538", "-", "acc"]                                                   -> true in:461
 -11 out:461  ["acc", "=", "acc", "+", "48", "if", "acc", "<", "460"]                            -> true in:413
```

BUT: In the puzzle 413 is NOT listed as a possible input value that produced 2026?

I added a check and we have a bug somewhere.

```cpp
        // check
        std::print("\neval({}) = {}",in,execute(in,program));

        // eval(413) = 2029
```

We are slightly off.

Forward:

    2392 -> 2381
    2381 -> 2382

eval(2392,["acc", "=", "4773", "-", "acc", "if", "acc", ">", "2385"]) -> 2381
        ["acc", "=", "4773", "-", "acc", "if", "acc", ">", "2385"] ->  acc:2381
eval(2381,["acc", "=", "acc", "+", "1", "if", "acc", ">", "2380"]) -> 2382
        ["acc", "=", "acc", "+", "1", "if", "acc", ">", "2380"] ->  acc:2382
eval(2382,["acc", "=", "4765", "-", "acc", "if", "acc", "<", "2382"]) -> 2383
        ["acc", "=", "4765", "-", "acc", "if", "acc", "<", "2382"] ->  acc:2382
eval(2382,["acc", "=", "acc", "+", "-1", "if", "acc", "<", "2384"]) -> 2381
        ["acc", "=", "acc", "+", "-1", "if", "acc", "<", "2384"] ->  acc:2381
eval(2381,["acc", "=", "4769", "-", "acc", "if", "acc", "<", "2385"]) -> 2388
        ["acc", "=", "4769", "-", "acc", "if", "acc", "<", "2385"] ->  acc:2388
eval(2388,["acc", "=", "acc", "+", "-359"]) -> 2029
        ["acc", "=", "acc", "+", "-359"] ->  acc:2029
forward_out:2029 is not 2026

Compared to backtrack.


    2381 <- 2392

   0 out:2026 ["acc", "=", "acc", "+", "-359"]                                                   -> true in:2385
eval(2385,["acc", "=", "acc", "+", "-359"]) -> 2026
        ["acc", "=", "acc", "+", "-359"] ->  acc:2026
  -1 out:2385 ["acc", "=", "4769", "-", "acc", "if", "acc", "<", "2385"]                         -> true in:2384
eval(2384,["acc", "=", "4769", "-", "acc", "if", "acc", "<", "2385"]) -> 2385
        ["acc", "=", "4769", "-", "acc", "if", "acc", "<", "2385"] ->  acc:2385
eval(2385,["acc", "=", "acc", "+", "-359"]) -> 2026
        ["acc", "=", "acc", "+", "-359"] ->  acc:2026
  -2 out:2384 ["acc", "=", "acc", "+", "-1", "if", "acc", "<", "2384"]                           -> false in:2385
eval(2385,["acc", "=", "acc", "+", "-1", "if", "acc", "<", "2384"]) -> 2384
        ["acc", "=", "acc", "+", "-1", "if", "acc", "<", "2384"] ->  acc:2385
eval(2385,["acc", "=", "4769", "-", "acc", "if", "acc", "<", "2385"]) -> 2384
        ["acc", "=", "4769", "-", "acc", "if", "acc", "<", "2385"] ->  acc:2385
eval(2385,["acc", "=", "acc", "+", "-359"]) -> 2026
        ["acc", "=", "acc", "+", "-359"] ->  acc:2026
  -3 out:2384 ["acc", "=", "4765", "-", "acc", "if", "acc", "<", "2382"]                         -> true in:2381
eval(2381,["acc", "=", "4765", "-", "acc", "if", "acc", "<", "2382"]) -> 2384
        ["acc", "=", "4765", "-", "acc", "if", "acc", "<", "2382"] ->  acc:2384
eval(2384,["acc", "=", "acc", "+", "-1", "if", "acc", "<", "2384"]) -> 2383
        ["acc", "=", "acc", "+", "-1", "if", "acc", "<", "2384"] ->  acc:2384
eval(2384,["acc", "=", "4769", "-", "acc", "if", "acc", "<", "2385"]) -> 2385
        ["acc", "=", "4769", "-", "acc", "if", "acc", "<", "2385"] ->  acc:2385
eval(2385,["acc", "=", "acc", "+", "-359"]) -> 2026
        ["acc", "=", "acc", "+", "-359"] ->  acc:2026
  -4 out:2381 ["acc", "=", "acc", "+", "1", "if", "acc", ">", "2380"]                            -> false in:2380
eval(2380,["acc", "=", "acc", "+", "1", "if", "acc", ">", "2380"]) -> 2381
        ["acc", "=", "acc", "+", "1", "if", "acc", ">", "2380"] ->  acc:2380
eval(2380,["acc", "=", "4765", "-", "acc", "if", "acc", "<", "2382"]) -> 2385
        ["acc", "=", "4765", "-", "acc", "if", "acc", "<", "2382"] ->  acc:2385
eval(2385,["acc", "=", "acc", "+", "-1", "if", "acc", "<", "2384"]) -> 2384
        ["acc", "=", "acc", "+", "-1", "if", "acc", "<", "2384"] ->  acc:2385
eval(2385,["acc", "=", "4769", "-", "acc", "if", "acc", "<", "2385"]) -> 2384
        ["acc", "=", "4769", "-", "acc", "if", "acc", "<", "2385"] ->  acc:2385
eval(2385,["acc", "=", "acc", "+", "-359"]) -> 2026
        ["acc", "=", "acc", "+", "-359"] ->  acc:2026
  -5 out:2381 ["acc", "=", "4773", "-", "acc", "if", "acc", ">", "2385"]                         -> true in:2392

