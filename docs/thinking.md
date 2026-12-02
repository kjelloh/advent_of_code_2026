# Advent of Code 2026 Thinking

I find 'thinking by writing' is a valuable tool to figure stuff out and get a record of what I have done (and why)

* I aim at only using manual look-up at [cppreference.com](https://cppreference.com)

## 20261202

This day part 2 triggered my shortcomings to deal with details and complexity.

Part one was easy enough. Travel a circular list of waypoints as diereted by a list of waypoints to visit (called a program).

But for part 2 the task was to arrange the waypoints to visit so each travel was the longest possible one from where we currently were.

* So we need keep track of where we are (as in part 1)
* But we need to also keep track of waht waypoints we have alreadu visited.
* And then, given where we have traveled, pick the next waypoint to visit that is furthest away.

At first I tried to implement this on-the-fly based on the code I used for part 1.

* But for me it just fell apart in that the different aspects of the complexity refused to come together into something that accomplisehd the re1quired result.

So I started to 'chew the elephant'.

I designed code so I could ask two things.

* What is the distance from where I am to where I want?
* What is the total distance to travel to visit all waypoints given by a program?

Equipped with this I could tackle the algorithm to arrange the waypoints so each waypoint to visit is always the furthest away from where we currently are.

Here I struggled a while.

* Should I pick waypoints from note-yet-picked to a picked 'set'?
* Or should I re-arrange an existing program?

As I said I tried the first approach first and found that I failed to find a good way to search, pick and move a picked waypoint. I tried an std::set but then I could not iterate over the members. I also later realised that a set was the wrong approach as it did also not preserve multiple occuernce of the same waypoint.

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

So how do I cahnge the design of my program to take different path for part 1 and 2?

* I could  make all data to be taken by argument?

```sh
>./a.out some_program.txt
```

* Or I could try to continue to have the app apply hard coded programs for test if no input file is provided?

Taking a step back I think the first apporach is perhaps the best one?

* Then I will have my solution always asume input defined by argument?


## 20261201

I am GLAD that advent of code seems to be 'back' as a fun exersice for humans?

I found todays puzzle a nice apetizer to get going this year. And I did not feel there was any attempts in the problem formulation to try and hamper any AI solution attempts. We know AI can solve these problems. But the fun is to be able to figure out how I want to tell the computer how the solution should be computed.

REFRESHING!

## 20261120

I am setting up for advent of code 2026.

* For now I have all source in /src
* I went with my 'repl' for now
    * It detects changes in src/ and executes a command
    * See [macOS go_repl.zsh](../go_repl.zsh)
    * See [rinse_and_repeat.py](../rinse_and_repeat.py)
    * See [command_to_repeat.txt](../command_to_repeat.txt)
