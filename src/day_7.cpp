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
#include "make_graph.cpp"

enum class Relation {
     Undefined
    ,From
    ,Between
    ,Unknown
};

struct RelationWeight {
    Relation relation;
    Vec diff{}; // diff for relation from
    auto operator<=>(RelationWeight const&) const = default;
    std::string to_string() const {
        std::string result{"?RelationWeight?"};
        switch (relation) {
            case Relation::From: 
                result = std::format("{} From",diff.to_string()); 
            break;
            case Relation::Between: 
                result = std::format("Between");
            break;
            default: break;
        }
        return result;
    }
}; // Relation

using Edge = std::pair<size_t,size_t>;
class ShovelGraph {
public:
    ShovelGraph& add_vertex(std::string const& sv,std::optional<Vec> maybe_p) {
        {
            // DEBUG Can I trigger on lhs 'HKKD'  and rhs 'HWQR'
            if (sv == "HWQR") std::print("\nadd_vertex{}",sv);
        }
        auto int_v = this->to_int_v(sv,maybe_p);
        return *this;
    }
    ShovelGraph& add_edge(std::string const& lhs,std::string const& rhs,RelationWeight rw) {
        {
            // DEBUG Can I trigger on lhs 'HKKD'  and rhs 'HWQR'
            if (rhs == "HWQR") std::print("\n add_edge {} {}",lhs,rhs);
        }

        auto int_lhs = this->to_int_v(lhs,std::nullopt);
        auto int_rhs = this->to_int_v(rhs,std::nullopt);
        m_graph.add_edge(int_lhs,int_rhs);
        m_e2w[Edge{int_lhs,int_rhs}] = rw;
        return *this;
    }

    size_t v_count() const {return m_graph.v_count();}
    size_t e_count() const {return m_graph.e_count();}
    
    std::string to_string() const {
        std::string result{};
        for (auto const& adj : m_graph.adjs()) {
            auto int_lhs = adj.first;
            auto maybe_p = m_v2p.at(int_lhs);
            auto lhs = m_v2s[int_lhs];
            result += std::format(
                "\n{} at {}"
                ,lhs
                ,maybe_p?maybe_p.value().to_string():"??"
            );

            for (auto const& int_rhs : adj.second) {
                Edge edge{int_lhs,int_rhs};
                auto relation = m_e2w.at(edge);
                auto rhs = m_v2s[int_rhs];
                result += std::format(
                    "\n\t{} {}"
                    ,relation.to_string()
                    ,rhs
                );
            }
        }
        result += std::format("\nV:{} E:{}",m_graph.v_count(),m_graph.e_count());
        return result;
    }

private:
    size_t to_int_v(std::string const& sv,std::optional<Vec> maybe_p) {
        size_t result{};
        auto iter = std::ranges::find(
             m_v2s
            ,sv
        );
        if (iter == m_v2s.end()) {
            size_t int_v = m_v2s.size();
            m_v2s.push_back(sv);
            m_graph.add_vertex(int_v);
            m_v2p[int_v] = maybe_p;
            result = int_v;
        }
        else {
            result = std::distance(m_v2s.begin(),iter);
        }
        return result;
    }
    std::vector<std::string> m_v2s{};
    std::map<Edge,RelationWeight> m_e2w{};
    std::map<size_t,std::optional<Vec>> m_v2p{};
    Graph m_graph{MakeDirected::True};
}; // ShovelGraph

using Model = ShovelGraph;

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
            result.add_vertex(std::string(lhs),at);
        }
        else if (line.contains("from")) {
            auto lhs = tokens[0];
            auto vec = tokens[2];
            auto rhs = tokens[4];
            auto [sx,sy] = to_split_view(vec,',');
            Vec diff{std::stoi(std::string(sx)),std::stoi(std::string(sy))};
            std::print(" -> FROM: {} {} {}",lhs,diff.to_string(),rhs);
            result.add_edge(
                 std::string(lhs)
                ,std::string(rhs)
                ,RelationWeight{
                     .relation = Relation::From
                    ,.diff = diff
                }
            );
        }
        else if (line.contains("between")) {
            auto lhs = tokens[0];
            auto rhs1 = tokens[3];
            auto rhs2 = tokens[5];
            std::print(" -> BETWEEN:{} {} {}",lhs,rhs1,rhs2);
            result.add_edge(
                 std::string(lhs)
                ,std::string(rhs1)
                ,RelationWeight{
                     .relation = Relation::Between
                }
            );
            result.add_edge(
                 std::string(lhs)
                ,std::string(rhs2)
                ,RelationWeight{
                     .relation = Relation::Between
                }
            );
        }
        else {
            throw std::format("Failed to parse '{}'",line);
        }
    }

    std::print("\nmodel:{}",result.to_string());

    return result;
}

std::string solve_for(int part,Model model) {
    std::string answer{"??,??"};
    std::print("\n{}",model.to_string());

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
        EXPECT_TRUE(model.v_count()>0);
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