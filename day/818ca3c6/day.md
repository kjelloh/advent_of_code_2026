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



