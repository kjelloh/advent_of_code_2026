#include <print>
#include <fstream>
#include <map>
#include <vector>
#include <tuple>
#include <sstream>
#include <queue>
#include <set>
#include <variant>

#include "in_to_string.cpp"
#include "string_to_lines.cpp"
#include "to_sections_view.cpp"
#include "to_split_view.cpp"

using row_t = std::string_view;
using grid_t = std::vector<row_t>;
using rooms_t = std::map<char,std::tuple<grid_t,grid_t>>;

namespace test {
    const char* expected  = R"(##.####.####.####.####.##
###.##..####..###..####.#
..#....#....#....#....#..
#.#####..##..###..###.###
##.####.####.####.####.##
##.####.####.####.####.##
#..#####.##..#####.###..#
..#....#....#....#....#..
##..##.#####..##.####..##
##.####.####.####.####.##
##.####.####.####.####.##
##..###..###..##..####..#
..#....#....#....#....#..
#...##...##..####..##...#
##.####.####.####.####.##
##.####.####.####.####.##
##..###..###..##..#####.#
..#....#....#....#....#..
#..###..###..####..##.###
##.####.####.####.####.##
##.####.####.####.####.##
###.####.###..####.###..#
..#....#....#....#....#..
#.####.####..###.####..##
##.####.####.####.####.##)";

    using expanded_row_t = std::vector<grid_t>;
    using expanded_grid_t = std::vector<expanded_row_t>;

    // Recursive expand
    expanded_grid_t to_rexpanded(rooms_t const& rooms) {

        expanded_grid_t expanded{};

        for (auto const& row : std::get<0>(rooms.at('T'))) {
            expanded.push_back(expanded_row_t{});
            for (char c : row) {
                auto [recursive,mundane] = rooms.at(c);
                expanded.back().push_back(recursive);
            }

        }

        return expanded;
    }


    char const* rmexpected = R"(##.####.####.####.####.####.####.####.####.####.####.####.####.####.## -->
###.##..###..###..#####.####.##..###..#####.####.###..####.###..###..#
..#....#....#....#....#....#....#....#....#....#....#....#....#....#..
#.#####..###..###..##.####.#####..###..##.####.####..###.####..###..##
##.####.####.####.####.####.####.####.####.####.####.####.####.####.##   M
##.####.####.####.####.####.####.####.####.####.####.####.####.####.##   o
##..###..###..####.###..##..###..###..####..##..#####.###..##..####..#   r
..#....#....#....#....#....#....#....#....#....#....#....#....#....#..   e
#..###..###..###.####..####..###..###..##..####..##.####..####..##..##
##.####.####.####.####.####.####.####.####.####.####.####.####.####.##   m
##.####.####.####.####.####.####.####.####.####.####.####.####.####.##   a
##..##..####..###..###..##..###..###..####..##..####..####.###..####.#   p
..#....#....#....#....#....#....#....#....#....#....#....#....#....#..
#..####..##..###..###..####..###..###..##..####..##..###.####..###.###   t
##.####.####.####.####.####.####.####.####.####.####.####.####.####.##   h
##.####.####.####.####.####.####.####.####.####.####.####.####.####.##   i
##..####.###..##..#####.####.###..##..###..###..####..###..##..###..##   s
..#....#....#....#....#....#....#....#....#....#....#....#....#....#..
#..###.####..####..##.####.####..####..###..###..##..###..####..###..#   w
##.####.####.####.####.####.####.####.####.####.####.####.####.####.##   a
##.####.####.####.####.####.####.####.####.####.####.####.####.####.##   y
###.###..###..####.###..##..#####.##..###..#####.####.###..###..##..##   !
..#....#....#....#....#....#....#....#....#....#....#....#....#....#..
#.####..###..###.####..####..##.#####..###..##.####.####..###..####..#
##.####.####.####.####.####.####.####.####.####.####.####.####.####.##
##.####.####.####.####.####.####.####.####.####.####.####.####.####.## -->
                                                                      
|                                                                    |
V                         More map this way!                         V)";

    bool test_3(rooms_t const& rooms) {

        std::istringstream in{rmexpected};
        auto s = in_to_string(in);
        auto expected = string_to_lines(s);

        auto workshop = rooms.at('T');

        auto const& [T_recursive,T_mundane] = workshop;

        // All rooms the same size
        size_t R = T_recursive.size();
        size_t C = T_recursive[0].size();

        // Recursive type
        size_t N=R;
        using id_t = char;
        struct r_grid_t; // forward for recursive cell variant
        using r_cell_t = std::variant<id_t,std::shared_ptr<r_grid_t>>;
        struct r_grid_t {
            using row_t = std::vector<r_cell_t>;
            std::vector<row_t> grid{};
        }; // r_grid_t

        auto to_r_grid = [](grid_t const& grid) -> std::shared_ptr<r_grid_t> {
            auto result = std::make_shared<r_grid_t>();
            for (auto row : grid) {
                result->grid.push_back(r_grid_t::row_t{});
                for (auto id : row) {
                    result->grid.back().push_back(id);
                }
            }
            return result;
        };

        auto start = to_r_grid(T_recursive);
        std::print("\n{} x {}",start->grid.size(),start->grid[0].size());

        // recurse
        r_grid_t recursed{};
        for (auto const& r_row : start->grid) {
            recursed.grid.push_back(r_grid_t::row_t{});
            for (auto const& r_cell : r_row) {
                if (std::holds_alternative<id_t>(r_cell)) {
                    auto id = std::get<id_t>(r_cell);
                    auto const& [recursive,mundane] = rooms.at(id);
                    auto r_grid = to_r_grid(recursive);
                    recursed.grid.back().push_back(r_grid);
                }
                else {
                    throw std::runtime_error(std::format("Error: Expected only id_t in variant"));
                }
            }
        }

        // mundane
        r_grid_t mundane{};
        for (auto const& r_row : recursed.grid) {
            mundane.grid.push_back(r_grid_t::row_t{}); // init new empty row
            for (auto const& r_cell : r_row) {
                if (std::holds_alternative<std::shared_ptr<r_grid_t>>(r_cell)) {
                    // No. This is not the way to go for this puzzle.
                }
                else {
                    throw std::runtime_error(std::format("Error: Expected only std::shared_ptr<r_grid_t> in variant"));
                }
                
            }

        }


        bool matched{false};


        return (matched);

    }

    const char* rexpected = R"(9222992299t9tt9t9tt992229
