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
#include <format>

#include <gtest/gtest.h>

#include "in_to_string.cpp"
#include "string_to_lines.cpp"

using Model = std::vector<std::string>;
using vec_t = std::tuple<int64_t,int64_t>;

const std::array<vec_t,4> DP{{{0,-1},{-1,0},{0,1},{1,0}}};

enum class Edge : int {
        Unknown
    ,LEFT
    ,TOP
    ,RIGHT
    ,BOTTOM
    ,Undefined
}; // Edge

template<>
struct std::formatter<Edge> : std::formatter<string_view> {

    auto format(Edge e, auto& ctx) const {
        std::string_view name;

        switch (e)
        {
            case Edge::Unknown:   name = "Unknown"; break;
            case Edge::LEFT:      name = "LEFT"; break;
            case Edge::TOP:       name = "TOP"; break;
            case Edge::RIGHT:     name = "RIGHT"; break;
            case Edge::BOTTOM:    name = "BOTTOM"; break;
            case Edge::Undefined: name = "Undefined"; break;
            default:              name = "Invalid"; break;
        }

        return std::formatter<string_view>::format(name, ctx);
    }

};

void print(Model model) {
    for (auto const& row : model) {
        std::print("\n{}",row);
    }
    auto R = model.size();
    size_t C = R>0?model[0].size():0;
    std::print("\nR:{} x C:{}",R,C);
}

Model parse(int part,std::string_view sv) {
    Model result{};
    auto lines = string_to_lines(sv);
    std::string seed{};
    int start{};
    int length{};
    for (auto line : lines) {
        result.push_back(std::string(line));
    }
    return result;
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
    if (true) std::print("\nto_print_time:{}",result);
    return result;
}

using shapes_t = std::set<char>;
using options_grid_t = std::vector<std::vector<shapes_t>>;
void print(options_grid_t const& grid) {
    for (auto const& row : grid) {
        std::print("\n{}",row);
    }
}

const std::array<char,6> SHAPES{'J','L','7','F','|','-'};

std::map<vec_t,Edge> EDGE_IN_DIR{
        {{-1,0},Edge::TOP}
    ,{{0,1},Edge::RIGHT}
    ,{{1,0},Edge::BOTTOM}
    ,{{0,-1},Edge::LEFT}
};

std::map<Edge,vec_t> DIR_OF_EDGE{
     {Edge::TOP,{-1,0}}
    ,{Edge::RIGHT,{0,1}}
    ,{Edge::BOTTOM,{1,0}}
    ,{Edge::LEFT,{0,-1}}
};

std::map<Edge,Edge> ADJACENT_TO{
        {Edge::LEFT,Edge::RIGHT}
        ,{Edge::TOP,Edge::BOTTOM}
        ,{Edge::RIGHT,Edge::LEFT}
        ,{Edge::BOTTOM,Edge::TOP}
};

std::map<char,std::set<Edge>> EDGES_OF{
        {'-',{Edge::LEFT,Edge::RIGHT}}
    ,{'|',{Edge::TOP,Edge::BOTTOM}}
    ,{'J',{Edge::LEFT,Edge::TOP}}
    ,{'L',{Edge::TOP,Edge::RIGHT}}
    ,{'7',{Edge::LEFT,Edge::BOTTOM}}
    ,{'F',{Edge::BOTTOM,Edge::RIGHT}}
};

using edges_t = std::set<Edge>;

using edge_candidates_t = std::tuple<edges_t,edges_t>; // possible,available
edge_candidates_t to_candidate_edges(vec_t pos,Model const& model) {
    edges_t possible{};
    edges_t available{};
    auto const R = model.size();
    auto const C = (model.size()>0)?model[0].size():0; 
    auto [r,c] = pos;

    if (model[r][c] == '#') return {};

    for (auto [dr,dc] : DP) {
        auto nr = r+dr;
        auto nc = c+dc;

        if (nr<0) continue;
        if (nc<0) continue;
        if (nr>=R) continue;
        if (nc>=C) continue;
        char neighbor = model[nr][nc];

        // auto edge = EDGE_AT[{nr,nc}]; WRONG
        auto edge = EDGE_IN_DIR[{dr,dc}];
        switch (neighbor) {
            case '#': continue;
            case '.': 
                possible.insert(EDGE_IN_DIR[{dr,dc}]);
            break;
            default:
                std::print("\n{}-{} {}->{}",edge,ADJACENT_TO[edge],neighbor,EDGES_OF[neighbor]);
                if (EDGES_OF[neighbor].contains(ADJACENT_TO[edge])) {
                    available.insert(edge);
                }
            break;
            // ...
        }

    }
    edge_candidates_t result{possible,available};
    std::print("\nto_candidate_edges: {}",result);
    return result;
}

