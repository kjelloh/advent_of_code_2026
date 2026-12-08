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
        std::print("\ntokens:{}",tokens);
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
    std::print("\n{}",model);

    if (part==1) {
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
        decltype(parse(1, std::string_view{})) model;

        void SetUp() override {
            std::istringstream in{test_in[0]};
            // static so that it stays put while parsing on it with std::string_view
            static auto s = in_to_string(in);
            model = parse(1, s);
        }
    };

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
        std::vector<std::string> expected{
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
            EXPECT_EQ(next,expected[ix]);

            current = next;
            ++step;
        }

        // Step 2:
        // abcdea
        //  ^^   vv
        // abcdeacb

        {
            auto ix = step-1;
            auto lx = step;
            std::string_view snippet{&current[ix],lx};
            auto next = current + std::string(
                snippet.rbegin()
                ,snippet.rend()
            );
            EXPECT_EQ(next,expected[ix]);

            current = next;
            ++step;
        }

        // Step 3:
        // abcdeacb
        //   ^^^   vvv
        // abcdeacbedc

        {
            auto ix = step-1;
            auto lx = step;
            std::string_view snippet{&current[ix],lx};
            auto next = current + std::string(
                snippet.rbegin()
                ,snippet.rend()
            );
            EXPECT_EQ(next,expected[ix]);

            current = next;
            ++step;
        }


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
    }

    TEST_F(P1Test,solve_test_in) {
        auto result = solve_for(1,model);
        std::println("");
        EXPECT_EQ(result,"");
    }

    auto run_selected_tests(int part) {

        const std::string SELECTED_TEST{"test_driven_dev"};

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