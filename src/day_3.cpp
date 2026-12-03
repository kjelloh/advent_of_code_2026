#include <string>
#include <print>
#include <sstream>
#include <fstream>
#include <algorithm>
#include <set>
#include <numeric>
#include <chrono>

#include "in_to_string.cpp"
#include "string_to_lines.cpp"
#include "lines_to_string_grid.cpp"


std::vector<std::string> test_count_1 = {
R"(#...#
.....
.....
.....
#...#)"
,R"(.#..#
.....
.....
.#..#
.....)"

,R"(.....
.....
.##..
.##..
.....)"

,R"(#.###
.##.#
##.##
.#.#.
.##.#)"
};

std::vector<std::string> test_count_2 = {
R"(#..#
.##.
.##.
#..#)"

,R"(#...#
.....
..#.#
.....
#.#.#)"

,R"(#...#..
.......
..#...#
.......
#...#..
.......
..#...#)"

,R"(.##..
.##.#
.....
#.##.
..##.)"
};

std::vector<std::string> test_count_5 = {
R"(#.#.#
.....
#.#.#
.....
#.#.#)"
};


bool is_upper_left_corner(Grid const& grid,Vec pos) {
    bool result{false};
    // std::print("\nis_upper_left_corner(){}?",pos.to_string());
    Vec dc{0,1};
    Vec dr{1,0};
    auto lower_left_corner_candidate = pos+dr;
    auto upper_right_corner_candidate = pos+dc;
    while(grid.on_grid(lower_left_corner_candidate) and grid.on_grid(upper_right_corner_candidate)) {
        if (grid.at(lower_left_corner_candidate) == '#' and grid.at(upper_right_corner_candidate) == '#') {
            // Three corners!
            Vec lower_right_corner_candidate{
                 .row=lower_left_corner_candidate.row
                ,.col = upper_right_corner_candidate.col
            };
            if (grid.at(lower_right_corner_candidate) == '#') {
                // std::print("\n\tlower right {}",lower_right_corner_candidate.to_string());
                return true;
            }
        }
        lower_left_corner_candidate = lower_left_corner_candidate+dr;
        upper_right_corner_candidate = upper_right_corner_candidate+dc;
    }
    return result;
}

void solve_for(int part,std::istream& in) {
    auto in_str = in_to_string(in);
    std::print("\nsolve_for p{}\n{}",part,in_str);
    auto lines = string_to_lines(in_str);
    auto grid = lines_to_string_grid(lines);

    size_t result{};
    for (int64_t r=0;r<grid.row_count();++r) {
        for (int64_t c=0;c<grid.col_count();++c) {
            Vec pos{.row=r,.col=c};
            if (grid.at(pos) == '#' and is_upper_left_corner(grid,pos)) {
                ++result;
                std::print("\nIs upper left corner {} count:{}",pos.to_string(),result);
            }
        }
    }

}

int main(int argc,char* argv[]) {
    std::print("Hello from day_3");
    try {
        if (argc == 1) {
            for (auto p : test_count_5) {
                std::istringstream in{p};
                solve_for(1,in);
            }
        }
        else if (argc == 2) {
            // Run required test
            size_t part = std::stoi(argv[1]);
            for (auto p : test_count_1) {
                std::istringstream in{p};
                solve_for(part,in);
            }
        }
        else if (argc > 2) {
            // run required part on provided file
            size_t part = std::stoi(argv[1]);
            auto file = argv[2];
            std::fstream in{file};
            solve_for(part,in);
        }
        else {
            throw std::format("Please provide part and input file");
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