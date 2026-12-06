#define DAY "day 6"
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


class Graph {
public:
    using AdjacencyList = std::map<size_t,std::set<size_t>>;
    std::string to_string() {
        std::string result{};
        for (auto const& adj : m_adjs) {
            result += std::format("\n{}",adj);
        }
        return result;
    }
    Graph& add_edge(size_t lhs,size_t rhs) {
        m_adjs[lhs].insert(rhs);
        m_vs.insert(lhs);
        m_vs.insert(rhs);
        return *this;
    }
    size_t v_count() {
        return m_vs.size();
    }
    size_t e_count() {
        return std::accumulate(
            m_adjs.begin()
            ,m_adjs.end()
            ,size_t{0}
            ,[](auto acc,auto const& entry){
                acc += entry.second.size();
                return acc;
            }
        );
    }
private:
    std::set<size_t> m_vs{};
    AdjacencyList m_adjs{};
}; // Graph
size_t to_int_vertex(std::string_view v) {
    return static_cast<size_t>(std::stoi(std::string(v)));
}
std::vector<size_t> to_int_verteces(std::vector<std::string_view> vs) {
    std::vector<size_t> result{};
    for (auto v : vs) result.push_back(to_int_vertex(v));
    return result;
}
Graph make_graph() {
    return Graph{};
}

using Model = Graph;

Model parse(int part,std::istream& in) {
    Model result{};
    auto sv = in_to_string(in);
    auto lines = string_to_lines(sv);
    for (auto line : lines) {
        auto [id_v,list_v] = to_split_view(line,'-');
        std::print("\n{} -> {}",id_v,list_v);
        auto lights = to_splits_view(list_v,',');
        std::print(" {}",lights);
        auto v = to_int_vertex(id_v);
        auto vs = to_int_verteces(lights);
        for (auto vx : vs) {
            result.add_edge(v,vx);
            result.add_edge(vx,v);
        }
    }

    std::print("\nmodel:{}",result.to_string());

    return result;
}

size_t solve_for(int part,std::istream& in) {
    size_t result{};
    auto model = parse(part,in);

    std::print("\nresult:{}",result);
    return result;
}

namespace test {
std::vector<std::string> test_in = {
R"(7-8
6-9,8
1-4,6
5-7,6,2
9-2,4
3-1
8-3)"
};

    TEST(p1,parse_test_in) {
        std::istringstream in{test_in[0]};
        auto model = parse(1,in);
    }

    TEST(p1,solve_test) {
        std::istringstream in{test_in[0]};
        auto result = solve_for(1,in);
        EXPECT_EQ(result,6);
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
            solve_for(part,in);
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