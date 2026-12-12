#include <print>
#include <fstream>
#include <map>
#include <vector>
#include <tuple>
#include <sstream>

#include "in_to_string.cpp"
#include "string_to_lines.cpp"
#include "to_sections_view.cpp"
#include "to_split_view.cpp"

using grid_t = std::vector<std::string_view>;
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

    bool test_0(rooms_t const& rooms) {
        std::istringstream in{expected};
        auto s = in_to_string(in);
        auto expected = string_to_lines(s);
        grid_t expanded{};

        return (expanded == expected);
    }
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
    std::print("\ntest:{}",test::test_0(rooms));
    return 0;
}