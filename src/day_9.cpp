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

#include "in_to_string.cpp"
#include "string_to_lines.cpp"
#include "start_timer.cpp"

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
edge_candidates_t to_candidate_edges(vec_t pos,options_grid_t const& options_grid) {
    edges_t possible{};
    edges_t available{};
    auto const R = options_grid.size();
    auto const C = (options_grid.size()>0)?options_grid[0].size():0; 
    auto [r,c] = pos;

    for (auto [dr,dc] : DP) {
        auto nr = r+dr;
        auto nc = c+dc;

        if (nr<0) continue;
        if (nc<0) continue;
        if (nr>=R) continue;
        if (nc>=C) continue;

        auto our_edge = EDGE_IN_DIR[{dr,dc}];

        auto neighbor_options = options_grid[nr][nc];

        // possible or available edge?
        if (neighbor_options.size()==1) {
            // Singleton = available
            auto shape = *neighbor_options.begin();
            auto shape_edges = EDGES_OF[shape];
            if (shape_edges.contains(ADJACENT_TO[our_edge])) {
                available.insert(our_edge);
            }
        }
        else {
            // more than one option = possible
            for (auto const& shape : neighbor_options) {
                auto shape_edges = EDGES_OF[shape];
                if (shape_edges.contains(ADJACENT_TO[our_edge])) {
                    possible.insert(our_edge);
                }
            }
        }
    }
    edge_candidates_t result{possible,available};
    if (false) std::print("\nto_candidate_edges: {}",result);
    return result;
}

