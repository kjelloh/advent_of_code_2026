# --- Day 9: Peaceful Parlor ---

## 20261225

OK, Where are we?

* My program seems to throw an exception?
* Why?

OH! I have the 'old' design with google test executed on no input args?

```cpp
        if (argc == 1) {
            auto result = test::run_selected_tests(1);
            // ...

```

But my 'new' architecture feed the in.txt file name to the app.

```sh
./run.zsh in.txt
```

With my run-script just passing the args through.

```sh
cmake -S . -B build
cmake --build build && ./build/day_9 "$@"
```

OK. So should I keep the google tests?

* You know what? I kind-of think I should!
* I am in the mood to make my coding as lean and clean as possible!
* And adding google test is just to much hustle!
* And it puts me 'further' from the task at hand!

```cpp
int main(int argc,char* argv[]) {
    std::print("\n-------------------------------");
    std::print("\nHello from day {}",DAY);
    std::print("\n-------------------------------");
    std::print("\n\n");
    try {
        std::print("\nTEST:{}",test::run_selected_tests());
    }
    catch (std::string const& s) {
        std::print("\n{}",s);
    }
    catch (...) {
        std::print("ERROR: General Exception caught");
    }
    std::print("\nBYE!");
    return 0;

```

```cpp
    bool run_selected_tests() {
        bool result{};

        const std::string SELECTED_TEST{"test_driven_dev"};

        return result;      
    }
```

Now I can refactor my google tests into plain bool-returning functions?

I can simply take the macro-generated google test.

```cpp
    TEST(p1,parse_test_in) {
        std::istringstream in{test_in[0]};
        auto s = in_to_string(in);
        auto model = parse(1, s);
        print(model);
        std::println("");
    }
```

And just make it into a plain bool-returning function?

```cpp
    bool p1_parse_test_in() {
        bool result{};
        std::istringstream in{test_in[0]};
        auto s = in_to_string(in);
        auto model = parse(1, s);
        print(model);
        std::println("");
        return result;
    }
```

YES. No problems at all!

* So I did the same thing with all the other google test functions.

I refactored the class that setup the test fixture for previous TEST_F functions.

```cpp
    class P1Test  {
    public:

        std::vector<Model> model{};
        std::vector<Model> repaired{};

        void SetUp() {
            for (auto const& in_s : test_in) {
                std::istringstream in{in_s};
                // static so that it stays put while parsing on it with std::string_view
                auto s = in_to_string(in);
                model.push_back(parse(1, s));
            }
            for (auto const& in_s : expected_in) {
                std::istringstream in{in_s};
                // static so that it stays put while parsing on it with std::string_view
                auto s = in_to_string(in);
                repaired.push_back(parse(1, s));
            }
        }
    };
```

Then I could write my test cases to still use the fixture as-is.

```cpp
    bool P1Test_test_driven_dev() {
        P1Test tf{};
        tf.SetUp();
        if (to_print_time(tf.repaired[0]) != 290521) return false;
        if (to_print_time('J',25,2) != 26338) return false;
        if (to_print_time(tf.repaired[2]) != 50104) return false;
        return true;
    }
```

I now discover I am next to implement an actual 'solver'

```cpp
    bool run_selected_tests() {

        // if (not p1_parse_test_in()) return false;
        // if (not P1Test_test_driven_dev()) return false;
        if (not P1Test_solve_test_in_0()) return false;
        // if (not P1Test_solve_test_in_1()) return false;
        return true;      
    }
```

```text
-------------------------------
Hello from day 9
-------------------------------


solve_for: 6 x 6
answer:??,??
TEST:false
BYE!
```

I currently have no way of testing that my 'repair' results in the one expected in the examples?

* Should I refactor my code to have a 'to_repaired' function to tst separately?

YES.

```cpp
    Model to_repaired(Model const& broken) {
        Model result{};
        std::print("\nto_repaired");
        print(result);
        return result;
    }

    bool P1Test_solve_test_in_0() {
        P1Test tf{};
        tf.SetUp();
        if (to_repaired(tf.model[0]) != tf.repaired[0]) return false;
        // ...
  
```

I also fixed print to handle an empty model.

```cpp
void print(Model model) {
    for (auto const& row : model) {
        std::print("\n{}",row);
    }
    auto R = model.size();
    size_t C = R>0?model[0].size():0;
    std::print("\nR:{} x C:{}",R,C);
}
```

## 20261209

Oh my!

We are to PARTIALLY repair a damaged PCB. And then calculate how long it would take to print the replacement.

See the full puzzle description [Advent of code 2026 day 9](https://adventofcode.com/2026/day/9).

Let's look at the example.

```text
  0123456
0 ...#..
1 ......
2 F...F.
3 L..7..
4 ......
5 ...#..
```

What are the rules?

* Every tile shall be an obstruction '#' or a trace "|-F7LJ" (horizontal, vertical, corners)
* Every '.' is a damaged trace and should be repaired.
* Each tile is connected to two other tiles (no T-shapes)
    * So we are to determine the tile that repairs a '.'
* But there seems to be tiles we are not able to determine?

The best we can do is supposed to be:

```text
  0123456
0 F-7#F7
1 L.....
2 F..JF.
3 L..7..
4 F.....
5 L-J#LJ
```

