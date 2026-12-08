#define DAY "8"
#include <string>
#include <print>
#include <sstream>
#include <fstream>
#include <algorithm>
#include <set>
#include <map>
#include <numeric>
#include <chrono>

#include <gtest/gtest.h>

#include "in_to_string.cpp"
#include "string_to_lines.cpp"
#include "to_splits_view.cpp"

// seed,start,length
using Model = std::tuple<std::string,int,int>;

Model parse(int part,std::string_view sv) {
    Model result{};
    auto lines = string_to_lines(sv);
    std::string seed{};
    int start{};
    int length{};
    for (auto line : lines) {
        std::print("\nline:{}",line);
        auto tokens = to_splits_view(line,' ');
        // std::print("\ntokens:{}",tokens);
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
    }
    return result;
}

std::string solve_for(int part,Model model) {
    std::string answer{"??,??"};
    std::print("\nsolve_for: {}",model);

    if (part==1) {
        auto [seed,start,length] = model;
        std::string current = seed;

        for (size_t step=1;true;++step) {
            std::string_view picked_snippet{&current[step-1],step};
            auto next = current + std::string(
                picked_snippet.rbegin()
                ,picked_snippet.rend()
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

namespace test {
std::vector<std::string> test_in = {
R"(Seed: abcde
Password start: 60
Password length: 8)"
};

    class P1Test : public ::testing::Test {
    protected:
        const std::vector<std::string> EXPECTED{
            // Step 1:
            // abcdea
             "abcdea"

            // Step 2:
            // abcdeacb
            ,"abcdeacb"

            // Step 3:
            // abcdeacbedc
            ,"abcdeacbedc"

            // Step 4:
            // abcdeacbedccaed
            ,"abcdeacbedccaed"

            // Step 5:
            // abcdeacbedccaedebcae
            ,"abcdeacbedccaedebcae"

            // Step 6:
            // abcdeacbedccaedebcaecdebca
            ,"abcdeacbedccaedebcaecdebca"

            // Step 7:
            // abcdeacbedccaedebcaecdebcaaccdebc
            ,"abcdeacbedccaedebcaecdebcaaccdebc"

            // Step 8:
            // abcdeacbedccaedebcaecdebcaaccdebcdeaccdeb
            ,"abcdeacbedccaedebcaecdebcaaccdebcdeaccdeb"

            // Step 9:
            // abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccde
            ,"abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccde"

            // Step 10:
            // abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccdeacbedeaccd
            ,"abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccdeacbedeaccd"

            // Step 11:
            // abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccdeacbedeaccdceacbedeacc            
            ,"abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccdeacbedeaccdceacbedeacc"

        };

        decltype(parse(1, std::string_view{})) model;

        void SetUp() override {
            std::istringstream in{test_in[0]};
            // static so that it stays put while parsing on it with std::string_view
            static auto s = in_to_string(in);
            model = parse(1, s);
        }
    };

    using P2Test = P1Test;

    TEST(p1,parse_test_in) {
        std::istringstream in{test_in[0]};
        auto s = in_to_string(in);
        auto model = parse(1, s);
        std::println("");
        auto [seed,start,length] = model;
        EXPECT_EQ(seed,"abcde");
        EXPECT_EQ(start,60);
        EXPECT_EQ(length,8);
    }

    TEST_F(P1Test,test_driven_dev) {
        auto [seed,start,length] = model;
        std::string current = seed;

        for (size_t step=1;step<=EXPECTED.size();++step) {
            auto ix = step-1;
            auto lx = step;
            std::string_view picked_snippet{&current[ix],lx};
            auto next = current + std::string(
                picked_snippet.rbegin()
                ,picked_snippet.rend()
            );
            std::print("\n\tstep:{} -> next:'{}'",step,next);
            std::print("\n");
            EXPECT_EQ(next,EXPECTED[ix]);

            current = next;
        }

        // Step 1:
        // abcde
        // ^    v
        // abcdea

        // Step 2:
        // abcdea
        //  ^^   vv
        // abcdeacb


        // Step 3:
        // abcdeacb
        //   ^^^   vvv
        // abcdeacbedc


        // Step 4:
        // abcdeacbedc
        //    ^^^^    vvvv
        // abcdeacbedccaed

        // Step 5:
        // abcdeacbedccaed
        //     ^^^^^      vvvvv
        // abcdeacbedccaedebcae

        // Step 6:
        // abcdeacbedccaedebcae
        //      ^^^^^^         vvvvvv
        // abcdeacbedccaedebcaecdebca

        // Step 7:
        // abcdeacbedccaedebcaecdebca
        //       ^^^^^^^             vvvvvvv
        // abcdeacbedccaedebcaecdebcaaccdebc

        // Step 8:
        // abcdeacbedccaedebcaecdebcaaccdebc
        //        ^^^^^^^^                  vvvvvvvv
        // abcdeacbedccaedebcaecdebcaaccdebcdeaccdeb

        // Step 9:
        // abcdeacbedccaedebcaecdebcaaccdebcdeaccdeb
        //         ^^^^^^^^^                        vvvvvvvvv
        // abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccde

        // Step 10:
        // abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccde
        //          ^^^^^^^^^^                               vvvvvvvvvv
        // abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccdeacbedeaccd

        // Step 11:
        // abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccdeacbedeaccd
        //           ^^^^^^^^^^^                                       vvvvvvvvvvv
        // abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccdeacbedeaccdceacbedeacc

// Password starting at 60th letter, 8 letters long:
// abcdeacbedccaedebcaecdebcaaccdebcdeaccdebbedeaccdeacbedeaccdceacbedeacc
//                                                            ^^^^^^^^
        auto answer = current.substr(start-1,length);
        EXPECT_EQ(answer,"dceacbed");
    }

    TEST_F(P1Test,solve_test_in) {
        auto answer = solve_for(1,model);
        std::println("");
        EXPECT_EQ(answer,"dceacbed");
    }

    TEST_F(P2Test,test_driven_dev_p2) {
        auto [seed,start,length] = model;
        start += 100000000000000;
        // start += 101;
        std::string current = seed;
        std::string answer="??";

        const size_t DEBUG_MAX_STEPS = 10;

        size_t snippet_paste_ix{seed.size()};
        std::string password{};

        // step when we should have produced output for password
        auto N = std::ceil(std::sqrt(2*((start-1)+length)));
        // Step when we should have produced input for step N
        auto K = std::ceil(std::sqrt(2*(N + seed.size())));
        std::print("\nK: {} N:{}",K,N);

        auto to_paste_ix = [&seed](size_t step){
            return seed.size() + (step-1)*step/2;
        };

        for (size_t step=1;step<=N;++step) {
            auto ix = step-1;
            auto lx = step;

            if (true) {
                // Investigate
                auto tip = to_paste_ix(step);
                std::print("\n{} snippet_paste_ix:{} tip:{}",step,snippet_paste_ix,tip);
            }

            std::string_view picked_snippet{&current[ix],lx};
            auto snippet_to_append = std::string(
                    picked_snippet.rbegin()
                    ,picked_snippet.rend()
                );

            if (true) {
                // Investigate
                auto password_begin = (start-1);
                auto password_end = password_begin + length;
                std::pair<size_t,size_t> pr{password_begin,password_end};

                std::pair<size_t,size_t> sr{snippet_paste_ix,snippet_paste_ix+snippet_to_append.size()};

                std::print("\n{} sr:{} vs pr:{}",step,sr,pr);

                if ((sr.second >= pr.second) and (sr.first <= pr.first)) {
                    std::print(
                         "\n{} ENCLOSED"
                        ,step
                        ,sr
                        ,pr
                    );

                    int64_t pick_count = length - password.size();
                    int64_t snippet_pick_begin = pr.first - sr.first; // offset
                    password += snippet_to_append.substr(snippet_pick_begin,pick_count);
                    std::print(" picked:{} -> password:{}",pick_count,password);

                    answer = password;
                    break;

                }      
                else if ((sr.second > pr.first) and (sr.first < pr.first)) {
                    std::print(
                         "\n{}  BELOW"
                        ,step
                        ,sr
                        ,pr
                    );

                    int64_t pick_count = sr.second - pr.first;
                    int64_t snippet_pick_begin = snippet_to_append.size()-pick_count;
                    password += snippet_to_append.substr(snippet_pick_begin,pick_count);
                    std::print(" picked:{} -> password:{}",pick_count,password);


                }
                else if ((sr.second > pr.second) and (pr.first < sr.first)) {
                    std::print(
                         "\n{}  ABOVE"
                        ,step
                        ,sr
                        ,pr
                    );

                    int64_t pick_count = pr.second - sr.first;
                    int64_t snippet_pick_begin = 0;
                    password += snippet_to_append.substr(snippet_pick_begin,pick_count);
                    std::print(" picked:{} -> password:'{}'",pick_count,password);

                    answer = password;
                    break;
                }      


            }

            // This is the index where the picked_snippet we generated will be appended to the output
            // We need it to be able to detect the password range after we have stopped to extend the output
            snippet_paste_ix += step;

            // 1. We need an expression for the step that surely generates what we need for the password.
            bool password_overlaps_with_snippet{false};
            
            // 2. We need an expression for the step when we surely can stop extending the output!
            bool this_snippet_will_be_consumed{true};

            this_snippet_will_be_consumed = (step <= K);

            if (this_snippet_will_be_consumed) {
                current += snippet_to_append;
                // std::print("\n{} will be consumed for {}",step,snippet_paste_ix);
            }
            else {
                // std::print("\n{} Will NOT be consumed for {}",step,snippet_paste_ix);
            }


            // 3. We need a way to handle password range that overlaps with two outputs
            if (password_overlaps_with_snippet) {
                // Pick from picked_snippet to password


                bool whole_password_is_picked{false};
                if (whole_password_is_picked) {
                    answer = password;
                    break;    
                }
            }

            // if (step>DEBUG_MAX_STEPS) {
            //     answer = std::format("BREAK on DEBUG_MAX_STEPS:{}",step);
            //     break;
            // }
        }

        std::print("\n");

        // dceacbed
        // EXPECT_EQ(answer,"dceacbed");

        EXPECT_EQ(answer.size(),length);
        EXPECT_EQ(answer,"edebcaac"); // part 2 example
    }

    auto run_selected_tests(int part) {

        const std::string SELECTED_TEST{"test_driven_dev_p2"};

        std::string filter_arg{std::format(
             "--gtest_filter=*.{}"
            ,SELECTED_TEST
        )};
        std::print("\nrun_selected_tests '{}'",filter_arg);
        char dummy_arg_0[1] = "";
        char* google_argv[] = {
             dummy_arg_0
            ,filter_arg.data()
        };
        int google_argc = 2;
        ::testing::InitGoogleTest(&google_argc,google_argv);

        int result = RUN_ALL_TESTS();  
        return result;      
    }

}

int main(int argc,char* argv[]) {
    std::print("\n-------------------------------");
    std::print("\nHello from day {}",DAY);
    std::print("\n-------------------------------");
    std::print("\n\n");
    try {

        if (argc == 1) {
            auto result = test::run_selected_tests(1);
            auto all_pass = (result == 0);
                
            std::cout << "All tests " << (all_pass ? "PASSED" : "FAILED") << std::endl;
            return all_pass; 
        }
        else if (argc == 2) {
            // Run selected tests for part
            size_t part = std::stoi(argv[1]);
            auto result = test::run_selected_tests(part);
            auto all_pass = (result == 0);
                
            std::cout << "All tests " << (all_pass ? "PASSED" : "FAILED") << std::endl;
            return all_pass; 

        }
        else if (argc > 2) {
            // run required part on provided file
            size_t part = std::stoi(argv[1]);
            auto file = argv[2];
            std::fstream in{file};
            auto sv = in_to_string(in);
            auto model = parse(1,sv);
            auto result = solve_for(part,model);
            std::print("\nDay:{} Part:{} Answer:{}",DAY,part,result);
        }
        else {
            throw std::format("Please provide part and optional input file");
        }
    }
    catch (std::string const& s) {
        std::print("\n{}",s);
    }
    catch (...) {
        std::print("ERROR: General Exception caught");
    }
    std::print("\nBYE!");
    return 0;
}