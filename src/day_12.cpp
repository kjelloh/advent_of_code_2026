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

std::vector<std::string> to_string_grid(std::vector<std::string_view> lines) {
    std::vector<std::string> result{};

    for (auto row : lines) {
        result.push_back(std::string(row));
    }

    return result;
}


using row_t = std::string;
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

    void print_grid(grid_t grid) {
        for (auto const& row : grid) {
            std::print("\n{}",row);
        }
    }

    bool test_0(rooms_t const& rooms) {
        std::istringstream in{expected};
        auto s = in_to_string(in);
        auto lines = string_to_lines(s);
        auto expected_grid = to_string_grid(lines);

        // expand T with mundane rooms
        auto const& [sr,sm] = rooms.at('T');
        size_t S = sr.size(); // side
        grid_t current = sr;
        grid_t next{};
        for (uint r=0;r<S;++r) {
            auto const& row = current[r];
            // Init S rows for each current row
            for (uint i=0;i<S;++i) next.push_back(row_t{});
            // Expand row id -> grid
            for (auto const& id : row) {
                auto const& [next_r,next_m] = rooms.at(id);
                for (uint i=0;i<S;++i) {
                    next[r*S+i] += next_m[i];
                }
            }
        }
        return (expected_grid == next);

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

    bool test_1(rooms_t const& rooms) {
        std::istringstream in{rmexpected};
        auto s = in_to_string(in);
        auto lines = string_to_lines(s);
        auto expected_grid = to_string_grid(lines);

        // expand T with recursive rooms
        auto const& [sr,sm] = rooms.at('T');
        size_t S = sr.size(); // side

        grid_t current = sr;
        grid_t next{};
        {
            for (uint r=0;r<current.size();++r) {
                auto const& row = current[r];
                // Init S rows for each current row
                for (uint i=0;i<S;++i) next.push_back(row_t{});
                // Expand row id -> grid
                for (auto const& id : row) {
                    auto const& [next_r,next_m] = rooms.at(id);
                    for (uint i=0;i<S;++i) {
                        next[r*S+i] += next_r[i];
                    }
                }
            }
        }
        current = next;
        next.clear();
        // expand current with mundane
        {
            for (uint r=0;r<current.size();++r) {
                auto const& row = current[r];
                // Init S rows for each current row
                for (uint i=0;i<S;++i) next.push_back(row_t{});
                // Expand row id -> grid
                for (auto const& id : row) {
                    auto const& [next_r,next_m] = rooms.at(id);
                    for (uint i=0;i<S;++i) {
                        next[r*S+i] += next_m[i];
                    }
                }
            }
        }
        std::print("\n{} x{}",next.size(),next[0].size());
        print_grid(next);


        bool matches{true};
        size_t ER = std::min(size_t{25},next.size());
        size_t EC = std::min(size_t{70},next[0].size());
        for (size_t r=0;r<ER;++r) {
            for (size_t c=0;c<EC;++c) {
                matches = matches and (expected_grid[r][c] == next[r][c]);
            }
        }

        return matches;

    }


} // test

int main(int argc,char * argv[]) {
    std::ifstream in{argv[1]};
    auto s = in_to_string(in);
    auto lines = string_to_lines(s);
    auto sections = to_sections_view(lines);
    rooms_t rooms{};
    for (int i=0;i<sections.size();++i) {
        size_t room_ix = i/3;
        size_t part_ix = i%3;
        if (part_ix==0) {
            // Trust there is always three parts
            auto [_1,rt] = to_split_view(sections[i][0],' ');
            char room_id = rt[1];
            rooms[room_id] = std::make_tuple(
                 to_string_grid(sections[i+1])
                ,to_string_grid(sections[i+2])
            );
        }
    }
    std::print("\ntest_1:{}",test::test_1(rooms));
    return 0;
}