# --- Day 6: Obscured Airfield ---

Also see todays [thinking](../../docs/thinking.md).

Today I introduced a Graph type based on an adjacency list.

I also implemented a Dijkstra to assemble shortest distances between vertices on the graph.

I then went FULL BRUTE FORCE and looked for the 'light' that had the smallest 'gross distance' to all other nodes.

```cpp
size_t solve_for(int part,std::istream& in) {
    size_t result{};
    auto model = parse(part,in);
    std::print("\n{}",model.to_string());

    auto gross_distance = [](DijkstraTable const& sp){
        size_t acc = std::accumulate(
             sp.begin()
            ,sp.end()
            ,size_t{0}
            ,[](auto acc,auto const& entry){
                acc += entry.second.distance;
                return acc;
            }
        );
        return acc;
    };

    std::map<size_t,DijkstraTable> sps{};
    size_t min_gross_distance = std::numeric_limits<size_t>::max();
    size_t middle_candidate{0};
    for (auto const& adj : model.adjs()) {
        auto v = adj.first;
        auto sp = dijkstra(model,v);
        auto gross = gross_distance(sp);
        std::print("\nv:{} gross:{}",v,gross);
        if (gross < min_gross_distance) {
            min_gross_distance = gross;
            middle_candidate = v;
        }
        sps[v] = sp;
    }
    result = middle_candidate;

    std::print("\nresult:{}",result);
    return result;
}
```

This was in hindsight SUPER INEFFICIENT.

* The graph has 1681 lights.
* So my solution processes 1681*1861 possible distances.
* I do not even recognize that A to B has the same distance as B to A!

But on my lap-top it runs in about 1s per light-pair.

And it DOES find the right light!

Let's see what we can re-use for part 2?

In [thinking](../../docs/thinking.md) I have now started to suspect we can flood-fill with 'squares-of-lights' until all lights locations are pinned down?