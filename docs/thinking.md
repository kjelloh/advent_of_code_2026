# Advent of Code 2026 Thinking

I find 'thinking by writing' is a valuable tool to figure stuff out and get a record of what I have done (and why)

* The puzzles can be read in full at [Advent of code 2026](https://adventofcode.com/2026/).
* I aim at only using manual look-up at [cppreference.com](https://cppreference.com)

## 20261218

I have found a refactoring method to break out code to a function in small steps that keeps the 'patient alive'.

I applied it to break out Dijkstra in day 12.

* First I move the code into a local lambda and CAPTURE by reference all dependencies.

```cpp
    auto to_shortest_path = [&result,&S,trace,&grid_of_traced](){
        // All code here
    }; // to_shortest_path

    to_shortest_path(); // Call here

```

* Now we have the exact same behavior but moved into a lambda.

* Now we can 'empty out' the captured variables

First I want the lambda to return the result (and NOT modify outer result in place).

* Now my method showed it's value!

    * We only insert a trace into result IF one exists edge-to-edge.
    * So the return type needs to be an optional!

    ```cpp
            auto to_shortest_path = [&S,trace,&grid_of_traced]() -> std::optional<size_t> {
                std::optional<size_t> best{};
                // ...
                        // There?
                            best = distance + step_cost;
                            break; // Dijkstra, bfs = first END is the best we can do

                // ...
                return best;

            }; // to_shortest_path

            if (auto maybe_best = to_shortest_path()) result[trace] = maybe_best.value();

    ```    

Now I can empty out the other captured variables

```cpp
    auto to_shortest_path = [](size_t S,char trace,traceds_grid const& grid_of_traced) -> std::optional<size_t> {
        // ...
    };
    if (auto maybe_best = to_shortest_path(S,trace,grid_of_traced)) result[trace] = maybe_best.value();

```

Now I am free to move the lambda out and make it into a normal function!

```cpp
using traceds_grid = std::vector<std::vector<traced_t>>; // grid of traced_t
std::optional<size_t> to_shortest_path(size_t S,char trace,traceds_grid const& grid_of_traced) {
    // ...
}

```

## 20261213

I gave up on recursive data type for day 12.

I DID IT AGAIN!

* I decided on a fancy data type BEFORE I actually know what model I need?
* I PROMISED myself to just follow the leads in the puzzle.
* But I did NOT.

I could have done all the initial steps using a plain string grid!

* This would have allowed me to try up to the 125x125 grid with no storage nor data type problems.

## 20261210

Today I went really basic and wrote my solution cpp-file from scratch.

* No fancy template architecture
* No fancy named types

I felt free and confident! So far SO NICE to just do nothing more than just enough to progress with the problem! 

## 20261206

Today I decided to add google test to my day project.

* The google test documentation hinted me in the right direction.
* I need to use cmake so I created the CMakeLists.txt file based on google test docs

As usual the semantics of cmake is almost totally opaque to me?

* I used another project of mine with google test built in to the main.cpp file
* That is, I manually called google test framework from main.

```cpp
int main(int argc,char* argv[]) {
    std::print("Hello from day {}",DAY);

    {
        ::testing::InitGoogleTest(&argc,argv);

        int result = RUN_ALL_TESTS();        
        auto all_pass = (result == 0);
            
        std::cout << "All tests " << (all_pass ? "PASSED" : "FAILED") << std::endl;
        return all_pass; 
    }
```

* And the google test macro for a dummy test

```cpp
// Demonstrate some basic assertions.
TEST(HelloTest, BasicAssertions) {
  // Expect two strings not to be equal.
  EXPECT_STRNE("hello", "world");
  // Expect equality.
  EXPECT_EQ(7 * 6, 42);
}
```

That seems to do the trick?

```sh
Hello from day day X[==========] Running 1 test from 1 test suite.
[----------] Global test environment set-up.
[----------] 1 test from HelloTest
[ RUN      ] HelloTest.BasicAssertions
[       OK ] HelloTest.BasicAssertions (0 ms)
[----------] 1 test from HelloTest (0 ms total)

[----------] Global test environment tear-down
[==========] 1 test from 1 test suite ran. (0 ms total)
[  PASSED  ] 1 test.
All tests PASSED
```

So it took some time to iron out all the small issues to make google test integrate as I want it.

But now I have both google test and a Graph type with a graph as an adjacency list from the parsed input.

I can now investigate the adjacency list for the test input.

```text
(1, {3, 4, 6})
(2, {5, 9})
(3, {1, 8})
(4, {1, 9})
(5, {2, 6, 7})
(6, {1, 5, 8, 9})
(7, {5, 8})
(8, {3, 6, 7})
(9, {2, 4, 6})
```

I wonder what makes vertex 6 to be in the 'middle'?

* Is it because it has the most edges to other vertices?
* Or is it because it is connected to all other vertices?

NO! There is something else. It has something to do with being 'inside' a 'perimeter'?

* In the example we can view the graph as a square ith a perimeter and node 6 inside it. 

```text
4--9--2
|  |  |
1--6--5
|  |  |
3--8--7
```

So I went with looking for the vertex that is 'closest' to all other nodes.

* Took me a while to implement dijkstra for getting shortest path to each node from any node.
* Then accumulating a gross distance for the dijkstra table over node distances

This works for the example.

* BUT: As usual I totally fail to grasp the complexity of the actual input
* It searches a TOO LARGE space!

In hindsight it is obvious!

* Looking for the cartesian product of all nodes in the graph is just STUPID!

So what is a smarter approach?

You know what? I actually ran my solution on the input!

* AND: It got the CORRECT answer!
* SO: My thinking was in some sense correct?

In part 2 we are to 'orient the grid'?!!

* So it seems I was to unsensitive the the term 'GRID'?
* I now assume the graph can in fact be placed to form a rectangular GRID?!
    * Then outer corner lights are connected to two lights.
    * Non corner perimeter lights are connected to three lights.
    * Inner lights are all connected to four other lights.

Ok, so I am now sure the graph can in fact be mapped onto a rectangular grid!

For part 2 we are to fixate the lights with ID 1,2,3 onto pre-defined coordinates on the grid.

* Then we are to determine the grid coordinates for light with ID 2026.

Question is, How do I 'flatten' or map the graph onto the grid?

* Maybe I can iterate from the three fixated light positions?
* And then 'flood fill' the rest of the graph onto the grid?

DARN! For part 2 the solution is a 2D coordinate!!

* So I can't reuse the return type size_t from part 1!!

Is this a sign that the puzzle is designed to confuse AI.

* IT SURELY CONFUSES ME!
* Things I have done keeps becoming har to re-use?!!!

I suppose I can refactor the code to answer with a string?

Now when that is done I can start picking this part 2 problem apart.

I introduced a 'graph to grid' function.

```cpp
//  {1,{47,30}}
// ,{2,{29,59}}
// ,{3,{56,35}}
using Vec = std::tuple<size_t,size_t>;
using Grid = std::map<Vec,size_t>;
Grid flatten_graph_to_grid(
     Graph const& graph
    ,Grid const& init_grid) {
    Grid result{};

    // 'flood fill' mapping of graph vertices to grid coordinates
    for (auto const& entry : init_grid) {
        std::print("\n\t{} connections:{}",entry,graph.adjs().at(entry.second));

    }

    return result;
}
```

With this I could see that the fixated lights have two or three neighbors.

```text
        ((29, 59), 2) connections:{5, 9}
        ((47, 30), 1) connections:{3, 4, 6}
        ((56, 35), 3) connections:{1, 8}

```

Now given the graph is a rectangular grid this means these are on the perimeter!

* Light 2 is a corner (two neighbors 5,9) and at grid 29,59
* Light 1 is a perimeter (three neighbors 3,4,6) and at grid 47,30
* Light 3 is a corner (two neighbors 1,8) and at grid 56,35

WAIT! Now I am analyzing the REAL INPUT *sigh*!

DARN! Nothing can be kept as a base design!

* For part 2 both the graph AND what id to pin down DIFFERS!

I will have to implement the solution parts in tests!

For the example I get a simpler grid to investigate.

"In the above example, if you were to instead place the light with 
 ID 1 at 11,20, place the light with ID 2 at 10,22, 
 and place the light with ID 3 at 12,20, 
 then the light with ID 7 would end up at coordinates 12,22."

```text
        ((10, 22), 2) connections:{5, 9}
        ((11, 20), 1) connections:{3, 4, 6}
        ((12, 20), 3) connections:{1, 8}
```

* Light 2 is a corner (two neighbors 5,9) and at grid 10,22
* Light 1 is a perimeter (three neighbors 3,4,6) and at grid 11,20
* Light 3 is a corner (two neighbors 1,8) and at grid 12,20

OK, so the same light ID:s but on a smaller grid.

```text
        0         1         2
        01234567890123456789012
   00   .......................
    1   .......................
    2   .......................
    3   .......................
    4   .......................
    5   .......................
    6   .......................
    7   .......................
    8   ..........................
    9   ..........................
   10   ......................2... And two neighbors 5,9
    1   ....................1..... And three neighbors 3,4,6 
    2   ....................3..... And two neighbors 1,8
    3   .......................
    4   .......................
    5   .......................
    6   .......................
    7   .......................
    8   .......................
    9   .......................
   20   .......................
    1   .......................
    2   .......................

```

NO! These are not corners or perimeters?!

* We have a SPARSE GRID!
    * That is, having only two connections does NOT mean it is a corner?
* What we know is that 1 and 3 are connected.
* And in the example they are just one row apart.

So how do we place our bets to fill in the coordinates?

* Light 3 has only one unlocated neighbor 8.
* Light 1 has two unlocated neighbors 4,6
* Light 2 has two unlocated neighbors 5,9.

What does this entail?

WAIT! We have a nit-bit of a clue in the puzzle text!

* Directly connected lights are all the same distance apart.
* and the wires neatly form squares with lights at the corners.

AHA! We have 1 and 3 directly connected!

* 1 and 3 are directly connected (distance 1,0)
* And wires neatly form squares with lights at the corners.
* And directly connected lights are ALL the sam distance apart.

So 1 and 8 must be corners of a 1x1 square?

```text
   10   ......................2... And two neighbors 5,9
    1   ....................1..... And three neighbors 3,4,6 
    2   ...................x3x.... And two neighbors 1,8 (8 at one of x)
    3   ....................x..
    4   .......................

```

AHA!

* 2,5,9 are corners of a square (equidistance)
* 1,3,4,6 are corners of another square (equidistance)
* 3,8 are also corners of a square (equidistance)

```text
   10   ......................2... And two neighbors 5,9
    1   ....................1..... And three neighbors 3,4,6 
    2   ...................x3x.... And two neighbors 1,8 (8 at one of x)
    3   ....................x..
    4   .......................
```

Does this mean our candidates are all squares?

* We are to identify more and more complete squares until we have pinned down all lights?


## 20261205

See [Advent of code 2026 day 5](https://adventofcode.com/2026/day/5).

Today we are to find all values obtainable by pressing three buttons from a set of available buttons (in the puzzle these are on a 'microwave' to enter timer values).

```text
[9] [*9] [/2] [1->9] [oct] [bksp]
```

Now these are more like operations or instructions.

I wonder how we can represent them?

* We operate on the current 'display value'
* Some operations change this value mathematically.
* Some operates on the shown value digits.

So we need to be able to treat the value numerically and also as text.

We also need to represent the operations somehow.

* [9]       Append number to current value as text (123 becomes 1239)
* [*9]      Multiply value by 9
* [/2]      Divide value by 2
* [1->9]    Replace any digit '1' with the digit '9'
* [oct]     Toggle between showing the value in octal mode or decimal mode
* [bksp]    Remove the last digit of the displayed value

Should we go with an std::variant or an enum-in-struct?

And we need to parse the buttons.

It turned out a simple to-the-point search in if-else did the job just fine.

Now we need a model of the 'microwave'.

* We need to create or reset the microwave to try different button combinations.
* We need the microwave to either mutate itself or return a mutated self from actin on a button.
* We need a way to read out the current displayed value as an integer. 

DARN! NO! We need to be careful with the octal vs decimal representation!

* We care about the possible displayed digits, NOT the value!
* So it seem I should operate on the display value as a string? 

But then the requested 'sum' of the displayed values comes into question?

* Are we to sum them as-if decimal?
* Or are we to sum them as any octal:s converted to decimal?

I Need to do the test example to figure that out!

Note to self: Find a way to solve advent of code as test driven development!

* Maybe I should bite the bullet and apply Google Test framework to my solutions?

Anyhow, I implemented a test to check my code against the puzzle example.

* The example lists the buttons DIFFERENT than the input does (no space)!
    * All the things complications!
* So I took the time to implement to_encloseds_views that tokenize on provided rhs and lhs chars.
* So now I could parse the examples for buttons to press.

After some fiddling around with the test function I can see 19 of 22 tests pass.

* It seems I AM (!) allowed to enter a digit '9' in oct mode?!!

    ```text
    ("119", " [9][oct][9]\n")
    buttons:["9", "oct", "9"]
    A digit 9 => 9
    Toggle Oct => 11
    A digit 9 FAILED nullopt != 119
    ```

    * AHA! We shall just IGNORE the mode and just add the digit?
    * So 'oct' is NOT a mode, it just changes the display?
    * Strange...?


* Twice oct does NOT switch back to decimal?!!

```text
buttons:["9", "oct", "oct"]
A digit 9 => 9
Toggle Oct => 11
Toggle Oct => 9
==> 9 FAILED 9 != 13
```

* It seems I have failed to understand the semantics of oct vs decimal?

```text
[oct]: When pressed, replaces the displayed value with the digits of its octal representation. If the screen currently shows 123, pushing [oct] would change the value to 173; pushing [oct] a second time would change the value to 255.    
```

* Divide in oct-mode seems to not mean what I assume?

```text
("5", " [9][oct][/2]\n")
buttons:["9", "oct", "/2"]
A digit 9 => 9
Toggle Oct => 11
Divide by 2 => 4
==> 4 FAILED 4 != 5
```

So this octal vs decimal thing REALLY TRICKED ME!

* In my world a number is a number regardless of how we represent it.
* So I imagined the 'oct' was to change the representation, NOT the actual value!
* But then it got really strange in the tests to add a '9' or multiply by '9' when in octal mode?

But now I have removed the 'mode' flag.

* And I ALWAYS treat the displayed number as DECIMAL in mathematical operations!
* And the 'oct' button just interprets whats on screen as decimal and turns it into octal representation.
* But then we just FORGET IT. And what is displayed is again decimal! 

Slowly getting there!

* Had to undo all my std::optional and exception stuff!
* Also made eval operate on any button list with a counter to restrict to first three.

Now I don't find all the numbers.

```text
seen:{0, 1, 4, 5, 8, 9, 11, 36, 40, 81, 89, 99, 121}
``` 

DARN! I am to try 'AT MOST' three.

* So I shall look for 1..3 button press options!

I worked on this but I failed to get any more results. The example shows what I should find.

```text
0: (no buttons pushed)
1: [9][oct][bksp]
2: [9][/2][/2]
4: [9][/2]
5: [9][oct][/2]
8: [9][*9][bksp]
9: [9]
11: [9][oct]
13: [9][oct][oct]
36: [9][/2][*9]
40: [9][*9][/2]
49: [9][9][/2]
81: [9][*9]
89: [9][*9][1->9]
99: [9][9]
119: [9][oct][9]
121: [9][*9][oct]
143: [9][9][oct]
729: [9][*9][*9]
819: [9][*9][9]
891: [9][9][*9]
999: [9][9][9]
```

* I don't find '2'?

MY GOOD! I am allowed to pick the same key several times!!

* So I am NOT looking for permutations, just pick three!

So now I get all in the example?

```text
seen:{0, 1, 2, 4, 5, 8, 9, 11, 13, 36, 40, 49, 81, 89, 99, 119, 121, 143, 729, 819, 891, 999}
```

BUT: I get too low a result on the actual input!

WAIT! I have a suspicious '0->9' in my real input.

* Do my code handle this correctly?
* NOPE! '0->9' result in '0'!

I fixed so the display string is initialized to "0".

* Now I get the correct result on the real input!
* Although I am still not satisfied with my 'house of cards' as a solution?!
* Can I be sure I can't get an empty display string in the middle of computation?

I made some patches to better ensure the display string ends up as "0" insetad of empty.

* Fingers  crossed it is now good enough for part 2?!!

In part 2 we are to press keys as much as we want!!

* But cut off when we reach display values with at most four digits!

But how do I know how many buttons to press?

* That is, I need to figure out how to fill the search space of buttons?
* When the space is restricted on the end result, NOT on the number of keys to press!

So can we figure out what smallest effect each operation can have on the result?

* [A] - always adds one digit (five presses in a row is too much)
* [*A] - If A is 1 nothing happens. If A is 2 we know 14 presses is too much (at least 16 384)
* [/A] - Always shrinks but only to single digit 0. If A is 2, 13 presses divides by 8192 is enough
* [A->B] - Does NOT change the length (unless we change most significant digit to 0)
* [oct] - May add a digit (shrink the clock from 10 to 8 positions)
* [bksp] - always removes a digit until 0 (four presses is enough)

Still, I can't really see how I can apply this reasoning to an algorithm that exhaust the search space?

## 20261204

### day 4 rethinking

See 'day 4 first attempts' below.

I now want to totally reconsider my approach to be able to tackle part 2.

* What about we split the input barcode into all possible chunks small to large?
* We then get a vector of chunks.
* The task now becomes to 'or' all the chunks together to see if there is a pattern that matches all of them?

Well, it worked! And the solution is fully mine. So I take it (See [day 4](../day/a036a267/day.md)).

### day 4 first attempts

WoW! Todays puzzle seems at first quite mind boggling?

We have an input of 'bard codes', one per line.

```text
rgbrgbrgbr
?rv
o??v???y
??bg?v??
??b?????
???
```

And we are to find the shortest pattern to repeat that produces an output that matches each barcode (truncated to length)

* '?' matcher anything
* We are allowed to generate a pattern longer than the required one.
* 'rgbrgbrgbr' can be produced by repeating 'rgb'
* '?rv' can be generated with 'vr'

So how do we solve this?

* Is there a brute force algorithm I can begin with?
* I can try candidate patterns and see if they matches n times into required?
* Or I can try the required pattern and see if it matches one time into repeated candidate?

After some experimentation I came up with something that works on the first most simple case.

```cpp
        std::print("\nsolve for '{}'",line);
        // Which pattern generates line when repeated?
        auto const X = line.size();
        // Try candidate lengths
        for (size_t Y=1;Y<X;++Y) {
            auto candidate = line.substr(0,Y);
            std::print("\n\tcandidate:{}",candidate);

            // Does candidate consume line?
            size_t n{0};
            bool matches{true};
            do {
                // Matches at n:th repetition?
                auto const x = n*Y;
                for (size_t y = 0;y<Y;++y) {
                    if (x+y >= X) break; // Done
                    if (line[x+y] == candidate[y]) continue; // matches
                    // No match
                    matches=false;
                    break;
                }
                ++n; // next
            } while (matches and n*Y<X);
            std::print(" matches:{} ",matches);
            if (matches) {
                result += candidate.size();
                std::print(" result:{}",result);
                break;
            }
        }
```

Ok, so now we have to make this algorithm match with '?'.

* For now we just try if a substring of the input can be repeated to generate the whole input.
* Now, if the input has an '?' we need to generate candidate options.

So what if we first make our current candidate into a 'seed'?

* Then we can assemble our candidates as required for each '?' we encounter?

How does this look for the first '?' as in '?rv'?

* It seems we no longer can seed as a substring of the input?
    * Instead we expand the seed from the input as we go?
* Or maybe we make a current and spawn 'next' from it while wer search for our pattern?

yes, let's try that approach.

Well, that did not work.

* I need to generate options inside the try-loop.
* So it seems I need to stack options for the main loop to try?
    * In this way the inner loop can feed the outer loop with options while searching.

I came up with a basic stack-based search (with no matching yet)

```cpp
        std::vector<std::string> candidates{};
        candidates.push_back(std::string{});
        while (candidates.size()>0) {
            auto current = candidates.back();
            candidates.resize(candidates.size()-1);

            std::print("\n\ttry:'{}'",current);

            if (current.size()>line.size()) break; // bail out

            auto consumes_input = [&line](auto pattern) -> bool {
                return false;
            };

            if (consumes_input(current)) {
                std::print("\n'{}' consumes {}",current,line);
                result += current.size();
                break;
            }

            char in_code = line[current.size()];

            if (in_code == '?') {
                for (auto code : COLOURS) {
                    auto next = current + code;
                    candidates.push_back(next);
                }
            }
            else {
                auto next = current + in_code;
                candidates.push_back(next);
            }
        }

```

After some blood, sweat and tears I managed to get all the pieces in place.

```cpp
void solve_for(int part,std::istream& in) {
    size_t result{};
    auto in_str = in_to_string(in);
    std::print("\nsolve_for p{}\n{}",part,in_str);
    auto lines = string_to_lines(in_str);

    for (size_t i=0;i<lines.size();++i) {
        // i=1;
        auto line = lines[i];
        std::print("\nsolve for '{}'",line);

        size_t best{1000};
        std::vector<std::string> candidates{};
        candidates.push_back(std::string{});
        while (candidates.size()>0) {
            // pop next (dfs)
            auto current = candidates.back();
            candidates.resize(candidates.size()-1);

            if (current.size()>line.size()) continue;
            if (current.size() > best) continue; // skip already worse

            std::print("\n\ttry:'{}'",current);

            auto consumes_input = [&line](auto pattern) -> bool {
                bool result{true};
                size_t n{0};
                while (n*pattern.size() < line.size()) {
                    for (size_t ix=0;ix<pattern.size();++ix) {
                        std::print("\n\t{} vs {}",n*pattern.size() + ix,ix);
                        if (n*pattern.size()+ix>=line.size()) {
                            std::print(" consumed");
                            break; // done
                        }
                        if (line[n*pattern.size()+ix] == '?') {
                            std::print(" {} == {}",line[n*pattern.size()+ix],pattern[ix]);
                            continue; // matches
                        }
                        if (line[n*pattern.size()+ix] == pattern[ix]) {
                            std::print(" {} == {}",line[n*pattern.size()+ix],pattern[ix]);
                            continue; // matches 
                        }
                        std::print(" {} != {}",line[n*pattern.size()+ix],pattern[ix]);
                        // no match
                        result = false;
                    }
                    if (!result) break;
                    ++n; // next window
                }
                return result;
            };

            if (current.size() > 0 and consumes_input(current)) {
                std::print("\n'{}' consumes {}",current,line);
                best = std::min(best,current.size());
                std::print(" best so far:{}",best);
            }

            char in_code = line[current.size()];

            if (in_code == '?') {
                for (auto code : COLOURS) {
                    auto next = current + code;
                    candidates.push_back(next);
                }
            }
            else {
                auto next = current + in_code;
                candidates.push_back(next);
            }
        }

        result += best;

        // break;
    }

    std::print("\nresult:{}",result);
}

```

So for part two we are to assemble all bar codes from part one into a single bar code. And then find the shortest pattern that we can repeat to generate something that matches is.

* Now my current algorithm is super slow!
* So we need to trim the computation down somehow.

I wonder, what times are we talking about for the current implementation?

* For the examples I get varying results:
    * time:62287541ns
    * time:61888583ns
    * time:86306999ns
    * time:63378626ns
    * time:64175875ns
    * time:76130583ns
    
* For the real input I get around 20 s
    * time:19615301450ns
    * time:19756140746ns
    * time:19673135188ns

On the larger data it seems whatever varies is totally drowned in the actual computation (the times seems very consistent)?

This is with all the prints. What if I remove the prints?

* I skipped the examples (as they seem to show variances that is outside actual computation?)
* For the real input I now get 'time:12 53 986 964ns' (down to 12s)
    * Down almost 50% (20 to 12,5s)

OK, so lets try it for part 2? Just to get a feel for it?

No WAIT! Can we make a prediction?

* The search space branches on each '?'
* And we currently have a branch factor of possible colors to chose from.

    * They are 6

    ```cpp
    const auto COLOURS = std::string{"roygbv"};
    ```
There seem to be a large glaring option to optimize here?

* There is no point in picking a color that does not repeat with the current pattern length!

How can we check for this when branching to alternatives?

WAIT! I now implemented part 2 assembly into a single bar code.

* And now it is obvious we SHOULD NOT do a depth first search!
* I get stuck forever examining same length patterns!

```text
'rgbrgbrgbrvrvovbvrobyrobgovvy' consumes rgbrgbrgbr?rvo??v???y??bg?v????b???????? best so far:29
'rgbrgbrgbrvrvovbvrobyrobgovvo' consumes rgbrgbrgbr?rvo??v???y??bg?v????b???????? best so far:29
'rgbrgbrgbrvrvovbvrobyrobgovvr' consumes rgbrgbrgbr?rvo??v???y??bg?v????b???????? best so far:29
'rgbrgbrgbrvrvovbvrobyrobgovbv' consumes rgbrgbrgbr?rvo??v???y??bg?v????b???????? best so far:29
'rgbrgbrgbrvrvovbvrobyrobgovbb' consumes rgbrgbrgbr?rvo??v???y??bg?v????b???????? best so far:29
'rgbrgbrgbrvrvovbvrobyrobgovbg' consumes rgbrgbrgbr?rvo??v???y??bg?v????b???????? best so far:29
'rgbrgbrgbrvrvovbvrobyrobgovby' consumes rgbrgbrgbr?rvo??v???y??bg?v????b???????? best so far:29
'rgbrgbrgbrvrvovbvrobyrobgovbo' consumes rgbrgbrgbr?rvo??v???y??bg?v????b???????? best so far:29
...
```

* Or maybe we can at least break early if we have a best that current pattern just cant beat?
* Now I get

```text
try:'27' to beat best:29
        try:'28' to beat best:29
        try:'28' to beat best:29
        try:'28' to beat best:29
        try:'28' to beat best:29
        try:'28' to beat best:29
        try:'28' to beat best:29
        try:'26' to beat best:29
        try:'27' to beat best:29
        try:'28' to beat best:29
        ...
```

So we still get STUCK at large best.

* From the exa,ple we know the best is 16 characters.
* So it seems we should aim with a breadth first search?
* I just made popping from the stack from the front instead of from the back.

```cpp
```

Now I get STUCK at around 20 characters with NO best yet found.

```text
try:'20' to beat best:1000
        try:'20' to beat best:1000
        try:'20' to beat best:1000
        try:'20' to beat best:1000
        try:'20' to beat best:1000
        try:'20' to beat best:1000
        ...
```

* So the puzzle seems designed to make it easy to find one first best with dfs?
* And then protect against brute force both from above (dfs) and below (bfs)?

Let's look at the single barcode to see if we can gain some insights?

```sh
single_bar_code = rgbrgbrgbr?rvo??v???y??bg?v????b????????
```

DARN! NO! There is another example for part 2!!

I fixed my code and now I have the barcode for part 2 *sigh*.

```sh
single_bar_code = rro???g?g?????r???????g???yy?v?o???vb?g???y??v?or????r?o????????r??v?r
```

And YES, i managed to get the same one as in the puzzle text.

* My bfs now gets stuck at around 10,11.

```text
try:'11' to beat best:1000
        try:'11' to beat best:1000
        try:'11' to beat best:1000
        try:'11' to beat best:1000
        try:'11' to beat best:1000
        try:'11' to beat best:1000
        try:'11' to beat best:1000
        try:'11' to beat best:1000
        ...
```

* ANd my dfs is EVEN WORSE (stuck at 67 after having found 68 quickly!)

```text
try:'67' to beat best:68
        try:'67' to beat best:68
        try:'67' to beat best:68
        try:'66' to beat best:68
        try:'67' to beat best:68
        try:'67' to beat best:68
        try:'67' to beat best:68
```

So time to prune the search space!

* It seems we should be able to pick options is they repeat?
* That is, given the current pattern, if we extend it we require the extension to repeat in the input!
* This is in fact true both for extending with a fixed code and a 'guessed' one.

NO! This does NOT work!

* It assumes the pattern we are looking for has our current examined size!
* If we later extend it the period changes and our guess may in fact work.

So does this mean we should pick it if any period works?

I implemented a crude variant that may or may not be correct?

* With dfs I get something like...

```text
Options for ? at:66 picked:r picked:o picked:y picked:g picked:b picked:v
        try:'rrovvvgvgvvvvvrvvvvvvvgvvvyyvvvovvvvbvgvvvyvvvvorvvvvrvovbvbgygbrv' to beat best:68
Options for ? at:67 picked:r picked:o picked:y picked:g picked:b picked:v
        try:'rrovvvgvgvvvvvrvvvvvvvgvvvyyvvvovvvvbvgvvvyvvvvorvvvvrvovbvbgygbrvv' to beat best:68
        try:'rrovvvgvgvvvvvrvvvvvvvgvvvyyvvvovvvvbvgvvvyvvvvorvvvvrvovbvbgygbrvb' to beat best:68
        try:'rrovvvgvgvvvvvrvvvvvvvgvvvyyvvvovvvvbvgvvvyvvvvorvvvvrvovbvbgygbrvg' to beat best:68
        try:'rrovvvgvgvvvvvrvvvvvvvgvvvyyvvvovvvvbvgvvvyvvvvorvvvvrvovbvbgygbrvy' to beat best:68
        try:'rrovvvgvgvvvvvrvvvvvvvgvvvyyvvvovvvvbvgvvvyvvvvorvvvvrvovbvbgygbrvo' to beat best:68
        try:'rrovvvgvgvvvvvrvvvvvvvgvvvyyvvvovvvvbvgvvvyvvvvorvvvvrvovbvbgygbrvr' to beat best:68
        try:'rrovvvgvgvvvvvrvvvvvvvgvvvyyvvvovvvvbvgvvvyvvvvorvvvvrvovbvbgygbrb' to beat best:68
Options for ? at:67 picked:r picked:o picked:y picked:g picked:b picked:v
        try:'rrovvvgvgvvvvvrvvvvvvvgvvvyyvvvovvvvbvgvvvyvvvvorvvvvrvovbvbgygbrbv' to beat best:68
        try:'rrovvvgvgvvvvvrvvvvvvvgvvvyyvvvovvvvbvgvvvyvvvvorvvvvrvovbvbgygbrbb' to beat best:68
        try:'rrovvvgvgvvvvvrvvvvvvvgvvvyyvvvovvvvbvgvvvyvvvvorvvvvrvovbvbgygbrbg' to beat best:68
        try:'rrovvvgvgvvvvvrvvvvvvvgvvvyyvvvovvvvbvgvvvyvvvvorvvvvrvovbvbgygbrby' to beat best:68
        try:'rrovvvgvgvvvvvrvvvvvvvgvvvyyvvvovvvvbvgvvvyvvvvorvvvvrvovbvbgygbrbo' to beat best:68
        try:'rrovvvgvgvvvvvrvvvvvvvgvvvyyvvvovvvvbvgvvvyvvvvorvvvvrvovbvbgygbrbr' to beat best:68
        try:'rrovvvgvgvvvvvrvvvvvvvgvvvyyvvvovvvvbvgvvvyvvvvorvvvvrvovbvbgygbrg' to beat best:68
```

* This makes me realize that my option at a specific location are always the same?!

    * The valid options are fully determined by what follows in the input barcode!

* With bfs I get something like...

```text
Options for ? at:11 picked:r picked:o picked:y picked:g picked:b picked:v
        try:'rroyvogygy' to beat best:1000
Options for ? at:11 picked:r picked:o picked:y picked:g picked:b picked:v
        try:'rroyvogygg' to beat best:1000
Options for ? at:11 picked:r picked:o picked:y picked:g picked:b picked:v
        try:'rroyvogygb' to beat best:1000
Options for ? at:11 picked:r picked:o picked:y picked:g picked:b picked:v
        try:'rroyvogygv' to beat best:1000
Options for ? at:11 picked:r picked:o picked:y picked:g picked:b picked:v
        try:'rroyvogggr' to beat best:1000
Options for ? at:11 picked:r picked:o picked:y picked:g picked:b picked:v
        try:'rroyvogggo' to beat best:1000
Options for ? at:11 picked:r picked:o picked:y picked:g picked:b picked:v
        try:'rroyvogggy' to beat best:1000
Options for ? at:11 picked:r picked:o picked:y picked:g picked:b picked:v
        try:'rroyvogggg' to beat best:1000
Options for ? at:11 picked:r picked:o picked:y picked:g picked:b picked:v
        try:'rroyvogggb' to beat best:1000
```
* The same behavior but stuck 'from below'?

From the log it looks like my try to reduce the search space fails?

* Where I am stuck ALL options are possible?

Let's check?

0         1         2         3         4         5         6         7
0123456789012345678901234567890123456789012345678901234567890123456789
rro???g?g?????r???????g???yy?v?o???vb?g???y??v?or????r?o????????r??v?r

* At 11 we sure have the '?'
* Can we pick an 'r'?

0         1         2         3         4         5         6         7
0123456789012345678901234567890123456789012345678901234567890123456789
rro???g?g?????r???????g???yy?v?o???vb?g???y??v?or????r?o????????r??v?r
           r           r           r
           r            r            r            r            r 
|------------|------------|------------|------------|------------|------------
     13

* 'r' works for a period of 13?
* In fact, for a period of 13 the barcode has a '?' that matches anything!

So much for my pruning!

And it is even WORSE for my dfs stuck at 68.

* Now my pruning does nothing!
* I am already well above any periodic repeats in the input barcode!

Ok, so I need something better to cut down my search space!

## 20261203

So today we are to count possible squares.

We are to count squares!

We get a grid with trees on it.

And we are to count all occurrences where four trees are located in the corner of an imagined square.

I went for counting trees that are located att the upper left corner of such a square.

```cpp
bool is_upper_left_corner(Grid const& grid,Vec pos) {
    bool result{false};
    // std::print("\nis_upper_left_corner(){}?",pos.to_string());
    Vec dc{0,1};
    Vec dr{1,0};
    auto lower_left_corner_candidate = pos+dr;
    auto upper_right_corner_candidate = pos+dc;
    while(grid.on_grid(lower_left_corner_candidate) and grid.on_grid(upper_right_corner_candidate)) {
        if (grid.at(lower_left_corner_candidate) == '#' and grid.at(upper_right_corner_candidate) == '#') {
            // Three corners!
            Vec lower_right_corner_candidate{
                 .row=lower_left_corner_candidate.row
                ,.col = upper_right_corner_candidate.col
            };
            if (grid.at(lower_right_corner_candidate) == '#') {
                // std::print("\n\tlower right {}",lower_right_corner_candidate.to_string());
                return true;
            }
        }
        lower_left_corner_candidate = lower_left_corner_candidate+dr;
        upper_right_corner_candidate = upper_right_corner_candidate+dc;
    }
    return result;
}
```

* It walks to the right and down from a tree position.
* We walk until both those scanned positions also contains a tree.
* Then if the fourth corner is also a tree we have found a square.

This works until we get to upper left corners that is shared by several squares!

Turned out the solution was quite easy. Just count and continue scanning.

```cpp
size_t upper_left_corner_square_count(Grid const& grid,Vec pos) {
    size_t result{0};
    // std::print("\nis_upper_left_corner(){}?",pos.to_string());
    Vec dc{0,1};
    Vec dr{1,0};
    auto lower_left_corner_candidate = pos+dr;
    auto upper_right_corner_candidate = pos+dc;
    while(grid.on_grid(lower_left_corner_candidate) and grid.on_grid(upper_right_corner_candidate)) {
        if (grid.at(lower_left_corner_candidate) == '#' and grid.at(upper_right_corner_candidate) == '#') {
            // Three corners!
            Vec lower_right_corner_candidate{
                 .row=lower_left_corner_candidate.row
                ,.col = upper_right_corner_candidate.col
            };
            if (grid.at(lower_right_corner_candidate) == '#') {
                // std::print("\n\tlower right {}",lower_right_corner_candidate.to_string());
                ++result;
            }
        }
        lower_left_corner_candidate = lower_left_corner_candidate+dr;
        upper_right_corner_candidate = upper_right_corner_candidate+dc;
    }
    return result;
}
```

In part 2 we are to look also for rotated squares!

I think we can do this by looking for corners at any manhattan distance from a 'top corner'.

* The manhattan distance is the sum of the 'row distance' + 'the column distance'.
* Let's look at an example. 

```text
.#...
....#
.....
#....
...#.
```

* From the 'top' corner there is (3,-1) and (1,3) distance to its neighbor corners.
* This is a manhattan distance of 3+1 = 4.
* And we can find the fourth corner based on where the neighbor corners are.

Here is how we can do it.

* For a top corner candidate position pos.
* Iterate over manhattan distances 1..N
* For each manhattan distance, iterate over all down leaning and right leaning vector of that 'length'
* Break if both corners at manhattan distance is outside the grid
* Check if there is a tree also at pos + down leaning and pos + right leaning corners.
* If there is, also confirm the fourth corner is at pos + down leaning + right leaning vectors.

After a while I ended up with an algorithm that worked for rotated single squares.

```cpp
size_t upper_left_corner_rotated_square_count(Grid const& grid,Vec pos) {
    size_t result{0};
    int64_t manhattan_distance{1};
    while (manhattan_distance<(grid.row_count()+grid.col_count())) {
        // std::print("\ndistance:{}",manhattan_distance);
        for (int64_t dr=0;dr<=manhattan_distance;++dr) {            
            for (int64_t dc=manhattan_distance-dr;dc>=0;--dc) {

                Vec down_leaning{.row=dc,.col=-dr};
                Vec right_leaning{.row=dr,.col=dc};

                if (down_leaning.row == 0 and down_leaning.col < 0) break; // ignore full left-leaning

                auto lower_left_corner_candidate = pos+down_leaning;
                auto upper_right_corner_candidate = pos+right_leaning;
                auto fourth_corner_candidate = pos+down_leaning+right_leaning;

                if (false) {
                    std::print(
                        "\n\tat: {} scan:{} {} {}"
                        ,pos.to_string()
                        ,lower_left_corner_candidate.to_string()
                        ,upper_right_corner_candidate.to_string()
                        ,fourth_corner_candidate.to_string()
                    );
                }

                if (not grid.on_grid(lower_left_corner_candidate)) break;
                if (grid.at(lower_left_corner_candidate) != '#') break;            

                if (not grid.on_grid(upper_right_corner_candidate)) break;
                if (grid.at(upper_right_corner_candidate) != '#') break;
                
                if (not grid.on_grid(fourth_corner_candidate)) break;
                if (grid.at(fourth_corner_candidate) != '#') break;

                std::print(
                    "\nsquare {} {} {} {} down:{} right:{}"
                    ,pos.to_string()
                    ,lower_left_corner_candidate.to_string()
                    ,upper_right_corner_candidate.to_string()
                    ,fourth_corner_candidate.to_string()
                    ,down_leaning.to_string()
                    ,right_leaning.to_string()
                );
                ++result;

            }
        }
        ++manhattan_distance;
    }
    return result;
}
```

* It iterates over all possible right and down leaning vectors of a manhattan distance.
* The final touch was to filter out the candidate where down actually was oriented left (full 90 degrees rotated)

I applied my algorithm to the real input but found too many squares.

* I imagined I somehow found the same square many times?
* So I added a seen-mechanism.
* I also corrected how to permutate the scan vectors for a distance.

    * My initial approach was of course correct.
    * We need only to iterate dr and then dc is determined

    ```cpp
        // Try all permutations of dr,dc : dr+dc = manhattan_distance
        for (int64_t dr=0;dr<=manhattan_distance;++dr) {            
            auto dc = manhattan_distance-dr;
            // ...
    ```

    * But I then also had to fix the other hidden bug of breaking instead of skipping.
    * For scans outside the grid or not being a tree we shall continue (not break)

    ```cpp
            if (not grid.on_grid(lower_left_corner_candidate)) continue;
            if (grid.at(lower_left_corner_candidate) != '#') continue;
            //...
    ```

So I now had a somewhat working upper_left_corner_rotated_square_count.

```cpp
size_t upper_left_corner_rotated_square_count(Grid const& grid,Vec pos) {
    size_t result{0};
    int64_t manhattan_distance{1};
    std::set<Square> seen{};
    while (manhattan_distance<(grid.row_count()+grid.col_count())) {
        // std::print("\ndistance:{}",manhattan_distance);

        // Try all permutations of dr,dc : dr+dc = manhattan_distance
        for (int64_t dr=0;dr<=manhattan_distance;++dr) {            
            auto dc = manhattan_distance-dr;

            Vec down_leaning{.row=dc,.col=-dr};
            Vec right_leaning{.row=dr,.col=dc};

            if (down_leaning.row == 0 and down_leaning.col < 0) break; // ignore full 90 degree

            auto lower_left_corner_candidate = pos+down_leaning;
            auto upper_right_corner_candidate = pos+right_leaning;
            auto fourth_corner_candidate = pos+down_leaning+right_leaning;

            if (false) {
                std::print(
                    "\n\tat: {} scan:{} {}"
                    ,pos.to_string()
                    ,down_leaning.to_string()
                    ,right_leaning.to_string()
                );
            }

            if (not grid.on_grid(lower_left_corner_candidate)) continue;
            if (grid.at(lower_left_corner_candidate) != '#') continue;            

            if (not grid.on_grid(upper_right_corner_candidate)) continue;
            if (grid.at(upper_right_corner_candidate) != '#') continue;
            
            if (not grid.on_grid(fourth_corner_candidate)) continue;
            if (grid.at(fourth_corner_candidate) != '#') continue;

            Square square{
                    pos
                ,lower_left_corner_candidate
                ,upper_right_corner_candidate
                ,fourth_corner_candidate
            };

            if (seen.contains(square)) {
                std::print(
                    "\nseen {} {} {} {} down:{} right:{}"
                    ,pos.to_string()
                    ,lower_left_corner_candidate.to_string()
                    ,upper_right_corner_candidate.to_string()
                    ,fourth_corner_candidate.to_string()
                    ,down_leaning.to_string()
                    ,right_leaning.to_string()
                );
                break;
            }
            seen.insert(square);

            std::print(
                "\nnot seen square {} {} {} {} down:{} right:{}"
                ,pos.to_string()
                ,lower_left_corner_candidate.to_string()
                ,upper_right_corner_candidate.to_string()
                ,fourth_corner_candidate.to_string()
                ,down_leaning.to_string()
                ,right_leaning.to_string()
            );
            ++result;

        }
        ++manhattan_distance;
    }
    return result;
    // Too high 1484
}
```

I now realized how I can still find the same square several times!

* My seen mechanism is just inside a single 'top' corner!
* But I may of course be able to find the same square from another top corner!

So I need to gather seen squares from ALL corner candidates!

* I made my function return the squares I found
* Then applied the seen mechanism on the returned squares.

```cpp
void solve_for(int part,std::istream& in) {
    // ...
    std::set<Square> seen{};
    for (int64_t r=0;r<grid.row_count();++r) {
        for (int64_t c=0;c<grid.col_count();++c) {
            Vec pos{.row=r,.col=c};
            if (grid.at(pos) == '#') {
                // ...
                else if (part == 2) {                    
                    auto candidates = upper_left_corner_rotated_squares(grid,pos);
                    for (auto candidate : candidates) {
                        if (seen.contains(candidate)) {
                            std::print(" ONE SEEN");
                            continue;
                        }
                        seen.insert(candidate);

                        ++result;                        
                        std::print(" acc:{}",result);
                    }
                }
            }
        }
    }
    std::print("\nresult:{}",result);
    // part 2 - Too high 1484
}

```

STILL to many squares found?!!

Could it be I somehow identifies squares that are NOT squares?

OK, I have taken some time off, eaten and had some thought. How many ways can I imagine I can get the number of squares wrong?

* I have counted a square that is in fact NOT a square?
    * Its sides are NOT 90 degrees?
    * It actually does NOT have trees in the corners?
* I have counted the same square more than once?
    * My seen-mechanism does not work?

So I created a back-up check function to verify valid squares.

```cpp
bool is_REALLY_a_valid_square(Grid const& grid,Square candidate) {
    bool result{true};
    std::vector<Vec> corners{candidate.begin(),candidate.end()};

    std::vector<Vec> edges{
         corners[0] - corners[3]
        ,corners[1] - corners[0]
        ,corners[2] - corners[1]
        ,corners[3] - corners[2]
    };

    for (auto e : edges) {
        std::print("\n\te:{} len:{}",e.to_string(),std::abs(e.row)+std::abs(e.col));

    }

    std::string caption{};
    for (auto corner: candidate) {
        caption += std::format(" {}",corner.to_string());
    }
    std::print("\nis_REALLY_a_square({}) = {}",caption,result);
    return result;
}
```

The problem here is that I do NOT know the ordering of the corners!

* But my edges calculation is off.
    * It requires corners to be ordered clockwise or inti-clockwise.
    * But they are ordered row then column. 

I suppose maybe I can calculate ALL possible edges?

* Then a square should have four edges of the same length?

But lets try and order my suspects in some order?

1. The sides are NOT 90 degrees (the sides are of different lengths)?
2. The corners does NOT have trees?
3. I have counted the same square more than once?

I should me able to check for all sides to be of equal length even if I don't arrange the corners in sequence?

* Calculate all edges between corners (4*3 = 12 directional edges)
* I get 6 normalized edges (four sides plus two inside crossings)
* All sides should be the same length and both crossings are the same length

Let's check for this.

```cpp
    std::vector<Vec> corners{candidate.begin(),candidate.end()};
    std::set<int64_t> manhattan_lengths{};
    std::set<float> arithmetic_lengths{};
    for (int lhs = 0;lhs<corners.size();++lhs) {
        for (int rhs = lhs+1;rhs<corners.size();++rhs) {
            auto edge = corners[lhs] - corners[rhs];
            manhattan_lengths.insert(edge.manhattan_length());
            arithmetic_lengths.insert(edge.arithmetic_length());
        }
    }

    std::print("\n\tmanhattan_lengths:{}",manhattan_lengths.size());
    std::print("\n\tarithmetic_lengths:{}",arithmetic_lengths.size());

    if (manhattan_lengths.size()!=2) {
        std::print("\nERROR: manhattan_lengths:{}",manhattan_lengths.size());
        result = false;
    }
    if (arithmetic_lengths.size()!=2) {
        std::print("\nERROR: arithmetic_lengths:{}",arithmetic_lengths.size());
        result = false;
    }

```

BUT: This did nothing. No ERRORS triggered on real input.

So next is to check we actually have trees at the corners.

```cpp
    for (auto corner: corners) {
        if (grid.at(corner) != '#') {
            std::print("\nERROR: No tree at {}",corner.to_string());
            result = false;
            break;
        }
    }
```

This also DID NOTHING (No errors triggered on real input).

Does this mean I count the same square more than once?

* This mean I also have a bug in my seen-mechanism!

I could check that it detects all squares I get by permutate of the same square corners?

```cpp
bool the_seen_mechanism_REALLY_works(Square candidate) {
    bool result{true};
    std::vector<Vec> corners{candidate.begin(),candidate.end()};
    std::vector<Square> same_square_candidates{};
    for (int lhs = 0;lhs<corners.size();++lhs) {
        for (int rhs = lhs+1;rhs<corners.size();++rhs) {
            same_square_candidates.push_back(Square{
                 corners[0]
                ,corners[1]
                ,corners[2]
                ,corners[3]
            });
            std::swap(corners[lhs],corners[rhs]); // permutate
        }
    }
    std::print("\n\tsame_square_candidates:{}",same_square_candidates.size());

    std::set<Square> seen{};
    for (auto candidate : same_square_candidates) {
        seen.insert(candidate);
    }
    std::print("\n\tseen:{}",seen.size());
    if (not seen.size() == 1) {
        std::print("\n\tERROR: seen is not 1");
        result = false;
    }

    return result;
}
```

BUT: This also did NOTHING to the result on the real input (STILL no errors triggered)!

What the heck am I missing?!!

* I find TOO MANY squares!
* But all the squares I find seems valid AND unique?!!

WAIT! Is there a thing in the problem description I am missing?

OK, I have two test cases I have actually not tried!

But now my code PASS for 'five rotated' and '196 rotated' also!

A side note. My permutation attempt was not correct. Better use std::next_permutation

```cpp
    std::vector<Vec> corners{candidate.begin(), candidate.end()};
    // std::next_permutation requires start permutation to be sorted
    // NOTE: We clone from Square being an std::set so it 'should?' be sorted already?
    std::sort(corners.begin(), corners.end()); 

    std::vector<Square> same_square_candidates{};

    do {
        same_square_candidates.push_back(Square{
             corners[0]
            ,corners[1]
            ,corners[2]
            ,corners[3]
        });
    } while (std::next_permutation(corners.begin(), corners.end()));
```

It STILL works though (No error triggered for this one either).

Where do I get too many squares from?

* NOTE: All my squares have only two edge sizes.
* Do I miss something?
* Do I also have to check I actually have exactly four sides the same length?

```cpp
    std::vector<Vec> corners{candidate.begin(),candidate.end()};
    std::map<int64_t,int> manhattan_lengths{};
    std::map<float,int> arithmetic_lengths{};
    for (int lhs = 0;lhs<corners.size();++lhs) {
        for (int rhs = lhs+1;rhs<corners.size();++rhs) {
            auto edge = corners[lhs] - corners[rhs];
            ++manhattan_lengths[edge.manhattan_length()];
            ++arithmetic_lengths[edge.arithmetic_length()];
        }
    }

    for (auto const& entry : manhattan_lengths) {
        std::print("\n\ttmanhattan_lengths[{}]",entry);
    }
    for (auto const& entry : arithmetic_lengths) {
        std::print("\n\tarithmetic_lengths[{}]",entry);
    }
```

WAIT! Could it be we require (accept) only squares with an integer side length?

NO. Now my answer got reduced to 333 which is too low.

WAIT! I have fooled myself!

* I actually HAVE a reduced count now!
* I trigger errors!

```text
is_REALLY_a_valid_square( [22,102] [56,68] [56,136] [90,102])?
	tmanhattan_lengths[(68, 6)]
	arithmetic_lengths[(48.08326, 4)]
	arithmetic_lengths[(68, 2)]
ERROR: manhattan_lengths:1
ERROR: Four edges of equal sides required
	==> false
```

* DARN! My TEST for 196 ALSO fails now!
* And the log makes no sense?

    * Square ```[22,102] [56,68] [56,136] [90,102]```
    * How can ALL manhattan length be the same (68)?
    * [22,102] - [56,68] = 34,-34
    * [22,102] - [56,136] = 34,34
    * [22,102]  [90,102] = 68,0

    * [56,68] - [56,136] = 0,68
    * [56,68] - [90,102] = 34,34

    * [56,136] - [90,102] = 34,-34

    * Yep. All have manhattan distance 68!

    * So this square is rotated 45 degrees (a diamond)
    * So it makes actually sense that the diagonals have the same manhattan distance as the sides!
    * It is just as far from the center to the right, left and down!
    * And thus the manhattan distances becomes the same!

So the check we need to m ake is to filter out squares where the arithmetic length are the same for four sides!

TOO BAD. This was a red herring! I am back at 1484 (too high).

Consider to compare my solution with https://github.com/womogenes/AoC-2026-Solutions/blob/main/day_03/p2.cpp !

## 20261202

This day part 2 triggered my shortcomings to deal with details and complexity.

Part one was easy enough. Travel a circular list of waypoints as directed by a list of waypoints to visit (called a program).

But for part 2 the task was to arrange the waypoints to visit so each travel was the longest possible one from where we currently were.

* So we need keep track of where we are (as in part 1)
* But we need to also keep track of what waypoints we have already visited.
* And then, given where we have traveled, pick the next waypoint to visit that is furthest away.

At first I tried to implement this on-the-fly based on the code I used for part 1.

* But for me it just fell apart in that the different aspects of the complexity refused to come together into something that accomplished the re1quired result.

So I started to 'chew the elephant'.

I designed code so I could ask two things.

* What is the distance from where I am to where I want?
* What is the total distance to travel to visit all waypoints given by a program?

Equipped with this I could tackle the algorithm to arrange the waypoints so each waypoint to visit is always the furthest away from where we currently are.

Here I struggled a while.

* Should I pick waypoints from note-yet-picked to a picked 'set'?
* Or should I re-arrange an existing program?

As I said I tried the first approach first and found that I failed to find a good way to search, pick and move a picked waypoint. I tried an std::set but then I could not iterate over the members. I also later realized that a set was the wrong approach as it did also not preserve multiple occurrence of the same waypoint.

So I went with the second approach.

* Maybe I can kind-of 'sort' the program into the waypoint order I want?

I tried to add the p2 part to my existing solve function.

```cpp
void solve_for(std::istream& in) {
    size_t p1{};
    auto program = in_to_string(in);
    p1 = to_distance(waypoints,program);
    std::print("\np1 = {}",p1);
    auto p2 = to_p2(waypoints,program);
    std::print("\np2 = {}",p2);
}
```

So I could write a separate p2 solution.

```cpp
size_t to_p2(std::string const& waypoints,std::string const& program) {
    size_t result{};
    auto worst_path = program;
    size_t picked_pos{0};
    for (size_t lhs=0;lhs<worst_path.size();++lhs) {
        for (size_t rhs=lhs;rhs<worst_path.size();++rhs) {
            auto wp_option = worst_path[rhs];
            auto [pos_option,dist_option] = next(waypoints,picked_pos,wp_option);
            std::print("\n\tlhs:{},wp_option:{} distance:{}",lhs,wp_option,dist_option);
        }
    }
    return result;
}
```

But now I stumbled on another complexity!

* The example programs for part 1 does NOT apply for part 2!
* And for part 2 I have only one example program!

So how do I change the design of my program to take different path for part 1 and 2?

* I could  make all data to be taken by argument?

```sh
>./a.out some_program.txt
```

* Or I could try to continue to have the app apply hard coded programs for test if no input file is provided?

Taking a step back I think the first approach is perhaps the best one?

* Then I will have my solution always assume input(s) as defined by command line argument(s)?

Again, this cost me quite some brain processing. And I ended up with parsing input arguments for part and optional input file.

```cpp
        if (argc == 1) {
            // Run p2 and p2 tests
            for (auto p : test_programs) {
                std::istringstream in{p};
                solve_for(1,in);
            }
            std::istringstream in{"rybryb"};
            solve_for(2,in);
        }
        else if (argc == 2) {
            // Run required test
            size_t part = std::stoi(argv[1]);
            if (part == 1) {
                for (auto p : test_programs) {
                    std::istringstream in{p};
                    solve_for(1,in);
                }
            }
            else if (part == 2) {
                std::istringstream in{"rybryb"};
                solve_for(2,in);
            }
            else {
                throw std::format("Please provide valid part + optional file");
            }

        }
        else if (argc > 2) {
            // run required part on provided file
            size_t part = std::stoi(argv[1]);
            auto file = argv[2];
            std::fstream in{file};
            solve_for(part,in);
        }
        else {
            throw std::format("Please provide part and input file");
        }
```

So now we can get back to writing the part 2 solution?

* DARN! I still have no way to run my solution for both part 1 and 2 on the puzzle program!

But I will have to come back to this.

I enhanced the trace so we can see both lhs and rhs when we search for the worst step.

```text
solve_for(2,rybryb)
        lhs:0,rhs: 0 = wp_option:r distance:6
        lhs:0,rhs: 1 = wp_option:y distance:2
        lhs:0,rhs: 2 = wp_option:b distance:4
        lhs:0,rhs: 3 = wp_option:r distance:6
        lhs:0,rhs: 4 = wp_option:y distance:2
        lhs:0,rhs: 5 = wp_option:b distance:4
```

* It finds 'r' the be at distance 6 as first step.
* And this 'r' is already the first waypoint in out program.

How can we pick 'r' as the 'worst' waypoint as the first pick?

I ended up with a quite convoluted code.

* Where do I go wrong (I seem to need to gather sooo much detailed state)?

```cpp
size_t to_p2(std::string const& waypoints,std::string const& program) {
    size_t result{};
    auto worst_path = program;
    size_t picked_pos{0};
    for (size_t lhs=0;lhs<worst_path.size();++lhs) {
        size_t furthest{0};
        size_t picked_rhs{lhs};
        for (size_t rhs=lhs;rhs<worst_path.size();++rhs) {
            auto wp_option = worst_path[rhs];
            auto [pos_option,dist_option] = next(waypoints,picked_pos,wp_option);
            if (dist_option > furthest) {
                furthest = dist_option;
                picked_rhs = rhs;
                picked_pos = pos_option;
            }
            std::print(
                 "\n\tlhs:{},rhs: {} = wp_option:{} distance:{} -> worst so far:{} picked_rhs:{}"
                ,lhs
                ,rhs
                ,wp_option
                ,dist_option
                ,furthest
                ,picked_rhs);
        }
        std::print("\nat:{} picked:{}",picked_pos,worst_path[picked_rhs]);
        std::swap(worst_path[lhs],worst_path[picked_rhs]);
    }
    std::print("\nworst_path:{}",worst_path);
    return result;
}
```

I now get a trace of the whole algorithm.

```text
solve_for(2,rybryb)
        lhs:0,rhs: 0 = wp_option:r distance:6 -> worst so far:6 picked_rhs:0
        lhs:0,rhs: 1 = wp_option:y distance:2 -> worst so far:6 picked_rhs:0
        lhs:0,rhs: 2 = wp_option:b distance:4 -> worst so far:6 picked_rhs:0
        lhs:0,rhs: 3 = wp_option:r distance:6 -> worst so far:6 picked_rhs:0
        lhs:0,rhs: 4 = wp_option:y distance:2 -> worst so far:6 picked_rhs:0
        lhs:0,rhs: 5 = wp_option:b distance:4 -> worst so far:6 picked_rhs:0
at:6 picked:r
        lhs:1,rhs: 1 = wp_option:y distance:2 -> worst so far:2 picked_rhs:1
        lhs:1,rhs: 2 = wp_option:b distance:2 -> worst so far:2 picked_rhs:1
        lhs:1,rhs: 3 = wp_option:r distance:4 -> worst so far:4 picked_rhs:3
        lhs:1,rhs: 4 = wp_option:y distance:2 -> worst so far:4 picked_rhs:3
        lhs:1,rhs: 5 = wp_option:b distance:4 -> worst so far:4 picked_rhs:3
at:12 picked:r
        lhs:2,rhs: 2 = wp_option:b distance:4 -> worst so far:4 picked_rhs:2
        lhs:2,rhs: 3 = wp_option:y distance:4 -> worst so far:4 picked_rhs:2
        lhs:2,rhs: 4 = wp_option:y distance:4 -> worst so far:4 picked_rhs:2
        lhs:2,rhs: 5 = wp_option:b distance:6 -> worst so far:6 picked_rhs:5
at:22 picked:b
        lhs:3,rhs: 3 = wp_option:y distance:4 -> worst so far:4 picked_rhs:3
        lhs:3,rhs: 4 = wp_option:y distance:6 -> worst so far:6 picked_rhs:4
        lhs:3,rhs: 5 = wp_option:b distance:2 -> worst so far:6 picked_rhs:4
at:32 picked:y
        lhs:4,rhs: 4 = wp_option:y distance:6 -> worst so far:6 picked_rhs:4
        lhs:4,rhs: 5 = wp_option:b distance:2 -> worst so far:6 picked_rhs:4
at:38 picked:y
        lhs:5,rhs: 5 = wp_option:b distance:2 -> worst so far:2 picked_rhs:5
at:40 picked:b
worst_path:rrbyyb
```

BUT: The puzzle says the worst program is 'rrbbyy'.

* So where do we go wrong?
* The first pick is trivial and complies with the puzzle explanation.
* But the second pick (although correct 'r') state distance options other than what I get?

    * Puzzle expects r (distance 6) y (distance 2), or b (distance 4)
    * I get at:6 picked:r y distance:2, b distance:2,r distance:4 ...
    * WAIT! We get DIFFERENT distance to 'r' for first and second examination?!

There must be something fishy with out next function?

* Let's go through this manually?
* When we have chosen to go to the first 'r'

```cpp
 0         1         2         3         4         5
 01234567890123456789012345678901234567890123456789
"roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv";
       ^
```
* There is in fact only two steps to 'y'
* So why do my code report a distance of four?

So my trace was wrong. I and up at picked_pos, I don't start there.

```text
solve_for(2,rybryb)
        lhs:0,rhs: 0 = wp_option:r distance:6 -> worst so far:6 picked_rhs:0
        lhs:0,rhs: 1 = wp_option:y distance:2 -> worst so far:6 picked_rhs:0
        lhs:0,rhs: 2 = wp_option:b distance:4 -> worst so far:6 picked_rhs:0
        lhs:0,rhs: 3 = wp_option:r distance:6 -> worst so far:6 picked_rhs:0
        lhs:0,rhs: 4 = wp_option:y distance:2 -> worst so far:6 picked_rhs:0
        lhs:0,rhs: 5 = wp_option:b distance:4 -> worst so far:6 picked_rhs:0
picked:r now_at:6
        lhs:1,rhs: 1 = wp_option:y distance:2 -> worst so far:2 picked_rhs:1
        lhs:1,rhs: 2 = wp_option:b distance:2 -> worst so far:2 picked_rhs:1
        lhs:1,rhs: 3 = wp_option:r distance:4 -> worst so far:4 picked_rhs:3
        lhs:1,rhs: 4 = wp_option:y distance:2 -> worst so far:4 picked_rhs:3
        lhs:1,rhs: 5 = wp_option:b distance:4 -> worst so far:4 picked_rhs:3
...
```

DARN! I must examine from a fixed start position!

* For now I start at 'picked position' while also picking a new one as I go!

I fixed the code so I now get the correct result for part 2 example.

```cpp
size_t to_p2(std::string const& waypoints,std::string const& program) {
    size_t result{};
    auto worst_path = program;
    size_t current_pos{0};
    for (size_t lhs=0;lhs<worst_path.size();++lhs) {
        size_t furthest_so_far{0};
        size_t picked_rhs{lhs};
        auto next_pos{current_pos};
        for (size_t rhs=lhs;rhs<worst_path.size();++rhs) {
            auto wp_option = worst_path[rhs];
            auto [pos_option,dist_option] = next(waypoints,current_pos,wp_option);
            if (dist_option > furthest_so_far) {
                furthest_so_far = dist_option;
                picked_rhs = rhs;
                next_pos = pos_option;
            }
            std::print(
                 "\n\tlhs:{},rhs: {} = wp_option:{} distance:{} -> worst so far:{} picked_rhs:{}"
                ,lhs
                ,rhs
                ,wp_option
                ,dist_option
                ,furthest_so_far
                ,picked_rhs);
        }
        std::print(
             "\nat: {} picked:{} now_at:{}"
            ,current_pos
            ,worst_path[picked_rhs]
            ,next_pos
        );
        std::swap(worst_path[lhs],worst_path[picked_rhs]);
        current_pos = next_pos;
    }
    std::print("\nworst_path:{}",worst_path);
    return result;
}
```

And I get a better trace.

```text
solve_for(2,rybryb)
        lhs:0,rhs: 0 = wp_option:r distance:6 -> worst so far:6 picked_rhs:0
        lhs:0,rhs: 1 = wp_option:y distance:2 -> worst so far:6 picked_rhs:0
        lhs:0,rhs: 2 = wp_option:b distance:4 -> worst so far:6 picked_rhs:0
        lhs:0,rhs: 3 = wp_option:r distance:6 -> worst so far:6 picked_rhs:0
        lhs:0,rhs: 4 = wp_option:y distance:2 -> worst so far:6 picked_rhs:0
        lhs:0,rhs: 5 = wp_option:b distance:4 -> worst so far:6 picked_rhs:0
at: 0 picked:r now_at:6
        lhs:1,rhs: 1 = wp_option:y distance:2 -> worst so far:2 picked_rhs:1
        lhs:1,rhs: 2 = wp_option:b distance:4 -> worst so far:4 picked_rhs:2
        lhs:1,rhs: 3 = wp_option:r distance:6 -> worst so far:6 picked_rhs:3
        lhs:1,rhs: 4 = wp_option:y distance:2 -> worst so far:6 picked_rhs:3
        lhs:1,rhs: 5 = wp_option:b distance:4 -> worst so far:6 picked_rhs:3
at: 6 picked:r now_at:12
        lhs:2,rhs: 2 = wp_option:b distance:4 -> worst so far:4 picked_rhs:2
        lhs:2,rhs: 3 = wp_option:y distance:2 -> worst so far:4 picked_rhs:2
        lhs:2,rhs: 4 = wp_option:y distance:2 -> worst so far:4 picked_rhs:2
        lhs:2,rhs: 5 = wp_option:b distance:4 -> worst so far:4 picked_rhs:2
at: 12 picked:b now_at:16
        lhs:3,rhs: 3 = wp_option:y distance:4 -> worst so far:4 picked_rhs:3
        lhs:3,rhs: 4 = wp_option:y distance:4 -> worst so far:4 picked_rhs:3
        lhs:3,rhs: 5 = wp_option:b distance:6 -> worst so far:6 picked_rhs:5
at: 16 picked:b now_at:22
        lhs:4,rhs: 4 = wp_option:y distance:4 -> worst so far:4 picked_rhs:4
        lhs:4,rhs: 5 = wp_option:y distance:4 -> worst so far:4 picked_rhs:4
at: 22 picked:y now_at:26
        lhs:5,rhs: 5 = wp_option:y distance:6 -> worst so far:6 picked_rhs:5
at: 26 picked:y now_at:32
worst_path:rrbbyy
```

Now we still need to actually calculate the distance traveled for the worst path.

IT WORKS! I got the correct result for part 2 on the full input.

* BUT OH MY - This is an ugly and convoluted solution!
* It examines the same option over and over!
* The mechanism just FEELS so sub-optional!

Surely there must be a cleaner way of keeping track of everything as we pick the next worst waypoint to travel to?

I now tried adding a current and next State and a seen mechanism to only examine waypoint candidates we have not yet examined.

```cpp
struct State {
    std::string worst_path;
    size_t lhs;
    size_t picked_rhs;
    size_t pos;
    size_t furthest_so_far;
}; // State

size_t to_p2(std::string const& waypoints,std::string const& program) {
    size_t result{};
    State current{
         .worst_path = program
        ,.lhs = 0
        ,.picked_rhs = 0
        ,.pos = 0
        ,.furthest_so_far = 0
    };
    for (size_t lhs=0;lhs<current.worst_path.size();++lhs) {
        State next {
            .worst_path = current.worst_path
            ,.lhs = lhs
            ,.picked_rhs = current.lhs
            ,.pos = current.pos
            ,.furthest_so_far = 0
        };
        std::set<char> seen{};
        for (size_t rhs=lhs;rhs<current.worst_path.size();++rhs) {
            auto wp_option = current.worst_path[rhs];
            if (seen.contains(wp_option)) continue;
            seen.insert(wp_option);
            auto [pos_option,dist_option] = to_next(waypoints,current.pos,wp_option);
            if (dist_option > next.furthest_so_far) {
                next.furthest_so_far = dist_option;
                next.picked_rhs = rhs;
                next.pos = pos_option;
            }
            std::print(
                 "\n\tlhs:{},rhs: {} = wp_option:{} distance:{} -> worst so far:{} picked_rhs:{}"
                ,lhs
                ,rhs
                ,wp_option
                ,dist_option
                ,next.furthest_so_far
                ,next.picked_rhs);
        }
        std::print(
             "\nat: {} picked:{} now_at:{}"
            ,next.pos
            ,next.worst_path[next.picked_rhs]
            ,next.pos
        );
        std::swap(next.worst_path[lhs],next.worst_path[next.picked_rhs]); // re-order
        current = next;
    }
    std::print("\nworst_path:{}",current.worst_path);
    result = to_distance(waypoints,current.worst_path);
    return result;
}
```

Still quite clumsy. But is some sense 'better'. What more can we identify to streamline?

F-IT! I rewrote the whole machinery based on first principle (as I now have understood it)

```cpp
size_t to_p2(std::string const& waypoints,std::string const& program) {
    size_t result{};
    auto worst_path = program;
    const auto PROGRAM_LEN = worst_path.size();
    size_t pos=0;

    for (size_t lhs=0;lhs<PROGRAM_LEN;++lhs) {

        size_t best{0};
        std::print("\nat {}",worst_path.substr(0,lhs));
        std::set<char> seen{};

        for (size_t rhs=lhs;rhs<PROGRAM_LEN;++rhs) {

            auto candidate = worst_path[rhs];

            if (seen.contains(candidate)) continue;
            seen.insert(candidate);

            auto [pos_option,distance_option] = to_next(waypoints,pos,candidate);

            std::print(
                "\n\tcandidate:{} distance:{}"
                ,candidate
                ,distance_option
            );

            if (distance_option > best) {
                best = distance_option;
                std::swap(worst_path[lhs],worst_path[rhs]); // pick

                std::print(
                    " -> {}"
                    ,worst_path.substr(0,lhs+1)
                );

            }
        }

    }
    result = to_distance(waypoints,worst_path);
    return result;
}
```

As a final touch I touched up the code to use actual modular arithmetic and a do-while loop to better express that we always search from the position next after where we are.

```cpp
std::pair<size_t,size_t> to_next(std::string const& waypoints,size_t pos,char wp) {
    auto const WAYPOINTS_COUNT = waypoints.size();
    size_t dist{0};
    do {
        pos = (++pos) % WAYPOINTS_COUNT;
        ++dist;
    } while (waypoints[pos] != wp);
    return std::make_pair(pos,dist);
}
```

## 20261201

I am GLAD that advent of code seems to be 'back' as a fun exercise for humans?

I found todays puzzle a nice appetizer to get going this year. And I did not feel there was any attempts in the problem formulation to try and hamper any AI solution attempts. We know AI can solve these problems. But the fun is to be able to figure out how I want to tell the computer how the solution should be computed.

REFRESHING!

## 20261120

I am setting up for advent of code 2026.

* For now I have all source in /src
* I went with my 'repl' for now
    * It detects changes in src/ and executes a command
    * See [macOS go_repl.zsh](../go_repl.zsh)
    * See [rinse_and_repeat.py](../rinse_and_repeat.py)
    * See [command_to_repeat.txt](../command_to_repeat.txt)
