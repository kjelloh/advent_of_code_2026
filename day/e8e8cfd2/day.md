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

This produces the correct solution for part 1.

Now for part 2 we are to add 100000000000000 to where the password starts in the generated string!

* So now we can no longer produce the WHOLE generated output!
* We need to just keep a window large enough so we can keep extending.

So how large window do we need?

* We are to pick what to extend from the window from step N to 2*N

```cpp
    std::string_view snippet{&current[step-1],step};
```

* And we are to pick the password from M to M + length (M = start + 100 000 000 000 000)

So how far away is the position M where we are to read out the password?

* First step: Extends with 1
* Second step: Extend with 2.
* So step N: Extend with N

Total extension length at step N is 1+2+3+4+...N = N*(N+1)/2

* So when N*(N+1)/2 > (M + length) we have enough?
* This happens when square_root(N*(N+1)/2) > square_root(M + length)

    * If we raise lhs to square_root(N*N/2) this should be > M?
    * We then have N/square_root(2) > square_root(M)
    * Roughly square_root(100 000 000 000 000) = roughly 32 000 000

Hm... I wonder if we can use an std::vector that grows?

* The naive approach could be to prune the vector from the first N entries?
* WAIT! NO! The problem is that we need to READ at 100 000 000 000 000!
* It does not matter that we are done after 32 000 000 steps.

We need a better way to NOT store parts of the generated output we never use.

* We stop generating new extensions at around step 32 000 000
* So we actually only need to store that much?
* Because at step N we generate N new output.
* We know that output goes at the end of the N(N+1)/2 extended seed.

It seems at some point we know we will not consume any input past 32 000 000 or so?

* And from then on we only need to keep the generated extension?
* Or rather, the extension that will contain the password?

AHA! If we keep track of the start and end index of the generated extension?

* Then we can stop when it covers the range where the password is?!!

Let's try!

I now suspect we can actually test our new approach on the part 1 example?

* Even for this shorter output we still can skip to store what we never will consume?

```text
Seed: abcde
Password start: 60
Password length: 8

...

Step 11:
0         1         2         3         4         5         6         7          
01234567890123456789012345678901234567890123456789012345678901234567890123456789
abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccdeacbedeaccd
          ^^^^^^^^^^^                                       vvvvvvvvvvv
abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccdeacbedeaccdceacbedeacc

Password starting at 60th letter, 8 letters long:
abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccdeacbedeaccdceacbedeacc
                                                           ^^^^^^^^
01234567890123456789012345678901234567890123456789012345678901234567890123456789
0         1         2         3         4         5         6         7          

```

* So we can stop extending our output at step 11
* We know this because we have then extended the output with 11*12/2 = 66 chars (total 66+5 = 71)
* So the break condition is (step*(step+1)/2 + seed.size()) > (start+length)

    * In the example: 66+5 > 60+8

DARN! No! I am thinking backwards!

* We have two limits.
* One limit is when we need no more output to consume.

    * This happened at step 6 in the example

    ```text
    Step 6:

    0         1         2         3         4         5         6         7          
    01234567890123456789012345678901234567890123456789012345678901234567890123456789
    abcdeacbedccaedebcae
        ^^^^^^         vvvvvv
    abcdeacbedccaedebcaecdebca
    ```

    * At step 6 we generated a 6 char output at pos 5 + 6*(6+1)/2 = 21
    * DARN these zero vs 1 indexing (and off-by-1 algebra)!
    * What is going on?

    * At step 1 we generate 1 char and append it at index 5 (5 + 1*(1+1)/2 -1)

    ```text
    Step 1:
    0         1         2         3         4         5         6         7          
    01234567890123456789012345678901234567890123456789012345678901234567890123456789
    abcde
    ^    v
    abcdea
    ```

    * At step 1 we generate 1 char and append it at index 6 (5 + 2*(2+1)/2 -1)


    ```text
    Step 2:
    0         1         2         3         4         5         6         7          
    01234567890123456789012345678901234567890123456789012345678901234567890123456789
    abcdea
    ^^    vv
    abcdeacb
    ```

    * OH! I See! The index for append is the output size AFTER last append BEFORE this one!
    * So at step N the output size is from last append at step N-1.
    * The append index at step N is thus seed.size() + (N-1)(N)/2 - 1.

    * So back to our step 6!

    ```text
    Step 6:

    0         1         2         3         4         5         6         7          
    01234567890123456789012345678901234567890123456789012345678901234567890123456789
    abcdeacbedccaedebcae
        ^^^^^^         vvvvvv
    abcdeacbedccaedebcaecdebca
    ```

    * At step 6 we generated a 6 char output at pos 5 + (6-1)*(6)/2 - 1 = 19
    * And we know we consume this at step 11 when we produce wht we need for the password

    ```text
    Step 11:
    0         1         2         3         4         5         6         7          
    01234567890123456789012345678901234567890123456789012345678901234567890123456789
    abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccdeacbedeaccd
            ^^^^^^^^^^^                                       vvvvvvvvvvv
    abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccdeacbedeaccdceacbedeacc

    Password starting at 60th letter, 8 letters long:
    abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccdeacbedeaccdceacbedeacc
                                                            ^^^^^^^^
    01234567890123456789012345678901234567890123456789012345678901234567890123456789
    0         1         2         3         4         5         6         7          
    ```    

    * DARN! In the example we need the output from both step 10 and 11!
    * The password overlaps with both step 10 and 11 output!
    * Still, step 6 is enough to generate input for step 11
    * AHA! So it is the break at step 11 that determines the stop-extending at step 6!