shapes_t to_possible_shapes(edge_candidates_t const& edge_candidates) {
    shapes_t result{};
    auto const& [possible,available] = edge_candidates;

    for (auto shape : SHAPES) {
        auto const& shape_edges = EDGES_OF.at(shape);
        bool connects_all_available = std::ranges::includes(shape_edges,available);
        bool fits_union = std::ranges::all_of(
                shape_edges
            ,[&possible,&available](Edge edge){
                return possible.contains(edge) or available.contains(edge);
            }
        );
        if (connects_all_available and fits_union) {
            result.insert(shape);
        }
    }
    std::print("\nto_possible_shapes:{}",result);
    return result;
}

shapes_t to_possible_shapes(vec_t pos,Model const& model) {
    auto [r,c] = pos;
    auto shape = model[r][c];
    if (shape == '#') return {};
    if (shape != '.') return {shape};
    return to_possible_shapes(to_candidate_edges({r,c},model));
}

using start_t = std::tuple<options_grid_t,std::queue<vec_t>>; // Grid of shape options
start_t to_start(Model const& model) {
    options_grid_t options_grid{};
    std::queue<vec_t> q{};
    size_t R = model.size();
    size_t C = (R>0)?model[0].size():0;
    for (size_t r=0;r<R;++r) {
        options_grid.push_back({});
        for (size_t c=0;c<C;++c) {
            if (false) {
                // Init to just what is given
                auto shape = model[r][c];
                switch (shape) {
                    case '#': 
                        options_grid.back().push_back({}); 
                        break;
                    case '.':
                        options_grid.back().push_back(shapes_t{SHAPES.begin(),SHAPES.end()}); 
                        break;
                    default:
                        options_grid.back().push_back({shape});
                        q.push({r,c});
                        break;

                }
            }
            else {
                // initiate to more initially reduced
                auto candidates = to_possible_shapes(vec_t{r,c},model);
                options_grid.back().push_back(candidates);
                if (candidates.size()==1) q.push({r,c});
            }
        }
    }
    print(options_grid);
    std::print("\n{}",q);
    return {options_grid,q};
}


options_grid_t to_propagated(Model const& broken) {
    size_t R = broken.size();
    size_t C = (R>0)?broken[0].size():0;
    auto [options_grid,q] = to_start(broken);
    while (q.size() > 0) {
        // BFS (FIFO queue)
        auto current = q.front();
        q.pop();
        auto [r,c] = current;
        auto me = options_grid[r][c];
        // Explore
        for (auto [dr,dc] : DP) {
            auto nr = r+dr;
            auto nc = c+dc;

            if (nr<0) continue;
            if (nc<0) continue;
            if (nr>=R) continue;
            if (nc>=C) continue;

            auto explored_edge = EDGE_IN_DIR[{dr,dc}];
            auto& neighbor_options = options_grid[nr][nc];

            if (not (neighbor_options.size()>1)) continue; // empty or singleton already max reduced

            std::print(
                    "\n{}:{} explore:{}:{} {}"
                ,current
                ,me
                ,explored_edge
                ,vec_t{nr,nc}
                ,neighbor_options);

            // Try to use 'us' to reduce candidate options
            // 1) If current singleton needs a connection form neighbor I can reduce to shapes that does connect
            // 2) If current singleton offer no edge to neighbor I can reduce to shapes that does NOT connect
            auto neighbor_edge = ADJACENT_TO[explored_edge];
            bool we_offer_connection = EDGES_OF[*me.begin()].contains(explored_edge);
            auto erased_count = std::erase_if(
                    neighbor_options
                ,[we_offer_connection,neighbor_edge](auto shape){
                    bool candidate_offer_connection = EDGES_OF[shape].contains(neighbor_edge);
                    bool does_not_comply = we_offer_connection xor candidate_offer_connection;
                    return does_not_comply;
            });
            if (erased_count>0) std::print(" -> reduced:{}",neighbor_options);
            if (erased_count>0 and neighbor_options.size()==1) {
                q.push({nr,nc});
            }
        } // explore dp,dc
    } // while q
    return options_grid;
}

