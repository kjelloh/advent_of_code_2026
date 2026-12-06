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
#include "make_graph.cpp"
#include "dijkstra.cpp"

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
    std::print("\n{}",model.to_string());

    auto gross_distance = [](DijkstraTable const& sp){
        size_t acc = std::accumulate(
             sp.begin()
            ,sp.end()
            ,size_t{0}
            ,[](auto acc,auto const& entry){
                acc += entry.second.distance;
                return acc;
            }
        );
        return acc;
    };

    std::map<size_t,DijkstraTable> sps{};
    size_t min_gross_distance = std::numeric_limits<size_t>::max();
    size_t middle_candidate{0};
    for (auto const& adj : model.adjs()) {
        auto v = adj.first;
        auto sp = dijkstra(model,v);
        auto gross = gross_distance(sp);
        std::print("\nv:{} gross:{}",v,gross);
        if (gross < min_gross_distance) {
            min_gross_distance = gross;
            middle_candidate = v;
        }
        sps[v] = sp;
    }
    result = middle_candidate;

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
        EXPECT_EQ(model.v_count(),9);
        std::println("");
    }

    TEST(p1,dijkstra_test) {
        std::istringstream in{test_in[0]};
        auto graph = parse(1,in);
        auto sp = dijkstra(graph,6);
        std::println("");
        EXPECT_EQ(graph.v_count(),sp.size());
        EXPECT_TRUE(std::all_of(
             sp.begin()
            ,sp.end()
            ,[](auto const& entry){
                return entry.second.distance < std::numeric_limits<size_t>::max();
            }
        ));
    }

    TEST(p1,solve_test) {
        std::istringstream in{test_in[0]};
        auto result = solve_for(1,in);
        std::println("");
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