* The other limit is when what we generated contains the password

AND we also have to consider that the password overlaps two of our generated outputs!

* We can attend to this by detecting how the password range fits the range we generated?

```text

password:                    |           |
generated case 1:      |             |
generated case 2:         |                 |
generated case 2:                 |                 |
```

Question is how devilish this puzzle is?

* Maybe we are lucky and the generated output will contain the password in full?
* We can aim for this and detect if it does not?

Ok, let's keep the eye on the ball!

* First we need an expression for the step that surely generates what we need for the password.
* Then we need an expression for the step when we surely can stop extending the output!
* And we also need a way to handle password range that overlaps with two outputs

I suppose we can design some idea-code to see if we can make it work?

```cpp
    TEST_F(P2Test,test_driven_dev_p2) {
        auto [seed,start,length] = model;
        // start += 100000000000000;
        std::string current = seed;
        std::string answer="??";

        const size_t DEBUG_MAX_STEPS = 10;

        size_t snippet_paste_ix{seed.size()};
        std::string password{};

        for (size_t step=1;step<=EXPECTED.size();++step) {
            auto ix = step-1;
            auto lx = step;
            std::string_view snippet{&current[ix],lx};

            // This is the index where the snippet we generated will be appended to the output
            // We need it to be able to detect the password range after we have stopped to extend the output
            snippet_paste_ix += snippet.size();

            // 1. We need an expression for the step that surely generates what we need for the password.
            bool password_overlaps_with_snippet{false};

            // 2. We need an expression for the step when we surely can stop extending the output!
            bool this_snippet_will_be_consumed{true};

            if (this_snippet_will_be_consumed) current += std::string(
                snippet.rbegin()
                ,snippet.rend()
            );

            // 3. We need a way to handle password range that overlaps with two outputs
            if (password_overlaps_with_snippet) {
                // Pick from snippet to password
                // TODO...

                bool whole_password_is_picked{false};
                if (whole_password_is_picked) {
                    answer = password;
                    break;    
                }
            }

            if (step>DEBUG_MAX_STEPS) {
                answer = std::format("BREAK on DEBUG_MAX_STEPS:{}",step);
                break;
            }
        }


        EXPECT_EQ(answer,"edebcaac");
    }

```

My head HURTS!

* How can we detect if our snippet will be consumed to get us to produce the password?
* We need an expression that tells us if we produce output for a step we will never perform.
* That is, a step past the step where we produced the output for the password.

No we actually need to be so precise?

* Maybe we can just be in the ballpark?
* One snippet or two to mush does not hurt?
* At step N we produce the output for zero index (seed.size() + (N-1)*N/2)
* DARN! Out input start index is 1-based! *SIGH*
* OK, What is a safe N to stop extending the output?
* We had it before, it should be safe to stop when N*N/2 is past start+length?
* That is, when N > square_root(2*(start+length))?

For our example this is square_root(2*(60+8)) = 11,66

NOPE! Did it again! I missed a step?

* Yes I need to do it twice?
* 11 is the step when we expect the password to be fully generated.
* So we can stop when we generate what we CONSUME for step 11.
* This happens at step K when whe generate the output for index (K-1)*K/2
* So we have the same condition as above.
    * It should be safe to stop extending the output when K*K/2 > what we consume in step 11.

So if we define max_step = square_root(2*(start+length))

* Then max_expand_step is square_root(2*(max_step+length))...

OK, I need to run some code (my head spins!)

I can confirm with this code that I c an compute and accumulate to the same 'append index'

```cpp
        for (size_t step=1;step<=EXPECTED.size();++step) {
            auto ix = step-1;
            auto lx = step;
            std::string_view snippet{&current[ix],lx};

            {
                // Investigate
                auto tip = seed.size() + (step-1)*step/2;
                std::print("\nsnippet_paste_ix:{} tip:{}",snippet_paste_ix,tip);
            }

            snippet_paste_ix += snippet.size();

```

This means that we can make a function that calculates the 'paste index' given a step.

I now tried to repeat the output-to-step expression twice.

```cpp
        {
            // Investigate

            auto N = std::ceil(std::sqrt(2*((start-1)+length)));
            auto K = std::ceil(std::sqrt(2*(N + seed.size())));
            std::print("\nK: {} N:{}",K,N);

        }
```

Which is close enough.

* At step N we are sure we have generated the output

    * zero indexing gives (start-1)
    * std::ceil gives the next hightest integer (so we don't get one step too few)

With this we should have what we need?

* We stop expand output for step > K?
* We should generate sufficient output for password after step N?

Now we need to 'pick' to the password from the snippet when it is in range for the password.

OK, I am struggling with the indexing and overlapping ranges problem.

* I now get that a snippet 'edccaedeb' shall contain the first character of the password.
* But 'edccaedeb' is NOT found at the end of the output in the example!

AHA! I forgot to work on the reversed output!

OK, now I have a MESS with picking the password. I need to track down where my ranges get wrong.

* I get step 10 snippet correct.

```text
10 snippet_paste_ix:50 tip:50
10 sr:(50, 61) vs pr:(59, 68)
10 snippet_to_append:'acbedeaccd' BELOW
```

* But should be paste range 0..60

```text
Step 10:
0         1         2         3         4         5         6         7          
01234567890123456789012345678901234567890123456789012345678901234567890123456789
abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccde
         ^^^^^^^^^^                               vvvvvvvvvv
abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccdeacbedeaccd
```

```text
23514 
sr:(276442346, 276465860)
pr:(276447291, 276447299)
23514  BELOW picked:18569
```