Model to_model(options_grid_t const& options_grid) {
    Model result{};
    for (auto const& row : options_grid) {
        result.push_back({});
        for (auto const& options : row) {
            if (options.size() == 0) result.back().push_back('#');
            else if (options.size()==1) result.back().push_back(*options.begin());
            else result.back().push_back('.');
        }
    }
    return result;
}

Model to_repaired(Model const& broken) {
    Model result{};
    std::print("\nto_repaired");
    auto options_grid = to_propagated(broken);
    result = to_model(options_grid);
    print(result);
    return result;
} // to_repaired

const vec_t START_POS{0,0};
const Edge START_EDGE{Edge::RIGHT};
const auto END_POS = START_POS;
const auto END_EDGE = START_EDGE;

using seen_t = std::set<vec_t>; // avoid crossing our path
using state_t = std::tuple<vec_t,Edge>; // pos and entry edge
bool find_path(size_t remaining,state_t state,seen_t& seen,options_grid_t& options_grid) {

    auto [pos,entry_edge] = state;

    // There?
    if (remaining == 0) {
            return (pos == END_POS and entry_edge == END_EDGE);
    }

    if (seen.contains(pos)) return false;
    seen.insert(pos);

    auto [r,c] = pos;

    // Explore
    auto& candidates = options_grid[r][c]; // mutable ref
    for (auto candidate : candidates) {
        std::print("\n{} {}:{} {} -> {}",remaining,pos,entry_edge,candidates,candidate);

        auto candidate_edges = EDGES_OF[candidate];
        auto iter = std::ranges::find(
                candidate_edges
            ,entry_edge
        );
        if (iter != candidate_edges.end()) {
            // possible (candidate contains entry_edge)
            Edge exit_edge = (iter == candidate_edges.begin())?*std::next(iter):*candidate_edges.begin();
            std::print(" {}->{}",*iter,exit_edge);
            auto [dr,dc] = DIR_OF_EDGE[exit_edge];
            vec_t next_pos{r+dr,c+dc};
            Edge next_entry_edge = ADJACENT_TO[exit_edge];
            state_t next{next_pos,next_entry_edge};
            std::print(" possible {}:{}",next_pos,next_entry_edge);
            if (find_path(remaining-1,next,seen,options_grid)) {
                // Repair with this candidate
                if (candidates.size()>1) {
                    std::print("\nrepair:{}:{}",pos,candidate);
                    candidates = {candidate};
                }
                return true;
            }
        }            
    } // explore candidates

    seen.erase(pos); // back track (allow another try)
    return false;
} // find_path

