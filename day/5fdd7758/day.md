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

Ok, so what is our goal again?

* We are to repair traces.
* Each tile on the board is supposed to be an obstruction or a trace.
* And a trace is never a junction (it only connects one end to the next).

And, I assume a broken trace can't have been an obstruction before it broke?

* Also, we can't expect to be able to repair all broken traces?

So this is somewhat 'sudoku like?

* That is, we can make better and better guess the fewer 'unknowns' we have?

So we have an example to learn from.

```text
...#..
......
F...F.
L..7..
......
...#..
```

* First we see that all '.' are the ones to repair.
* The four corners must be 'corner traces'?

  * They have two ends that must connect to the board.
  * This is because two directions are outside the board (so can't be connection)?

From this we may speculate what our 'state' should be able to model?

* It should model the number of possible connections?

  * This middle trace has only one possible connection?

  ```text
  ###
  #.#
  ...
  ```

  * Does this mean it can't be a trace (we don't allow dead end traces)?

* Maybe it should be able to model possible shapes it can be?

  * The example shows this upper left corner can only be a 'F' shape'

  ```text
  ...       ->      F..
  ...               ...
  ```

  * The example shows the left of this obstruction must be shape '7'

  ```text
  ...#      ->      ..7#
  ....              ....
  ```

  * Because (2 possible that are left-and-down)

* AHA! We need to also model edges?

  * So we know 2 'edges' are possible (and the edges are LEFT and DOWN)

So we can combine this information into a list of possible edges?

Lets go through the examples and see if 'possible edges' is enough to guide us?

* The trace between 'F' and '7' must be a '-'

  * Because possible contains LEFT and RIGHT

  ```text
  F.7#
  ....
  ```

To get a feel for this problem I can now examine possible 'edges' for each broken tile?

* First make a model of all the broken tiles.
* Then generate 'possible edges' for these broken tiles.
* Log them so I can take a look?

I already get a hunch we will end up with a breadth first search with a priority queue?

* Breadth first because we 'repair' those we can to progress.
* Priority queue because we focus on those that can be repairable.

  * That is, we wait with tiles with to many unknowns.

But lets take this one small step at a time!

* Why not make a state with a broken tile position paired with a list of possible 'edges' to connect too?

Can we make this compile?

```cpp
    bool P1Test_solve_test_in_0() {
        P1Test tf{};
        tf.SetUp();
        if (to_possible(tf.model[0][0][0]) != possible_t{{'F'}}) return false;
        // ...
```

* That is, the upper left corner tile has only shape 'F' as possible.
* Do we need both a way to detect possible shapes as well as possible edges?

I think I will go with both?!

So can we make something like this compile?

```cpp
    bool P1Test_solve_test_in_0() {
        P1Test tf{};
        tf.SetUp();
        if (to_possible_edges(tf.model[0][0][0]) != possible_t{Edge::B,Edge::R}) return false;
        if (to_possible_shapes(to_possible_edges(tf.model[0][0][0])) != possible_t{{'F'}}) return false;
        // ...

```

A short time later I get this design.

```cpp
    enum class Edge {
         Unknown
        ,LEFT
        ,TOP
        ,RIGHT
        ,BOTTOM
        ,Undefined
    }; // Edge
    using edges_t = std::vector<Edge>;

    edges_t to_possible_edges(vec_t pos,Model const& model) {
        return edges_t{};
    }

    using shapes_t = std::vector<char>;

    shapes_t to_possible_shapes(edges_t const& edges) {
        return shapes_t{};
    }

    bool P1Test_solve_test_in_0() {
        P1Test tf{};
        tf.SetUp();
        if (to_possible_edges({0,0},tf.model[0]) != edges_t{Edge::BOTTOM,Edge::RIGHT}) return false;
        if (to_possible_shapes(to_possible_edges({0,0},tf.model[0])) != shapes_t{'F'}) return false;
        // ...

```

* to_possible_edges now takes the model and a position and returns possible edges
* to_possible_shapes takes edges and returns possible shapes.
* Shapes are still just the character 'F','L', ... representing the shape.
* Edges are a strongly typed enum with easy to read LEFT,RIGHT,TOP,BOTTOM for edges.

Now let's implement them!

I got this far and realized something!!

```cpp
    edges_t to_possible_edges(vec_t pos,Model const& model) {
        edges_t result{};
        auto const R = model.size();
        auto const C = (model.size()>0)?model[0].size():0; 
        auto [r,c] = pos;
        for (auto [dr,dc] : std::vector<vec_t>{{0,-1},{-1,0},{0,1},{1,0}}) {
            auto nr = r+dr;
            auto nc = c+dc;

            if (nr<0) continue;
            if (nc<0) continue;
            if (nr>=R) continue;
            if (nc>=C) continue;
            char ch = model[nr][nc];
            switch (ch) {
                case '#': continue;
                case '.': /* So which edge is this again? */ break;
                case 'F': /* Can we connect? */ break;
                // ...
            }

        }
        return result;
    }

```

* I need a way to map a direction to an Edge type!

  * If time in the direction of dr,dc is a '.' we may later be able to connect?

* I need a way to determine if I can connect to a neighboring shape!

  * So if I have a shape '-' to the left I may connect.
  * But if the shape to the left is 'J' I can NOT.

Hm... What are the operations and models I need to implement such logic? What questions do I need to answer?

* What edges is at direction dr,dc?
* What is the foreign Edge to my Edge?

  * That is, what is the adjacent edge to my LEFT edge?

* Does shape S have edge Edge?

  * So I can ask, does neighboring shape S have the edge foreign to my free edge?

I suppose there may be some primitives actually best suited for these operations?

* I know I implemented 'pipes' in day 12.
* With these I could model a shape as a pair of edges.
* Is this an efficient approach here?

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

