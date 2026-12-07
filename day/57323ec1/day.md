# --- Day 7: Lava Flows ---

Full puzzle description at [Advent of code 2026 day 7](https://adventofcode.com/2026/day/7).

We are to locate a 'shovel' given a list of location descriptions.

```text
A is at 10606,13707
B is +17,-161 from A
C is -91,+60 from D
E is at 10379,13888
G is +0,-0 from H
SHOVEL is between F and C
F is at 9960,13817
D is between E and B
```

So the puzzle seems to be to expand our search space by 'filling in the blanks' until the 'blanks' we need to locate the shovel is known. 

The puzzle warns us that 'there are a lot of extra unrelated instructions'

Does this mean we should start at the shovel and work backwards?

* Then we avoid filling in 'blanks' that does not help us?

The real input uses text as location names.

```text
...
HKKD is between BRF and HWQR
SKPSCW is at 20512,17353
...
```

What type of 'blanks' do we have?

* We have exact locations 'aaa is at xxx,yyy'
* We have translation locations 'aaa is +/- from bbb' 
* We have relative locations 'aaa is between bbb and ccc'

How do we parse this?

* Can we simplify by looking for a telling in the input?
* 'is at' tells us the form 'label ... fix position'
* 'is' and 'from' tells us the form 'label ... translation vector ... label'
* 'is between' tells us the form 'aaa ... bbb and ccc'

So parsing is done and I have introduced a sparse grid class.

```cpp
Model parse(int part,std::istream& in) {
    std::print("\n<PARSE>");
    Model result{};
    auto sv = in_to_string(in);
    auto lines = string_to_lines(sv);
    for (auto line : lines) {
        std::print("\nline:{}",line);
        auto tokens = to_splits_view(line,' ');
        std::print("\ntokens:{}",tokens);
        if (line.contains("is at")) {
            auto lhs = tokens[0];
            auto pos = tokens[3];
            auto [sx,sy] = to_split_view(pos,',');
            Vec at{std::stoi(std::string(sx)),std::stoi(std::string(sy))};
            std::print(" -> AT: {} {}",lhs,at.to_string());
        }
        else if (line.contains("from")) {
            auto lhs = tokens[0];
            auto vec = tokens[2];
            auto rhs = tokens[4];
            auto [sx,sy] = to_split_view(vec,',');
            Vec diff{std::stoi(std::string(sx)),std::stoi(std::string(sy))};
            std::print(" -> FROM: {} {} {}",lhs,diff.to_string(),rhs);
        }
        else if (line.contains("between")) {
            auto lhs = tokens[0];
            auto rhs1 = tokens[3];
            auto rhs2 = tokens[5];
            std::print(" -> BETWEEN:{} {} {}",lhs,rhs1,rhs2);
        }
        else {
            throw std::format("Failed to parse '{}'",line);
        }
    }

    std::print("\nmodel:{}",result);

    return result;
}
```

* My choice to parse on std::string_view came home to bite me!
* When creating integer coordinates I need string_view to string and then string to int!

OK, that's type safe and don't-pay-for-what-you-don't-use for you (no implicit string_view to string conversion).

Now question is what model I shall go for to solve this puzzle?

* We need a model for our search space
* Maybe a state that reflects how much we know about vertex relations?

    * vertex at (always known)
    * vertex a is vertex b + vec (known is b is known)
    * vertex a is vertex b + (vertex c - vertex b)/2 (known if both b and c are known)

AHA! We have a 'ladder of knowledge'?!

* No unknowns
* One unknown
* Two unknowns

This is good news for our search algorithm.

* We have a heuristic to know if we improve

So my hunch is that we can view the search as starting with the shovel and build the search graph out to at-pos leafs?

* Start at current = SHOVEL (push to queue)
* Loop until no unknowns to locate SHOVEL
    * pop a current from queue
    * Apply optional optimizations
    * Visit all next that relates to current (FROM or BETWEEN relation)

Something along those lines?

* The real input has 806 entries
* We don't know how many of those are relevant
* Each entry states a fact (at), one unknown (from) and two unknowns (between)
* This is a branch factor of at most two?
* 806 squared is around a million.

OK, lets park that for now. How should I model the search space?

* I now realize this is a graph problem with 'weighted' edges.
* And edge can model a 'between' or a 'from' relation.
    * A between-edge carries to value
    * A 'from' edge carries a vector that defines the location offset.

So we need a way to assign a type (from or between) and a vector for from-edges.

How can we model such a weighted graph?

* In an unweighted graph we can use a simple adjacency list vertex -> set of vertices
* I a weighted graph we need to map a vertex to a set of pairs vertex + weight?

Let's try it!

OK, first I need to create a mapping from vertex names to the integer-vertex graph I went for.

DARN! Each vertex has a weight too!

* Each vertex has a known or unknown position!
* So each vertex has an optional position and each edge carries a relation-weight!

And this is where I get confused!

* I want my graph to model vertices and edges.
* I want each vertex to carry an known or unknown location.
* And I want each edge to carry a relation value.

How do I model such a graph?

* I want to locate a vertex by its integer id.
* I also want to query for a vertex position value.
* And I want to query an edge for its relation value.

Does this mean I should implement this with lookup tables?

* Look up vertex position value?
* Look up edge relation value?

It seems the right thing to do?

Let's try!