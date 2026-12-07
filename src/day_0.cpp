#define DAY "7"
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
#include "to_split_view.cpp"

using Model = std::vector<std::tuple<int>>;

Model parse(int part,std::string_view sv) {
    std::print("\n<PARSE>");
    Model result{};
    auto lines = string_to_lines(sv);
    for (auto line : lines) {
        std::print("\nline:{}",line);
    }

    std::print("\nmodel:{}",result);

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
R"()"
};

    TEST(p1,parse_test_in) {
        std::istringstream in{test_in[0]};
        auto sv = in_to_string(in);
        auto model = parse(1,sv);
        std::println("");
        EXPECT_TRUE(model.size()>0);
    }

    TEST(p1,solve_test_in) {
        std::istringstream in{test_in[0]};
        auto sv = in_to_string(in);
        auto model = parse(1,sv);
        auto result = solve_for(1,model);
        std::println("");
        EXPECT_EQ(result,"");
    }

}

int main(int argc,char* argv[]) {
    std::print("Hello from day {}",DAY);
    std::println("");

    try {

        if (argc == 1) {
            ::testing::InitGoogleTest(&argc,argv);

            int result = RUN_ALL_TESTS();        
            auto all_pass = (result == 0);
                
            std::cout << "All tests " << (all_pass ? "PASSED" : "FAILED") << std::endl;
            return all_pass; 
        }
        else if (argc == 2) {
            // Run required test suite
            size_t part = std::stoi(argv[1]);
            std::string filter_arg{std::format("--gtest_filter=p{}.*",part)};
            std::print("\n{}",filter_arg);
            char* google_argv[] = {
                 argv[0]
                ,filter_arg.data()
            };
            int google_argc = 2;
            ::testing::InitGoogleTest(&google_argc,google_argv);

            int result = RUN_ALL_TESTS();        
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