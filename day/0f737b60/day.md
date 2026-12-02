# --- Day 2: Fulminating Farmland ---

For full puzzle description see [Advenct of code 2026 day 2](https://adventofcode.com/2026/day/2#part2)

We are to travel a circular list of 'waypoints' as described by a 'program'.

And calculate the total distance travelled.

So we have will have to handle 'wrap around' of the list and still get the distance correct.

A straight forward way of doing this is to increment a *current position* and 'distance counter' step-by-step.

```cpp
    size_t pos{};
    for (char wp : prog) {
        pos = (pos+1 < wps.size())?pos+1:0; // next wrapped
        size_t dist{1};
        while (wps[pos] != wp) {
            pos = (pos+1 < wps.size())?pos+1:0; // next wrapped        
            ++dist;
        }
        std::print(" {}",dist);
        result += dist;
    }
```