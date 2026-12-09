#define DAY "9"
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

using Model = std::vector<std::string>;
void print(Model model) {
    for (auto const& row : model) {
        std::print("\n{}",row);
    }
    std::print("\nR:{} x C:{}",model.size(),model[0].size());
}

Model parse(int part,std::string_view sv) {
    Model result{};
    auto lines = string_to_lines(sv);
    std::string seed{};
    int start{};
    int length{};
    for (auto line : lines) {
        std::print("\nline:{}",line);
        result.push_back(std::string(line));
    }
    return result;
}

std::string solve_for(int part,Model model) {
    std::string answer{"??,??"};
    std::print("\nsolve_for: {} x {}",model.size(),model[0].size());

    if (part==1) {
    }
    else {
    }

    std::print("\nanswer:{}",answer);
    return answer;
}

namespace test {
std::vector<std::string> test_in = {
R"(...#..
......
F...F.
L..7..
......
...#..)"
,R"(..........
.|.F..|...
..|....-..
...L.F-..J
L...#...-.
.....-...|
..7#L..|..
|.........
..||..-.-.
..........)"
};

std::vector<std::string> expected_in = {
R"(F-7#F7
L.....
F..JF.
L..7..
F.....
L-J#LJ)"
,R"(F7F-.....7
|||F..|L..
..||FJL-..
...LJF-..J
L..7#L..-7
F..JF-.F7|
|F7#L..|||
|||F...JLJ
||||..---7
LJLJL----J)"
,R"(F-7
|#|
L-J)"
};


    class P1Test : public ::testing::Test {
    protected:

        std::vector<Model> model{};
        std::vector<Model> repaired{};

        void SetUp() override {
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

    using P2Test = P1Test;

    TEST(p1,parse_test_in) {
        std::istringstream in{test_in[0]};
        auto s = in_to_string(in);
        auto model = parse(1, s);
        print(model);
        std::println("");
    }

    size_t to_base_print_time(char tile) {
        size_t result{};
        switch (tile) {
            case '|': result = 2;break; // | takes 2 microseconds to print.
            case '-': result = 3;break; // - takes 3 microseconds to print.
            case 'F': result = 5;break; // F takes 5 microseconds to print.
            case '7': result = 7;break; // 7 takes 7 microseconds to print.
            case 'L': result = 11;break; // L takes 11 microseconds to print.
            case 'J': result = 13;break; // J takes 13 microseconds to print.
            case '#':break;
            case '.':break;
            default: throw std::runtime_error(std::format("Unknown print time for '{}'",tile));
        }
        return result;
    }

    size_t to_print_time(char tile,size_t r,size_t c) {
        size_t result{};
        auto bt = to_base_print_time(tile);
        if (bt==0) return 0;
        result += bt;
        size_t pos_fact{1};
        pos_fact += r;
        pos_fact += 1000*c;
        result *= pos_fact;
        return result;
    }


    size_t to_print_time(Model const& model) {
        size_t result{};
        for (size_t r=0;r<model.size();++r) {
            for (size_t c=0;c<model[0].size();++c) {
                auto tile = model[r][c];
                result += to_print_time(tile,r,c);
            }
        }
        return result;
    }

    TEST_F(P1Test,test_driven_dev) {
        EXPECT_EQ(to_print_time(repaired[0]),290521);
        EXPECT_EQ(26338,to_print_time('J',25,2));
        EXPECT_EQ(to_print_time(repaired[2]),50104);
    }

    TEST_F(P1Test,solve_test_in_0) {
        auto answer = solve_for(1,model[0]);
        std::println("");
        EXPECT_EQ(answer,"290521");
    }

    TEST_F(P1Test,solve_test_in_1) {
        auto answer = solve_for(1,model[1]);
        std::println("");
        EXPECT_EQ(answer,"1853455");
    }

    TEST_F(P2Test,test_driven_dev_p2) {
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