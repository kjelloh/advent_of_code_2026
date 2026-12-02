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

For part 2 I refactored the code so I could ask two questions.

* How far is it from where I am to where I want?

    * The complexity here is that the result is also a new position.

    ```cpp
    std::pair<size_t,size_t> next(std::string const& waypoints,size_t pos,char wp) {
        pos = (pos+1 < waypoints.size())?pos+1:0; // next wrapped
        size_t dist{1};
        while (waypoints[pos] != wp) {
            pos = (pos+1 < waypoints.size())?pos+1:0; // next wrapped        
            ++dist;
        }
        return std::make_pair(pos,dist);
    }
    ```

    * So I decided to return a pair with the new position and the travalled distance.
    * This may be over complicated but for now I stuck to it.

* How far do I travel given a 'program' of waypoints to visit?

    ```cpp
    size_t to_distance(std::string const& waypoints,std::string const& path) {
        size_t result{};
        std::print("\npath:'{}'",path);
        size_t pos{};
        for (char wp : path) {
            size_t dist{};
            std::tie(pos,dist) = next(waypoints,pos,wp);
            std::print(" {}",dist);
            result += dist;
        }
        std::print(" = {}",result);
        return result;
    }
    ```
