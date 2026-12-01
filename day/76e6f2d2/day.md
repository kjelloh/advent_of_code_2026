# --- Day 1: Dusty Shed ---

```#76e6f2d2```

## 20261201

See [Advent of Code 2026 Day 1](https://adventofcode.com/2026/day/1)

Our input is a list of integer identifiers, one per line.

We can parse this using C++ input stream operator '>>' to a string.

```cpp
std::vector<std::string> in_to_tokens(std::istream& in) {
    std::vector<std::string> result{};
    std::string token{};
    while (in >> token) result.push_back(token);
    return result;
}
```

This will silently filter out (ignore) any white spaces including new lines.

Then we need the frequency of each identifier. We can calculate this by mapping each one to a counter and go through the list counting each value.

```cpp
    std::map<int,size_t> histogram{};
    for (auto id : ids) {
        auto int_id = std::stoi(std::string(id));
        ++histogram[int_id];
    }
```

The std::map index operator '[]' will create each instance we refer to. So we map only the identifier values that are actually in the list (potential sparse list/map).

The most direct approach is thyen to sort the mapped identifiers based on their frequency.

```cpp
    std::vector<std::pair<int,size_t>> sorted(histogram.begin(),histogram.end());
    std::sort(
         sorted.begin()
        ,sorted.end()
        ,[](auto const& lhs,auto const& rhs){
            return (lhs.second < rhs.second);
        }
    );
```

Here we rely on knowing that an std::map exposes each entry as an std::pair.

So then we can use the specialisation of std::sort that accepts a predicate comparing two such entries where we know that 'second' is our mapped counter. 

Finally for part 1 we use the three most frequent and for part the the three least frequent identifiers.

```cpp
    auto id_count = sorted.size();
    std::print("\nmost common {} {} {}",sorted[id_count-1],sorted[id_count-2],sorted[id_count-3]);
    std::print("\nleast common {} {} {}",sorted[0],sorted[1],sorted[2]);
```

This works for a compiler that implements std::print for standard containers (in this case the pairs).

```text
most common (57, 6) (43, 5) (76, 4)
least common (55, 1) (45, 2) (78, 3)
```

And so the part 1 and 2 results are the product of the selected identfiers (being the 'first' member of each mapped pair).

```cpp
    auto p1 = sorted[id_count-1].first * sorted[id_count-2].first * sorted[id_count-3].first;
    auto p2 = sorted[0].first * sorted[1].first * sorted[2].first;
```

But as usual in C++ we have soo many alternatives to accomplish these results.

* We could have kept a teller of the most and least frequent identifiers as we counted them.
    * In this way we would not need to sort the whole list at the end (to get just the three most and least frequent).
* We could probably have iterated with forward and reverse iterators and performed the product over three such iterations.
    * Although this feels suboptimal as we still made the wasteful sort-all operation.
    * And picking three is so simple anyways so iterating for this saves us very little I think.
