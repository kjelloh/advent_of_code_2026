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

using Vec = std::pair<int,int>;
Vec make_vec(std::string_view sx,std::string_view sy) {
    return Vec{std::stoi(std::string(sx)),std::stoi(std::string(sy))};
}

enum Knowledge : int {
     Undefined
    ,At 
    ,From
    ,Between
    ,Unknown
};

using Instruction = std::tuple<
     std::string_view // id
    ,std::string // Knowledge at,from,between
    ,Vec // at or diff
    ,std::string_view // id 1
    ,std::string_view // id 2
>;

using Model = std::vector<Instruction>;

Model parse(int part,std::string_view sv) {
    std::print("\n<PARSE>");
    Model result{};
    auto lines = string_to_lines(sv);
    for (auto line : lines) {
        std::print("\nline:{}",line);
        auto tokens = to_splits_view(line,' ');
        std::print(" -> tokens:{}",tokens);
        if (line.contains("is at")) {
            auto lhs = tokens[0];
            auto pos = tokens[3];
            auto [sx,sy] = to_split_view(pos,',');
            auto at = make_vec(sx,sy);
            Instruction instr {
                 lhs // std::string_view // id
                ,"at" // ,Knowledge
                ,at // ,Vec // at or diff
                ,"" // ,std::string_view // id 1
                ,"" // ,std::string_view // id 2
            };
            std::print("\n\tat {}",instr);
            result.push_back(instr);
        }
        else if (line.contains("from")) {
            auto lhs = tokens[0];
            auto vec = tokens[2];
            auto rhs = tokens[4];
            auto [sx,sy] = to_split_view(vec,',');
            auto diff = make_vec(sx,sy);
            Instruction instr {
                 lhs // std::string_view // id
                ,"from" // ,Knowledge
                ,diff // ,Vec // at or diff
                ,rhs // ,std::string_view // id 1
                ,"" // ,std::string_view // id 2

            };
            std::print("\n\tfrom {}",instr);
            result.push_back(instr);
        }
        else if (line.contains("between")) {
            auto lhs = tokens[0];
            auto rhs1 = tokens[3];
            auto rhs2 = tokens[5];
            Instruction instr {
                 lhs // std::string_view // id
                ,"between" // ,Knowledge
                ,Vec{} // ,Vec // at or diff
                ,rhs1 // ,std::string_view // id 1
                ,rhs2 // ,std::string_view // id 2
            };
            std::print("\n\tbetween {}",instr);
            result.push_back(instr);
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

    class P1Test : public ::testing::Test {
    protected:
        decltype(parse(1, std::string_view{})) model;

        void SetUp() override {
            std::istringstream in{test_in[0]};
            static auto s = in_to_string(in);
            model = parse(1, s);
        }
    };

    TEST(p1,parse_test_in) {
        std::istringstream in{test_in[0]};
        auto sv = in_to_string(in);
        auto model = parse(1,sv);
        std::println("");
        EXPECT_TRUE(model.size()>0);
    }

    TEST_F(P1Test,example_locate_shovel) {
        std::deque<Instruction> q{};
        auto iter = std::ranges::find_if(
            model
            ,[](auto instr){
                auto [id,knowledge,vec,id2,id3] = instr;
                std::print("\n\tsearch:{}",instr);
                return id == "SHOVEL";
            }
        );
        q.push_back(*iter);
        while (q.size() > 0) {
            Instruction current = q.back();
            q.pop_back();
            auto [id,knows,vec,id2,id3] = current;

            std::print("\ncurrent:{}",current);

            if (knows == "between") {
                // SHOVEL is between F and C. F is at 9960,13817, but C is unknown.

                throw std::runtime_error("TODO: Implement the bfs to locate SHOVEL");
            }

            // C is -91,+60 from D, but the location of D is unknown.
            // D is between E (at 10379,13888) and B (unknown).
            // B is +17,-161 from A (which is at 10606,13707). So, B must be at 10623,13546.
            // Now that B and E are known, D must be exactly halfway between them at 10501,13717.
            // That means C must be at 10410,13777 (-91,+60 from D).
            // Since SHOVEL is exactly halfway between F (9960,13817) and C, SHOVEL must be at 10185,13797.
        }
    }

    TEST(p1,solve_test_in) {
        std::istringstream in{test_in[0]};
        auto sv = in_to_string(in);
        auto model = parse(1,sv);
        auto result = solve_for(1,model);
        std::println("");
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