// constrain current shapes by edge candidates (possible and available)
shapes_t to_constrained(shapes_t const& current,edge_candidates_t const& edge_candidates) {
    shapes_t result{};
    auto const& [possible,available] = edge_candidates;

    for (auto shape : current) {
        auto const& shape_edges = EDGES_OF[shape];
        // Must connect all available (incoming connection)
        bool connects_all_available = std::ranges::includes(shape_edges,available);
        // Must fit the union of possible and available connections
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
    if (false) std::print("\nto_possible_shapes:{} -> {}",edge_candidates,result);
    return result;
} // to_constrained

shapes_t to_constrained(vec_t pos,options_grid_t const& options_grid) {
    auto [r,c] = pos;
    auto const& options = options_grid[r][c];
    return to_constrained(options,to_candidate_edges(pos,options_grid));
}

using vecs_t = std::vector<vec_t>;
vecs_t pos_with_options_count(size_t count,options_grid_t const& options_grid) {
    vecs_t result{};
    size_t R = options_grid.size();
    size_t C = (R>0)?options_grid[0].size():0;
    for (size_t r=0;r<R;++r) {
        for (size_t c=0;c<C;++c) {
            auto const& options = options_grid[r][c];
            if (options.size() == count) result.push_back(vec_t{r,c});
        }
    }
    if (false) std::print("\npos_with_options_count: {} = {}",count,result.size());
    return result;
}

bool propagate(vec_t pos,options_grid_t& options_grid) {
    if (false) std::print("\npropagate {}",pos);
    size_t R = options_grid.size();
    size_t C = (R>0)?options_grid[0].size():0;

    // constrain pos and propagate to concerned neighbors
    std::queue<vec_t> q{};
    q.push(pos);
    while (q.size() > 0) {
        // BFS (FIFO queue)
        auto at = q.front();
        q.pop();

        auto [r,c] = at;
        auto& me = options_grid[r][c];

        if (me.size()==0) continue; // Ignore blocking tile

        // Propagate the constraints to 'me'
        auto possible_shapes = to_constrained(at,options_grid);

        if (false) std::print("\n{}:{} -> {}",at,me,possible_shapes);

        if (possible_shapes.size() == 0) {
            if (true) std::print(" propagate: Detected INVALID:{}:{} -> {}",at,me,possible_shapes);
            return false; // constraints violation
        }

        // Bug?
        if (possible_shapes.size() > me.size()) throw std::runtime_error(
            std::format("propagate ERROR: options for {} got larger {}->{}",at,me.size(),possible_shapes.size())
        );

        // Notify neighbors?
        // If we 'changed' we need propagate this constraint change to our neighbors,
        // Also, the start position 'pos' is most likely set to a 'guess'
        // Thus we can NOT detect a change to pos (it is already there)
        // So make notify_neighbors be true if we are at start position
        // What about an eternal loop neighbor changed, pos examined again ...
        // I think not? 'we' actually dont change. So this limits neighbor to change due to us.
        // So any ripple effects should die out as we always constrains to smaller option set.
        bool notify_neighbors = (at == pos) or (possible_shapes.size() < me.size());

        if (not notify_neighbors) continue;

        // Constrain (propagate) in-place
        me = possible_shapes;

        // Queue concerned neighbors
        for (auto [dr,dc] : DP) {

            auto nr = r+dr;
            auto nc = c+dc;

            // On grid?
            if (nr<0) continue;
            if (nc<0) continue;
            if (nr>=R) continue;
            if (nc>=C) continue;

            vec_t neighbor_pos{nr,nc};

            auto& neighbor_options = options_grid[nr][nc];

            if (false) std::print(
                 "\nat {}:{} explore:{}:{}"
                ,at
                ,me
                ,vec_t{nr,nc}
                ,neighbor_options);

            if (neighbor_options.size() > 0) {
                q.push(neighbor_pos);
            }

        } // explore dp,dc
    } // while q
    return true;
}

bool propagate(options_grid_t& options_grid) {
    print(to_model(options_grid));
    bool result{};
    // propagate all tiles
    size_t R = options_grid.size();
    size_t C = (R>0)?options_grid[0].size():0;
    for (uint r=0;r<R;++r) {
        for (uint c=0;c<C;++c) {
            vec_t pos{r,c};
            if (not propagate(pos,options_grid)) return false;
        }
    }
    return true;
}

// Turn model to options grid (the problem solve domain)
options_grid_t to_options_grid(Model const& model) {
    options_grid_t options_grid{};
    size_t R = model.size();
    size_t C = (R>0)?model[0].size():0;
    for (size_t r=0;r<R;++r) {
        options_grid.push_back({});
        for (size_t c=0;c<C;++c) {
            char tile = model[r][c];
            shapes_t options{};
            // Options for tile?
            switch (tile) {
                case '#': break;
                case '.': options = shapes_t{SHAPES.begin(),SHAPES.end()}; break;
                default: options = shapes_t{tile}; break;
            }
            options_grid.back().push_back(options);
        }
    }
    if (false) print(to_model(options_grid));
    return options_grid;
}

options_grid_t to_propagated(Model const& broken) {
    auto options_grid = to_options_grid(broken);
    if (!propagate(options_grid)) throw std::runtime_error(
        std::format("ERROR: to_propagated failed to propagate grid")
    );
    return options_grid;
}

using path_descriptor_t = std::tuple<vecs_t,bool>;
std::optional<path_descriptor_t> to_path(vec_t at,options_grid_t const& options_grid) {

    std::deque<vec_t> q{}; // build path in both directions

    auto [r,c] = at;
    auto const& option = options_grid[r][c];

    if (option.size() != 1) return std::nullopt; // not even a start

    auto shape = *option.begin();
    auto edges = EDGES_OF[shape];

    using walker_t = std::tuple<vec_t,Edge>; // pos + exit edge

    // Helper - walks adjacent shape is possible
    auto to_next = [&options_grid](walker_t current) -> std::optional<walker_t> {
        auto [at,exit_edge] = current;
        auto [r,c] = at;
        auto [dr,dc] = DIR_OF_EDGE[exit_edge];
        auto next_entry_edge = ADJACENT_TO[exit_edge];
        auto nr = r+dr;
        auto nc = c+dc;        
        auto const& options = options_grid[nr][nc];

        if (options.size()!=1) return std::nullopt; // can't walk into undetermined

        auto shape = *options.begin();
        auto shape_edges = EDGES_OF[shape];
        auto iter = std::ranges::find(shape_edges,next_entry_edge);
        if (iter == shape_edges.end()) std::runtime_error(
            std::format(
                 "to_path::to_next ERROR - detected constraint violation (unconnected singleton at {}:{})"
                ,vec_t{nr,nc}
                ,shape)
        );
        auto next_exit_edge = (iter == shape_edges.begin())?*std::next(iter):*shape_edges.begin();
        return std::make_tuple(vec_t{nr,nc},next_exit_edge);
    }; // to_next

    walker_t lhs_walker{at,*edges.begin()};
    walker_t rhs_walker{at,*edges.rbegin()};

    q.push_back(at);
    do  {
        auto maybe_next_lhs = to_next(lhs_walker);
        auto maybe_next_rhs = to_next(rhs_walker);

        if (!maybe_next_lhs and !maybe_next_rhs) break; // exhausted

        if (maybe_next_lhs) {
            lhs_walker = *maybe_next_lhs;
            q.push_front(std::get<0>(lhs_walker));
        }
        if (maybe_next_rhs) {
            rhs_walker = *maybe_next_rhs;
            q.push_back(std::get<0>(rhs_walker));
        }
    } while ((std::get<0>(lhs_walker) != std::get<0>(rhs_walker)));

    // assemble result
    bool is_loop = (q.size() > 1) and ((q.front() == q.back())); 
    if  (is_loop) q.pop_back();
    vecs_t path{q.begin(),q.end()};
    return std::make_tuple(path,is_loop);

} // to_path


size_t loop_length(options_grid_t const& options_grid) {
    auto maybe_path = to_path({0,0},options_grid);
    if (!maybe_path) return 0;
    auto [path,is_loop] = *maybe_path;
    if (!is_loop) return 0;
    return path.size();
} // loop_length

// Recursive find_loop by searching remaining tiles to repair until fully repaired AND a single loop
using repair_t = std::tuple<vec_t,char>;
std::optional<options_grid_t> find_loop(size_t L,options_grid_t options_grid) {

    // There?
    if (loop_length(options_grid) == L) {
        return options_grid; // END!
    }

    // Helper
    using pick_t = std::optional<vec_t>;
    auto smallest_pick_above_1 = [](options_grid_t const& options_grid) -> pick_t {
        std::pair<vec_t,size_t> best{{},7};
        size_t R = options_grid.size();
        size_t C = (R>0)?options_grid[0].size():0;
        for (size_t r=0;r<R;++r) {
            for (size_t c=0;c<C;++c) {
                auto const& options = options_grid[r][c];
                if (options.size() == 2) return vec_t{r,c}; // BEST
                if (options.size() > 1) {
                    // Better?
                    if (options.size() < best.second) {
                        best.second = options.size();
                        best.first = vec_t{r,c};
                    }
                }
            }
        }
        if (best.second < 7) return best.first;
        return std::nullopt;
    };

    // Explore?
    auto maybe_pick = smallest_pick_above_1(options_grid);
    if (not maybe_pick) {
        return std::nullopt; // dead end
    }

    auto picked_pos = *maybe_pick;
    auto [r,c] = picked_pos;
    for (auto candidate : options_grid[r][c]) {
        std::print("\n{} -> {} ?",picked_pos,candidate);
        auto semi_repaired = options_grid; // Copy
        semi_repaired[r][c] = {candidate};

        repair_t repair{picked_pos,candidate};
        
        if (!propagate(picked_pos,semi_repaired)) continue;

        if (auto maybe_grid = find_loop(L,semi_repaired)) {
            std::print(" END!");
            print(to_model(*maybe_grid));
            return maybe_grid;
        }
    }
    return std::nullopt;
} // find_loop

Model to_repaired(Model const& broken) {
    Model result{};
    auto options_grid = to_propagated(broken);
    result = to_model(options_grid);
    print(result);
    return result;
} // to_repaired

const vec_t START_POS{0,0};
const Edge START_EDGE{Edge::RIGHT};
const auto END_POS = START_POS;
const auto END_EDGE = START_EDGE;

options_grid_t with_repair(vec_t at,char shape,options_grid_t options_grid) {
    auto [r,c] = at;
    options_grid[r][c] = {shape};
    propagate(at,options_grid);
    return options_grid;
}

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
        if (auto maybe_grid = find_loop(path_length,options_grid)) {
            auto repaired = to_model(*maybe_grid);
            auto result = to_print_time(repaired);
            print(repaired);
            answer = std::to_string(result);
            std::print("\nanswer:{}",result);
        }
    }

    std::print("\np{} answer:{}",part,answer);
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
        std::string caption{"P1Test_solve_test_in_0"};
        std::print("\n{}",caption);
        P1Test tf{};
        tf.setup();
        {
            auto options_grid = to_options_grid(tf.model[0]);
            if (std::print("\n\n0:");to_candidate_edges({0,0},options_grid) != edge_candidates_t{{Edge::BOTTOM,Edge::RIGHT},{}}) return false;
            if (std::print("\n\n1:");to_constrained(options_grid[0][0],to_candidate_edges({0,0},options_grid)) != shapes_t{'F'}) return false;
            if (std::print("\n\n2:");to_constrained(options_grid[0][2],to_candidate_edges({0,2},options_grid)) != shapes_t{'7'}) return false;
        }
        {
            auto expected = tf.model[0];
            expected[0][0] = 'F';
            expected[0][2] = '7';
            auto options_grid = to_options_grid(expected);
            if (std::print("\n\ntest:3?");to_constrained(options_grid[0][1],to_candidate_edges({0,1},options_grid)) != shapes_t{'-'}) return false;

        }

        if (std::print("\n\n4:");to_repaired(tf.model[0]) != tf.repaired[0]) return false;
        if (std::print("\n\n5:");solve_for(1,tf.model[0]) != "290521") return false;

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
        std::print("\nP2Test_solve_test_in");
        {
            auto answer = solve_for(2,tf.model[0]);
            if (answer != "662985") return false;
        }
        {
            auto answer = solve_for(2,tf.model[1]);
            if (answer != "2663193") return false;
        }
        return true;
    }

    // map options count to positions 
    using histogram_t = std::map<size_t,std::vector<vec_t>>;
    auto to_histogram = [](options_grid_t const& options_grid) -> histogram_t {
        size_t R = options_grid.size();
        size_t C = (R>0)?options_grid[0].size():0;
        histogram_t histogram{};
        for (uint r=0;r<R;++r) {
            auto const& row = options_grid[r];
            for (uint c=0;c<C;++c) {
                auto const& option = row[c];
                histogram[option.size()].push_back(vec_t{r,c});
            }
        }
        return histogram;
    }; // to_histogram

    bool P2Test_efficiency(Model const& model) {
        P1Test tf{};
        tf.setup();
        std::print("\nP2Test_efficiency");
        // Why does to_propagated takes so long?
        auto timer = start_timer();
        auto options_grid = to_propagated(model);
        auto elapsed = timer.since_started();

        auto base_line = to_histogram(options_grid);
        for (auto const& entry : base_line) {
            std::print("\n{}:{}",entry.first,entry.second.size());
        }
        // Investigate how interdependent the tiles are?
        std::vector<histogram_t> histograms{};
        for (auto pos : base_line[2]) {
            auto [r,c] = pos;
            auto const& options = options_grid[r][c];
            auto propagated = with_repair(pos,*options.begin(),options_grid);
            histograms.push_back(to_histogram(propagated));
        }
        auto count = [](histogram_t const& histogram,size_t size) -> int64_t {
            auto iter = histogram.find(size);
            return (iter != histogram.end())?iter->second.size():0;
        };
        std::map<size_t,std::map<int64_t,size_t>> diffs{};
        for (auto& histogram : histograms) {
            for (uint i=0;i<=6;++i) {
                auto diff = count(histogram,i) - count(base_line,i);
                if (diff!=0) ++diffs[i][diff];
            }
        }
        for (auto const& diff : diffs) {
            std::print("\n{}",diff);
        }

        std::print("\nelapsed:{}",elapsed);
        return true;
    }

    bool P2Test_propagation() {
        P1Test tf{};
        tf.setup();


        {
            // Test FAIL 

            // start
            // ...#..
            // ......
            // F...F.
            // L..7..
            // ......
            // ...#..

            // correct propagated
            // F-7#F7
            // L.....
            // F..JF.
            // L..7..
            // F.....
            // L-J#LJ            

            for (repair_t invalid_repair : std::vector<repair_t>{
                 {{3,0},'J'} // Can't make path to outside of grid
                ,{{2,1},'L'} // Can't ignore neighbor singleton
                ,{{1,3},'|'} // Can't connect to blocked tile
                ,{{0,0},'J'} // Must be correct corner
                ,{{2,0},'L'} // Can't ignore tile below 
                ,{{4,1},'|'} // Can't violate second order tile (4,0):'F' 
            }) {
                auto invalid = tf.model[0];
                auto [pos,repair] = invalid_repair;
                auto [r,c] = pos;
                invalid[r][c] = repair; 
                auto options_grid = to_options_grid(invalid);
                if (std::print("\ntest invalid repair:{}",invalid_repair);propagate(pos,options_grid)) return false;
            }
        }
        {
            // Test pass

            // correct propagated
            // F-7#F7
            // L.....
            // F..JF.
            // L..7..
            // F.....
            // L-J#LJ            
            for (repair_t valid_repair : std::vector<repair_t>{
                 {{0,0},'F'}
                ,{{1,0},'L'}
                ,{{2,3},'J'}
                ,{{4,0},'F'}
            }) {
                auto valid = tf.model[0];
                auto [pos,repair] = valid_repair;
                auto [r,c] = pos;
                valid[r][c] = repair;
                auto options_grid = to_options_grid(valid);
                if (std::print("\ntest valid repair:{}",valid_repair);not propagate(pos,options_grid)) return false;
            }            
        }

        return true;
    }

    bool P2Test_to_path() {
        P1Test tf{};
        tf.setup();
        std::print("\nP2Test_to_path");
        auto test = [&tf](uint ix,size_t expected) -> bool {
            print(tf.repaired[ix]);
            auto solved = to_options_grid(tf.repaired[ix]);
            auto maybe_path = to_path({0,0},solved);
            if (!maybe_path) return false;
            auto [path,is_loop] = *maybe_path;
            std::print("\n{} {}",is_loop,path);
            return (path.size() == expected);
        };
        
        if (not test(2,8)) return false;
        if (not test(3,34)) return false;
        if (not test(4,98)) return false;

        return true;

    } // P2Test_to_path

    bool P2Test_to_partitioned(Model const& model) {
        std::print("\nP2Test_to_partitioned");
        auto options_grid = to_propagated(model);
        print(to_model(options_grid));
        auto histogram = to_histogram(options_grid);
        for (auto const& entry : histogram) {
            std::print("\n{}:{}",entry.first,entry.second.size());
        }

        auto to_sub_paths = [](options_grid_t const& options_grid) {
            // test path sub_paths
            size_t R = options_grid.size();
            size_t C = (R>0)?options_grid[0].size():0;
            auto determined = pos_with_options_count(1,options_grid);
            std::set<vec_t> unvisited{determined.begin(),determined.end()};
            std::set<path_descriptor_t> sub_paths{};
            while (unvisited.size()>0) {
                auto picked = *unvisited.begin();
                if (auto maybe_path = to_path(picked,options_grid)) {
                    auto [path,is_loop] = *maybe_path;
                    sub_paths.insert(*maybe_path);
                    for (auto pos : path) {
                        unvisited.erase(pos);
                    }
                }
                else {
                    std::print("\nERROR: All should be consumed");
                    break;
                }
            }
            std::print("\npartitions:{}",sub_paths.size());
            return sub_paths;
        };

        auto grid_sub_paths = to_sub_paths(options_grid);
        std::print("\nmodel sub paths:{}",grid_sub_paths.size());

        using island_t = std::tuple<std::set<vec_t>,std::set<vec_t>>;
        auto to_undetermined_island = [](vec_t at,options_grid_t const& options_grid) -> island_t {
            size_t R = options_grid.size();
            size_t C = (R>0)?options_grid[0].size():0;
            std::set<vec_t> member{};
            std::set<vec_t> perimeter{}; // valid adjacent determined tile (no out-of-bounds pos included)
            std::queue<vec_t> frontier{};
            frontier.push(at);

            while (frontier.size()>0) {
                auto current = frontier.front();
                frontier.pop();
                auto [r,c] = current;
                auto const& options = options_grid[r][c];

                if (options.size() <= 1) continue; // guard against invalid start

                member.insert(current);

                for (auto [dr,dc] : DP) {
                    auto nr = r+dr;
                    auto nc = c+dc;

                    if ((nr < 0) or (nc<0) or (nr>=R) or (nc>=C)) continue; // out of bounds

                    vec_t neighbor_pos{nr,nc};
                    if (member.contains(neighbor_pos)) continue;
                    auto neighbor_options = options_grid[nr][nc];
                    if (neighbor_options.size() <= 1) {
                        // determined
                        perimeter.insert(neighbor_pos);
                        continue;
                    }
                    frontier.push(neighbor_pos);
                }
            }

            return island_t{member,perimeter};
        };

        using islands_t = std::vector<island_t>;
        islands_t islands{};
        {
            // Find islands of undetermined tiles
            std::set<vec_t> undetermineds{};
            for (uint i=2;i<=6; ++i) {
                auto undetermined = pos_with_options_count(i,options_grid);
                undetermineds.insert(undetermined.begin(),undetermined.end());
            }
            std::print("\nundetermineds:{}",undetermineds.size());
            while (undetermineds.size()>0) {
                vec_t at = *undetermineds.begin();
                auto island = to_undetermined_island(at,options_grid);
                auto const& [members,perimeter] = island;
                std::print("\nisland:{} at:{} members:{} perimeter:{}",islands.size(),at,members.size(),perimeter.size());
                islands.push_back(island);
                for (auto pos : members) {
                    undetermineds.erase(pos);
                }
            }
        }

        return true;
    }

    bool P2Test_attack_undetermined_in(Model const& model) {
        std::print("\nP2Test_attack_undetermined_in");
        auto options_grid = to_propagated(model);
        return true;
    }

    bool run_selected_tests(int part,Model const& model = Model{}) {

        if (part == 1) {
            if (not p1_parse_test_in()) return false;
            if (not P1Test_test_driven_dev()) return false;
            if (not P1Test_solve_test_in_0()) return false;
            if (not P1Test_solve_test_in_1()) return false;
        }
        if (part == 2) {
            // if (not P2Test_test_driven_dev()) return false;
            // if (not P2Test_solve_test_in()) return false;
            // if (not P2Test_efficiency(model)) return false;
            if (std::print("P2Test_propagation");not P2Test_propagation()) return false;
            // if (not P2Test_to_path()) return false;
            // if (not P2Test_to_partitioned(model)) return false;
            // if (not P2Test_attack_undetermined_in(model)) return false;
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
            else {
                std::ifstream in{argv[1]};
                auto s = in_to_string(in);
                auto model = parse(1,s);
                std::print("\np1:{}",solve_for(1,model));
            }       
        }
        if (do_p2) {
            if (do_test) {
                std::ifstream in{argv[1]};
                auto s = in_to_string(in);
                auto model = parse(2,s);
                std::print("\nTEST:{}",test::run_selected_tests(2,model));
            }
            else {
                std::ifstream in{argv[1]};
                auto s = in_to_string(in);
                auto model = parse(2,s);
                std::print("\np2:{}",solve_for(2,model));
            }

        }
    }
    catch (std::string const& s) {
        std::print("\n{}",s);
    }
    catch (std::exception const& e) {
        std::print("Exception:{}",e.what());
    }
    catch (...) {
        std::print("ERROR: General Exception caught");
    }
    std::print("\nBYE!");
    return 0;
}