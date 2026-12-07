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
#include "Vec.cpp"

class SparseStringGrid {
public:
private:
    std::map<Vec,std::string> m_grid{};
}; // SparseStringGrid

using Model = int;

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
R"(A is at 10606,13707
B is +17,-161 from A
C is -91,+60 from D
E is at 10379,13888
G is +0,-0 from H
SHOVEL is between F and C
F is at 9960,13817
D is between E and B)"
};

    TEST(p1,parse_test_in) {
        std::istringstream in{test_in[0]};
        auto model = parse(1,in);
        EXPECT_TRUE(model>0);
        std::println("");
    }

    TEST(p1,solve_test_in) {
        std::istringstream in{test_in[0]};
        auto model = parse(1,in);
        auto result = solve_for(1,model);
        EXPECT_EQ(result,"10185,13797");
        std::println("");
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
            auto model = parse(part,in);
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