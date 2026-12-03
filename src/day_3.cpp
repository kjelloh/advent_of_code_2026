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

std::vector<std::string> test_count_30 = {
R"(#####
#####
#####
#####
#####)"
};


size_t upper_left_corner_square_count(Grid const& grid,Vec pos) {
    size_t result{0};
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
                ++result;
            }
        }
        lower_left_corner_candidate = lower_left_corner_candidate+dr;
        upper_right_corner_candidate = upper_right_corner_candidate+dc;
    }
    if (result > 0) {
        std::print("\nupper_left_corner_square_count({}) = {}",pos.to_string(),result);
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
            if (grid.at(pos) == '#') {
                auto candidate_count = upper_left_corner_square_count(grid,pos);
                if (candidate_count>0) {
                    result += candidate_count;
                    std::print(" acc:{}",result);
                }
            }
        }
    }

}

int main(int argc,char* argv[]) {
    std::print("Hello from day_3");
    try {
        if (argc == 1) {
            for (auto p : test_count_30) {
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