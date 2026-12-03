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

std::vector<std::string> test_count_1_rotated = {

R"(#...#
.....
.....
.....
#...#)"

,R"(.#...
....#
.....
#....
...#.)"

,R"(..#..
.....
#...#
.....
..#..)"

,R"(....#..
.......
#......
.......
......#
.......
..#....)"
};

std::vector<std::string> test_count_6_rotated = {

R"(#..#..#
.......
.......
#..#..#
.......
.......
#..#..#)"

,R"(..#....
....#..
.#....#
...#...
#....#.
..#....
....#..)"
};

using Square = std::set<Vec>;

size_t upper_left_corner_rotated_square_count(Grid const& grid,Vec pos) {
    size_t result{0};
    int64_t manhattan_distance{1};
    std::set<Square> seen{};
    while (manhattan_distance<(grid.row_count()+grid.col_count())) {
        // std::print("\ndistance:{}",manhattan_distance);
        for (int64_t dr=0;dr<=manhattan_distance;++dr) {            
            for (int64_t dc=manhattan_distance-dr;dc>=0;--dc) {

                Vec down_leaning{.row=dc,.col=-dr};
                Vec right_leaning{.row=dr,.col=dc};

                if (down_leaning.row == 0 and down_leaning.col < 0) break; // ignore full left-leaning

                auto lower_left_corner_candidate = pos+down_leaning;
                auto upper_right_corner_candidate = pos+right_leaning;
                auto fourth_corner_candidate = pos+down_leaning+right_leaning;

                if (false) {
                    std::print(
                        "\n\tat: {} scan:{} {} {}"
                        ,pos.to_string()
                        ,lower_left_corner_candidate.to_string()
                        ,upper_right_corner_candidate.to_string()
                        ,fourth_corner_candidate.to_string()
                    );
                }

                if (not grid.on_grid(lower_left_corner_candidate)) break;
                if (grid.at(lower_left_corner_candidate) != '#') break;            

                if (not grid.on_grid(upper_right_corner_candidate)) break;
                if (grid.at(upper_right_corner_candidate) != '#') break;
                
                if (not grid.on_grid(fourth_corner_candidate)) break;
                if (grid.at(fourth_corner_candidate) != '#') break;

                Square square{
                     pos
                    ,lower_left_corner_candidate
                    ,upper_right_corner_candidate
                    ,fourth_corner_candidate
                };

                if (seen.contains(square)) {
                    std::print(
                        "\nseen {} {} {} {} down:{} right:{}"
                        ,pos.to_string()
                        ,lower_left_corner_candidate.to_string()
                        ,upper_right_corner_candidate.to_string()
                        ,fourth_corner_candidate.to_string()
                        ,down_leaning.to_string()
                        ,right_leaning.to_string()
                    );
                    break;
                }
                seen.insert(square);

                std::print(
                    "\nnot seen square {} {} {} {} down:{} right:{}"
                    ,pos.to_string()
                    ,lower_left_corner_candidate.to_string()
                    ,upper_right_corner_candidate.to_string()
                    ,fourth_corner_candidate.to_string()
                    ,down_leaning.to_string()
                    ,right_leaning.to_string()
                );
                ++result;

            }
        }
        ++manhattan_distance;
    }
    return result;
    // Too high 1484
}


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

                if (part==1) {
                    auto candidate_count = upper_left_corner_square_count(grid,pos);
                    if (candidate_count>0) {
                        result += candidate_count;
                        std::print(" acc:{}",result);
                    }
                }
                else if (part == 2) {
                    auto candidate_count = upper_left_corner_rotated_square_count(grid,pos);
                    if (candidate_count>0) {
                        result += candidate_count;
                        std::print(" acc:{}",result);
                    }
                }
            }
        }
    }
    std::print("\nresult:{}",result);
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
            if (part==1) for (auto p : test_count_1) {
                std::istringstream in{p};
                solve_for(part,in);
            }
            else if (part==2) {
                // std::istringstream in{test_count_1_rotated[3]};
                // solve_for(part,in);
                for (auto p : test_count_6_rotated) {
                    std::istringstream in{p};
                    solve_for(part,in);
                }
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