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
    Graph& add_vertex(size_t v) {
        m_adjs[v];
        return *this;
    }
    Graph& add_edge(size_t lhs,size_t rhs) {
        // Unidirectional
        m_adjs[lhs].insert(rhs);
        m_adjs[rhs].insert(lhs);
        return *this;
    }
    size_t v_count() const {
        // vertex count
        return m_adjs.size();
    }
    size_t e_count() {
        auto count = std::accumulate(
            m_adjs.begin()
            ,m_adjs.end()
            ,size_t{0}
            ,[](auto acc,auto const& entry){
                acc += entry.second.size();
                return acc;
            }
        );
        return count/2; // unidirectional
    }
    AdjacencyList const& adjs() const {
        return m_adjs;
    }
    std::set<size_t> const& adj(size_t v) const {
        if (not m_adjs.contains(v)) throw std::format("graph don't contain vertex {}",v);
        return m_adjs.at(v);
    }
private:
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

struct DijkstraEntry{
    size_t v;
    size_t distance;
    std::optional<size_t> maybe_prev;
    std::string to_string() {
        return std::format(
            "v:{} distance:{} maybe_prev:{}"
            ,v
            ,distance
            ,(maybe_prev)?std::to_string(maybe_prev.value()):"nullopt"
        );
    }
    bool operator<(DijkstraEntry const& other) const {
        return this->distance < other.distance;
    }
};
using DijkstraTable = std::map<size_t,DijkstraEntry>;
DijkstraTable dijkstra(Graph const& graph,size_t start) {
    std::print("\nDIJKSTRA");
    DijkstraTable result{};
    std::set<size_t> unvisited{};
    for (auto const& adj : graph.adjs()) {
        auto v = adj.first;
        unvisited.insert(v);
        result[v] = DijkstraEntry{
             .v = v
            ,.distance = (v==start)?0:std::numeric_limits<size_t>::max()
            ,.maybe_prev = std::nullopt
        };
    }
    std::set<size_t> visited{};
    auto current = start;
    while (unvisited.size() > 0) {
        std::print("\ncurrent:{} distance:{}",current,result[current].distance);

        // Update shortest distance to neighbors given current knowledge
        auto next_best_candidate = result[current].distance + 1; // one step to neighbor
        for (auto neighbor : graph.adj(current)) {
            auto& next = result[neighbor];
            if (next_best_candidate < next.distance) {
                next.distance = next_best_candidate;
                next.maybe_prev = current;
            }
        }
        unvisited.erase(current);
        visited.insert(current);

        auto iter = std::min_element(
             unvisited.begin()
            ,unvisited.end()
            ,[&result](auto lhs,auto rhs){
                return result[lhs].distance < result[rhs].distance;
            }
        );
        current = *iter;

        // std::print("\ndijkstra PROTECTIVE BREAK");
        // break;
    }
    return result;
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