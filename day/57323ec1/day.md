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

Well, OK. My design does not compose?

* The API is to add vertex and edges using the string names.
* But then I need to create or look up the integer vertex somehow.
* I fail to get this to flow easily?
* For add_vertex I need to check if the string vertex already exist.
    * If it does then what? Ignore?
    * But it comes with an optional position.
    * Hm, maybe I shall use different calls for new vertex and existing ones?
    * But then for add_edge I don't know if the vertex already exist?
    * What a mess?

So I made some design decisions to carry on.

* I made a helper to_int_v that JIT-creates the vertex if it does not exist.
* I then used it for add_edge to be able to get the integer id edge.

But tne I had another issue.

* I need to normalize the edge to ensure look-up always succeeds!
* An edge is the same edge regardless of vertex 1 and 2 order!

```cpp
    ShovelGraph& add_edge(std::string const& lhs,std::string const& rhs,RelationWeight rw) {
        auto int_lhs = this->to_int_v(lhs,std::nullopt);
        auto int_rhs = this->to_int_v(rhs,std::nullopt);
        if (int_rhs<int_lhs) std::swap(int_lhs,int_rhs); // normalize
        m_e2w[Edge{int_lhs,int_rhs}] = rw;
        return *this;
    }
```

I feel I am digging my grave here? Will this design actually allow me to be efficient?

DARN! This graph IS directional?!!

* If A is 'between' B and C
* Then B is NOT 'between' A!!

OK. So is there a problem if I make the graph directional?

But WAIT! There IS a relation back from B and C to A for a 'between' relationship!

* B relates to A as, what (parent)?

You know what? Lets skip the idea of being fancy and have an integer vertex graph in the bottom?

* My existing integer graph is unidirectional, so I can NOT reuse it.

So then we can instead just make our ShovelGraph directional and just use the string names as nodes?

I decided to carry buy making my int graph be configurable to a directed graph.

So now I seem to have a log of the example graph?

```text
A at (10606,13707)
B at ??
        (17,-161) From A
C at ??
        (-91,60) From D
D at ??
        Between B
        Between E
E at (10379,13888)
G at ??
        (0,0) From H
H at ??
SHOVEL at ??
        Between C
        Between F
F at ??
V:9 E:7
```

Seems to comply with the example input as far as I can tell?

If I now apply this to my input I can draw some conclusions.

* I get vertices that has three 'between' relations?

```text
HKKD at ??
	Between BRF
	Between HWQR
	Between GH
```

Is there a bug in my code?

* Input 'line:HKKD is between GH and BRF' ok
* So where does the 'HWQR' come from?

    * line:HKKD is between BRF and HWQR
    * line:HWQR is between HHQS and MCNDC

So it seems I somehow still add an edge both ways?

Can I trigger on lhs 'HKKD'  and rhs 'HWQR'

The calls to add_edge are the correct ones.

* add_edge(HWQR,HHQS)
* add_edge(HWQR,MCNDC)
* add_edge(HKKD,HWQR)

So why does the adjacency list of 'HKKD' get 'HWQR' as a member?

Maybe a four 'between' example can shed some light?

```text
WKTCG at ??
	Between VDQTK
	Between JBMPJ
	Between RBDT
	Between HQTFNC
```

* I spend too much time shoving my solution into standard data structures like Graph!
* And tried to re-use my integer Graph from yesterday.

You know, F* IT!

Let's start over!

* Lets take this in REALLY small and naive steps!
* First we can just create 'what we know' about each vertex?
* And put it all in a vector?

This worked out quite well so far.

* A plain vanilla tuple for the instruction

```cpp
using Instruction = std::tuple<
     std::string_view // id
    ,int // Knowledge
    ,Vec // at or diff
    ,std::string_view // id 1
    ,std::string_view // id 2
>;

using Model = std::vector<Instruction>;
```

* Construct in place in parser (e.g., for 'at' instruction)

```cpp
            Instruction instr {
                 lhs // std::string_view // id
                ,Knowledge::At // ,Knowledge
                ,at // ,Vec // at or diff
                ,"" // ,std::string_view // id 1
                ,"" // ,std::string_view // id 2
            };

```

We can simplify even further if we dare to use a readable string as the 'type' of knowledge.

Now the vector of tuples can be printed by-default by C++23 std lib.

```text
[("A", "at", (10606, 13707), "", ""), ("E", "at", (10379, 13888), "", ""), ("F", "at", (9960, 13817), "", "")]
```

Now we can make a test to follow the proposed solution of the example.

```text
SHOVEL is between F and C. F is at 9960,13817, but C is unknown.
C is -91,+60 from D, but the location of D is unknown.
D is between E (at 10379,13888) and B (unknown).
B is +17,-161 from A (which is at 10606,13707). So, B must be at 10623,13546.
Now that B and E are known, D must be exactly halfway between them at 10501,13717.
That means C must be at 10410,13777 (-91,+60 from D).
Since SHOVEL is exactly halfway between F (9960,13817) and C, SHOVEL must be at 10185,13797.
```

The naive approach is to make a test that follows these steps.

```cpp
    TEST_F(P1Test,example_locate_shovel) {
        // SHOVEL is between F and C. F is at 9960,13817, but C is unknown.
        auto iter = std::ranges::find_if(
            model
            ,[](auto instr){
                auto [id,knowledge,vec,id2,id3] = instr;
                return id == "SHOVEL";
            }
        );
        // C is -91,+60 from D, but the location of D is unknown.
        // D is between E (at 10379,13888) and B (unknown).
        // B is +17,-161 from A (which is at 10606,13707). So, B must be at 10623,13546.
        // Now that B and E are known, D must be exactly halfway between them at 10501,13717.
        // That means C must be at 10410,13777 (-91,+60 from D).
        // Since SHOVEL is exactly halfway between F (9960,13817) and C, SHOVEL must be at 10185,13797.    
    }
```

We now see we need a better way to iterate these steps?

* An adjacency list would be convenient to look up a node.
* I would also be tempted to queue some state so we can 'explore' these steps?