ttt9t222t29t2tt9t2ttttt9t
t2ttt222t2t9t9tt9t9tt2ttt
t9t299t222tt22ttt22tt9t29
9tt9t292299tt299tt299tt9t
92299922299229992229t9tt9
222t2ttt9t222t2ttt9t9t2tt
222t2t2ttt222t2t2tttt9t9t
9t222t9t299t222t9t29tt22t
292299tt9t292299tt9t9tt29
92tt992tt9t9tt99229992tt9
2929t2929t9t2tt222t22929t
TTt2TTTt2Tt9t9t222t2TTt2T
ttt29ttt29tt22t9t222ttt29
99t9t99t9t9tt292922999t9t
t9tt9t9tt9t9tt99229992229
9t2tt9t2tt9t2tt222t2ttt9t
t9t9tt9t9tt9t9t222t2t2ttt
tt22ttt22ttt22t9t222t9t29
9tt299tt299tt29292299tt9t
9222992229t9tt992229t9tt9
ttt9tttt9t9t2ttttt9t9t2tt
t2tttt2tttt9t9tt2tttt9t9t
t9t29t9t29tt22tt9t29tt22t
9tt9t9tt9t9tt299tt9t9tt29)";

    bool test_2(rooms_t const& rooms) {

        std::istringstream in{rexpected};
        auto s = in_to_string(in);
        auto expected = string_to_lines(s);

        auto workshop = rooms.at('T');
        auto const& [T_recursive,T_mundane] = workshop;

        // All rooms the same size
        size_t R = T_recursive.size();
        size_t C = T_recursive[0].size();

        auto expanded = to_rexpanded(rooms);

        size_t ER = expanded.size();
        size_t EC = expanded[0].size();

        std::print("\nexpanded:{}x{}",ER,EC);

        bool matched = (expanded.size()*R == expected.size()) and (expanded[0].size()*C == expected[0].size());

        for (size_t er=0;er<expected.size();++er) {
            for (size_t ec=0;ec<expected[0].size();++ec) {
                auto ch = expected[er][ec];

                // map to expanded room index
                size_t room_r = er / R;
                size_t room_c = ec / C;
 
                // map to expanded grid (fold back to source room)
                size_t r = er % R;
                size_t c = ec % C;

                char x_ch = expanded[room_r][room_c][r][c];
                // std::print("\n({},{})='{}' -> ({}:{},{}:{})='{}",er,ec,ch,room_r,r,room_c,c,x_ch);
                matched = matched and (ch == x_ch);

                if (not matched) break;

            }
        }

        return (matched);


    }

    bool test_1() {
        bool result;

        std::istringstream in{expected};
        auto s = in_to_string(in);
        auto grid = string_to_lines(s);

        size_t R = grid.size();
        size_t C = grid[0].size();

        using vec_t = std::tuple<int64_t,int64_t>;
        std::vector<vec_t> entries{};
        for (size_t r=0;r<R;++r) {
            if (grid[r][0] == '.') entries.push_back(vec_t{r,0});
        }
        std::print("\n{}",entries);
        size_t best{std::numeric_limits<size_t>::max()};
        for (auto start : entries) {
            // dijkstra
            std::map<vec_t,std::tuple<size_t,vec_t>> tracked{};
            tracked[start] = std::make_tuple(
                std::numeric_limits<size_t>::max()
                ,vec_t{}
            );
            using state_t = std::tuple<vec_t,size_t>; // pos,distance
            std::deque<state_t> q{};
            q.push_back(std::make_tuple(start,0)); // at start traveled 0 steps
            std::set<vec_t> visited{};
            while (q.size() > 0) {
                auto current = q.front();
                q.pop_front();

                std::print("\n{}",current);

                auto [at,distance] = current;

                // There?
                auto [r,c] = at;
                if (c == C-1) {
                    std::print("\nEND: {} {}",distance,at);
                    best = std::min(distance,best);
                }

                // visited?
                if (visited.contains(at)) continue;
                visited.insert(at);

                // Explore
                auto [x,y] = at;
                for (auto dp : std::vector<vec_t>{{0,1},{1,0},{0,-1},{-1,0}}) {
                    auto [dr,dc] = dp;
                    auto nr = r+dr;
                    auto nc = c+dc;

                    if (nr<0) continue;
                    if (nc<0) continue;
                    if (nr>=R) continue;
                    if (nc>=C) continue;

                    if (grid[nr][nc] == '#') continue;

                    // expand tracked
                    auto next = vec_t{nr,nc};
                    if (not tracked.contains(next)) {
                        // init
                        tracked[next] = std::make_tuple(
                            std::numeric_limits<size_t>::max() 
                            ,vec_t{}
                        );
                    }

                    // Better?
                    auto& entry = tracked[next];
                    auto& [best,prev] = entry; // refs for in-place mutation below
                    if (distance < best) {
                        best = distance; // mutate ref
                        prev = at; // mutate ref

                        std::print("\n{} <- {} tracked:{}",next,at,entry);

                        // Explore
                        q.push_front({
                            next
                            ,distance+1
                        });
                    }

                }

            }
            std::print("\nbest:{}",best);

        }

        return result;
    }

    bool test_0(rooms_t const& rooms) {
        std::istringstream in{expected};
        auto s = in_to_string(in);
        auto expected = string_to_lines(s);

        // Check room/grid sizes
        for (auto const& room : rooms){
            auto const& [id,pair] = room;
            auto const& [recursive,mundane] = pair;
            std::print(
                "\n{} recursive:{}x{} mundane:{}x{}"
                ,id
                ,recursive.size()
                ,recursive[0].size()
                ,mundane.size()
                ,mundane[0].size()
            );
        }

        auto workshop = rooms.at('T');
        auto const& [T_recursive,T_mundane] = workshop;

        // All rooms the same size
        size_t R = T_recursive.size();
        size_t C = T_recursive[0].size();

        expanded_grid_t expanded{};

        for (auto const& row : std::get<0>(rooms.at('T'))) {
            expanded.push_back(expanded_row_t{});
            for (char c : row) {
                auto [recursive,mundane] = rooms.at(c);
                expanded.back().push_back(mundane);
            }

        }

        size_t ER = expanded.size();
        size_t EC = expanded[0].size();

        std::print("\nexpanded:{}x{}",ER,EC);

        bool matched = (expanded.size()*R == expected.size()) and (expanded[0].size()*C == expected[0].size());

        for (size_t er=0;er<expected.size();++er) {
            for (size_t ec=0;ec<expected[0].size();++ec) {
                auto ch = expected[er][ec];

                // map to expanded room index
                size_t room_r = er / R;
                size_t room_c = ec / C;
 
                // map to expanded grid (fold back to source room)
                size_t r = er % R;
                size_t c = ec % C;

                char x_ch = expanded[room_r][room_c][r][c];
                // std::print("\n({},{})='{}' -> ({}:{},{}:{})='{}",er,ec,ch,room_r,r,room_c,c,x_ch);
                matched = matched and (ch == x_ch);

                if (not matched) break;

            }
        }

        return (matched);
    } // test_0

} // test

int main(int argc,char * argv[]) {
    std::ifstream in{argv[1]};
    auto s = in_to_string(in);
    auto lines = string_to_lines(s);
    auto sections = to_sections_view(lines);
    using grid_t = std::vector<std::string_view>;
    rooms_t rooms{};
    for (int i=0;i<sections.size();++i) {
        size_t room_ix = i/3;
        size_t part_ix = i%3;
        if (part_ix==0) {
            // Trust there is always three parts
            auto [_1,rt] = to_split_view(sections[i][0],' ');
            char room_id = rt[1];
            rooms[room_id] = std::make_tuple(sections[i+1],sections[i+2]);
        }
    }
    // std::print("\ntest_0:{}",test::test_0(rooms));
    // std::print("\ntest_1:{}",test::test_1());
    // std::print("\ntest_2:{}",test::test_2(rooms));
    std::print("\ntest_3:{}",test::test_3(rooms));
    return 0;
}