std::string solve_for(int part,Model broken) {
    std::string answer{"??,??"};
    std::print("\nsolve_for: {} x {}",broken.size(),broken[0].size());

    if (part==1) {
        auto repaired = to_repaired(broken);
        auto result = to_print_time(repaired);
        answer = std::to_string(result);
    }
    else {
        // part 2
        auto options_grid = to_propagated(broken);
        size_t R = options_grid.size();
        size_t C = (R>0)?options_grid[0].size():0;
        // Find first singleton and shape count (path length)
        size_t path_length{}; 
        for (uint r=0;r<R;++r) {
            auto const& row = options_grid[r];
            for (uint c=0;c<C;++c) {
                auto const& option = row[c];
                if (option.size() > 0) ++ path_length;
            }
        }
        state_t start_state{START_POS,START_EDGE};
        std::print("\nFIND: {}:{}",path_length,start_state);
        print(options_grid);
        seen_t seen{};
        if (find_path(path_length,start_state,seen,options_grid)) {
            auto repaired = to_model(options_grid);
            print(repaired);
            auto result = to_print_time(repaired);
            answer = std::to_string(result);
        }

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
,R"(F-7#F7
L7|FJ|
FJLJFJ
L7F7L7
FJ|L7|
L-J#LJ)"
,R"(F7F-7F7F-7
|||FJ||L7|
||||FJL-J|
|LJLJF---J
L--7#L---7
F--JF-7F7|
|F7#L7||||
|||F7|LJLJ
|||||L---7
LJLJL----J)"
};


    class P1Test  {
    public:

        std::vector<Model> model{};
        std::vector<Model> repaired{};

        void setup() {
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
            for (auto const& m : model) {
                std::print("\n\nsetup:");
                print(m);
            }
        }
    };

    using P2Test = P1Test;

    bool p1_parse_test_in() {
        std::istringstream in{test_in[0]};
        auto s = in_to_string(in);
        auto model = parse(1, s);
        print(model);
        return (model.size() > 0);
    }

    bool P1Test_test_driven_dev() {
        P1Test tf{};
        tf.setup();
        if (to_print_time(tf.repaired[0]) != 290521) return false;
        if (to_print_time('J',25,2) != 26338) return false;
        if (to_print_time(tf.repaired[2]) != 50104) return false;
        return true;
    }

    bool P1Test_solve_test_in_0() {
        P1Test tf{};
        tf.setup();
        if (std::print("\n\ntest:");to_candidate_edges({0,0},tf.model[0]) != edge_candidates_t{{Edge::BOTTOM,Edge::RIGHT},{}}) return false;
        if (std::print("\n\ntest:");to_possible_shapes(to_candidate_edges({0,0},tf.model[0])) != shapes_t{'F'}) return false;
        if (std::print("\n\ntest:");to_possible_shapes(to_candidate_edges({0,2},tf.model[0])) != shapes_t{'7'}) return false;

        auto expected = tf.model[0];
        expected[0][0] = 'F';
        expected[0][2] = '7';
        if (std::print("\n\ntest:intermediate?");to_possible_shapes(to_candidate_edges({0,1},expected)) != shapes_t{'-'}) return false;

        if (std::print("\n\ntest:");to_repaired(tf.model[0]) != tf.repaired[0]) return false;
        if (std::print("\n\ntest:");solve_for(1,tf.model[0]) != "290521") return false;
        return true;
    }

    bool P1Test_solve_test_in_1() {
        P1Test tf{};
        tf.setup();
        std::println("");
        if (solve_for(1,tf.model[1]) != "1853455") return false;
        return true;
    }

    bool P2Test_test_driven_dev() {
        std::print("\nP2Test_test_driven_dev");
        P1Test tf{};
        tf.setup();
        // What options are left for example?
        auto options_grid = to_propagated(tf.model[0]);
        print(to_model(options_grid));
        print(options_grid);
        return true;
    }

    bool P2Test_solve_test_in() {
        P1Test tf{};
        tf.setup();
        auto options_grid = to_propagated(tf.model[0]);
        size_t R = options_grid.size();
        size_t C = (R>0)?options_grid[0].size():0;
        // Find first singleton and shape count (path length)
        size_t path_length{}; 
        for (uint r=0;r<R;++r) {
            auto const& row = options_grid[r];
            for (uint c=0;c<C;++c) {
                auto const& option = row[c];
                if (option.size() > 0) ++ path_length;
            }
        }
        state_t start_state{START_POS,START_EDGE};
        std::print("\nFIND: {}:{}",path_length,start_state);
        print(options_grid);
        seen_t seen{};
        if (find_path(path_length,start_state,seen,options_grid)) {
            auto repaired = to_model(options_grid);
            print(repaired);
            return (repaired == tf.repaired[3]);
        }
        return false;
    }

    bool run_selected_tests(int part) {

        if (part == 1) {
            // if (not p1_parse_test_in()) return false;
            // if (not P1Test_test_driven_dev()) return false;
            // if (not P1Test_solve_test_in_0()) return false;
            if (not P1Test_solve_test_in_1()) return false;
        }
        if (part == 2) {
            // if (not P2Test_test_driven_dev()) return false;
            if (not P2Test_solve_test_in()) return false;

        }
        return true;      
    }

}

int main(int argc,char* argv[]) {
    std::print("\n-------------------------------");
    std::print("\nHello from day {}",DAY);
    std::print("\n-------------------------------");
    std::print("\n\n");
    try {
        bool do_test{true};
        bool do_p1{false};
        bool do_p2{true};
        if (do_p1) {
            if (do_test) {
                std::print("\nTEST:{}",test::run_selected_tests(1));
            }            
            std::ifstream in{argv[1]};
            auto s = in_to_string(in);
            auto model = parse(1,s);
            std::print("\np1:{}",solve_for(1,model));
        }
        if (do_p2) {
            if (do_test) {
                std::print("\nTEST:{}",test::run_selected_tests(2));
            }
            std::ifstream in{argv[1]};
            auto s = in_to_string(in);
            auto model = parse(2,s);
            std::print("\np2:{}",solve_for(2,model));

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