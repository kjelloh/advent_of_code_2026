#define DAY "day X"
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
#include "to_split_view.cpp"
#include "to_splits_view.cpp"

std::vector<std::string> test_in = {
R"(7-8
6-9,8
1-4,6
5-7,6,2
9-2,4
3-1
8-3)"
};

void solve_for(int part,std::istream& in) {
    size_t result{};
    auto in_str = in_to_string(in);
    std::print("\nsolve_for p{}\n{}",part,in_str);
    auto lines = string_to_lines(in_str);

    std::print("\nresult:{}",result);
}

TEST(p1,parse_test_in) {
    std::istringstream in{test_in[0]};
    auto sv = in_to_string(in);
    auto lines = string_to_lines(sv);
    for (auto line : lines) {
        auto [id_v,list_v] = to_split_view(line,'-');
        EXPECT_TRUE(id_v.size() > 0);
        EXPECT_TRUE(list_v.size() > 0);
        std::print("\n{} -> {}",id_v,list_v);
        auto lights = to_splits_view(list_v,',');
        EXPECT_TRUE(lights.size()>0);
        std::print(" {}",lights);
    }
}

TEST(p1,parse_in_6) {
    std::ifstream in{"in_6.txt"};
    auto sv = in_to_string(in);
    auto lines = string_to_lines(sv);
    for (auto line : lines) {
        auto [id_v,list_v] = to_split_view(line,'-');
        EXPECT_TRUE(id_v.size() > 0);
        EXPECT_TRUE(list_v.size() > 0);
        std::print("\n{} -> {}",id_v,list_v);
        auto lights = to_splits_view(list_v,',');
        EXPECT_TRUE(lights.size()>0);
        std::print(" {}",lights);
    }
}


int main(int argc,char* argv[]) {
    std::print("Hello from day {}",DAY);

    {
        std::println("");
        ::testing::InitGoogleTest(&argc,argv);

        int result = RUN_ALL_TESTS();        
        auto all_pass = (result == 0);
            
        std::cout << "All tests " << (all_pass ? "PASSED" : "FAILED") << std::endl;
        return all_pass; 
    }

    try {
        if (argc == 1) {
            for (auto p : test_in) {
                std::istringstream in{p};
                solve_for(1,in);
            }
        }
        else if (argc == 2) {
            // Run required test
            size_t part = std::stoi(argv[1]);
            if (part==1) for (auto p : test_in) {
                std::istringstream in{p};
                solve_for(part,in);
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