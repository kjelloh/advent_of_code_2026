# --- Day 4: Perilous Pier ---

O, so I tried a lot of stuff today (See todays [thinking](../../docs/thinking.md)).

But in the end I came up with a chunking and set disjunction approach.

```cpp
size_t solve_for(std::string barcode) {
    size_t result{barcode.size()};

    // split into larger and larger chunks until we find chunks that all 'match'
    for (size_t size=1;size<barcode.size();++size) {
        std::vector<std::string> chunks{};
        // std::print("\nsize:{}",size);
        for (size_t bx=0;bx<barcode.size();bx += size) {
            // std::print(" at:{}",bx);
            chunks.push_back(barcode.substr(bx,size));
        }
        while (chunks.back().size()<size) chunks.back() += '?';
        // std::print("\nchunks:{}",chunks);

        // calculate pos-vize conjunction
        std::map<size_t,std::set<char>> conjunctions{};
        for (size_t px=0;px<size;++px) {
    
            // Init (all valid)
            for (auto code : COLOURS) {
                conjunctions[px].insert(code);
            }

            // Is there a anon-empty conjunction?
            for (auto const& chunk : chunks) {
                char ch = chunk[px];

                if (ch=='?') continue;

                auto& lhs = conjunctions[px];
                std::set<char> rhs{ch};
                std::set<char> intersection{};
                std::set_intersection(
                        lhs.begin()
                    ,lhs.end()
                    ,rhs.begin()
                    ,rhs.end()
                    ,std::inserter(intersection,intersection.begin())
                );
                lhs = intersection;
                // std::print("\nconjunctions[{}]:{}",px,conjunctions[px]);
                if (lhs.size()==0) break;
            }
            // std::print("\nconjunctions[{}]:{}",px,conjunctions[px]);
        }

        auto has_valid_pattern = std::all_of(
             conjunctions.begin()
            ,conjunctions.end()
            ,[](auto const& entry){
                return entry.second.size() > 0;
            }
        );

        std::print("\nsize:{} has_valid_pattern:{}",size,has_valid_pattern);

        if (has_valid_pattern) {
            std::print("\nvalid:{}\nsize:{}",conjunctions,conjunctions.size());
            result= conjunctions.size();
            break;
        }

    }
    return result;
}
```

I hoped it would be more efficient than it is. But six seconds on a lap-top is acceptable, given my first approach was a dfs or bfs stack-based search that just blew totally out of proportions!