# --- Day 5: Rhythmic Factory ---

For complete puzzle description see [Advent of code 2026 day 5](https://adventofcode.com/2026/day/5).

I went with a to-the-point parsing of the input.

* Once I had the tokens I stripped the '[]'.

```cpp
            auto button_text = token.substr(1,token.size()-2);
```

* Then I simply examined the text in an if-else chain.

```cpp
            if (button_text.contains("->")) {
                auto src_digit = button_text[0];
                auto target_digit = button_text[3];
                std::print(" REPLACE {} with {}",src_digit,target_digit);
            }
            else if (button_text.contains("oct")) {
                std::print(" Toggle Oct");
            }
            // ... and so on
```

To try all permutations of three buttons I went with the easiest to just do all permutations and pick the first three.

```cpp
        std::set<size_t> seen{};
        // Try all permutations of three
        size_t take{};
        std::sort(button_texts.begin(),button_texts.end());
        do {
            std::print("\ntake:{}",++take);
            Microwave mv{};
            mv = mv.on_button_text(button_texts[0]);
            mv = mv.on_button_text(button_texts[1]);
            mv = mv.on_button_text(button_texts[2]);
            seen.insert(mv.display_value());
        } while (std::next_permutation(button_texts.begin(),button_texts.end()));

        result = seen.size();
```

* Yes, we get duplications
* But the search space is 6! (720) for examples and 9! (362 880) for my real input.

