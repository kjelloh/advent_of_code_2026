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

        using expanded_row_t = std::vector<grid_t>;
        using expanded_grid_t = std::vector<expanded_row_t>;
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
    std::print("\ntest:{}",test::test_0(rooms));
    return 0;
}