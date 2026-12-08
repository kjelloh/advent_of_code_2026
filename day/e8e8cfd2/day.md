# --- Day 8: Word Pass ---

So today I take NO CHANCES!

* I will REALLY try to not jump to conclusions!
* And I will do my VERY BEST to TEST each small step towards the solution.

I have now resigned and accepted I have a STRoNG tendency to aim for the fancy by-the-book design. When I instead should base my solution on known algorithms but integrate and exapnd on them in  samll steps as I go!

* Operating on a living patient!
* Verify each small step that keeps my solution 'alive' and thriving.

So ok, I feel stupid! But now I have rigged my solution to parse and iterate to produce the example result.

* I use a neutral C++ container as my model.

    ```cpp
    // seed,start,length
    using Model = std::tuple<std::string,int,int>;
    ```

    * This allows me to easily std::print it for tracing.
    *  No need for special'to_string' or named member variables.

* I parse with to-the-point triggering on line text content.

```cpp
        auto tokens = to_splits_view(line,' ');

        if (line.contains("Seed")) {
            seed = std::string(tokens[1]);
        }
        else if (line.contains("start")) {
            start = std::stoi(std::string(tokens[2]));
        }
        else if (line.contains("length")) {
            length = std::stoi(std::string(tokens[2]));
        }
        result = {seed,start,length};
```

* I found an iterable step to progress the password generation in a google test.

```cpp
    TEST_F(P1Test,test_driven_dev) {
        auto [seed,start,length] = model;
        std::string current = seed;
        size_t step{1};

        // Step 1:
        // abcde
        // ^    v
        // abcdea

        {
            auto ix = step-1;
            auto lx = step;
            std::string_view snippet{&current[ix],lx};
            auto next = current + std::string(
                snippet.rbegin()
                ,snippet.rend()
            );
            EXPECT_EQ(next,EXPECTED[ix]);

            current = next;
            ++step;
        }
        // ...
```

* The C++ reverse iterator came in handy here.

    * std::string can be extended with '+'.
    * An std::string can be created from a begin and end iterator

    ```cpp
                auto next = current + std::string(
                    snippet.rbegin()
                    ,snippet.rend()
                );
    ```
    * And the rbegin() and rend() returns 'reverse' iterators (just what we need) 

So now I can loop all steps and get my test check each step intermediate result.

```cpp
        auto [seed,start,length] = model;
        std::string current = seed;

        for (size_t step=1;step<=EXPECTED.size();++step) {
            auto ix = step-1;
            auto lx = step;
            std::string_view snippet{&current[ix],lx};
            auto next = current + std::string(
                snippet.rbegin()
                ,snippet.rend()
            );
            std::print("\n\tstep:{} -> next:'{}'",step,next);
            std::print("\n");
            EXPECT_EQ(next,EXPECTED[ix]);

            current = next;
        }

        auto answer = current.substr(start-1,length);
        EXPECT_EQ(answer,"dceacbed");

```

From which I can implement the solver.

```cpp
std::string solve_for(int part,Model model) {
    std::string answer{"??,??"};
    std::print("\nsolve_for: {}",model);

    if (part==1) {
        auto [seed,start,length] = model;
        std::string current = seed;

        for (size_t step=1;true;++step) {
            auto ix = step-1;
            auto lx = step;
            std::string_view snippet{&current[ix],lx};
            auto next = current + std::string(
                snippet.rbegin()
                ,snippet.rend()
            );

            current = next;

            if (current.size() > (start-1+length)) {
                answer = answer = current.substr(start-1,length);
                break;
            }

            if (step>10000) {
                answer = std::format("FAILED: too many steps:{}",step);
                break;
            }
        }

    }
    else {
    }

    std::print("\nanswer:{}",answer);
    return answer;
}
```