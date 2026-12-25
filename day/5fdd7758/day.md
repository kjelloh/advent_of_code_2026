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

