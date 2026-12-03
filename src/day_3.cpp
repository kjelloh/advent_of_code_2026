#include <string>
#include <print>
#include <sstream>
#include <fstream>
#include <algorithm>
#include <set>
#include <map>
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

std::vector<std::string> test_count_5_rotated = {
R"(#.###
.##.#
##.##
.#.#.
.##.#)"
};

std::vector<std::string> test_count_196_rotated = {
R"(#######
#######
#######
#######
#######
#######
#######)"
};


using Square = std::set<Vec>;

std::vector<Square> upper_left_corner_rotated_squares(Grid const& grid,Vec pos) {
    std::vector<Square> result{};
    int64_t manhattan_distance{1};
    std::set<Square> seen{};
    while (manhattan_distance<(grid.row_count()+grid.col_count())) {
        // std::print("\ndistance:{}",manhattan_distance);

        // Try all permutations of dr,dc : dr+dc = manhattan_distance
        for (int64_t dr=0;dr<=manhattan_distance;++dr) {            
            auto dc = manhattan_distance-dr;

            Vec down_leaning{.row=dc,.col=-dr};
            Vec right_leaning{.row=dr,.col=dc};

            if (down_leaning.row == 0 and down_leaning.col < 0) break; // ignore full 90 degree

            auto lower_left_corner_candidate = pos+down_leaning;
            auto upper_right_corner_candidate = pos+right_leaning;
            auto fourth_corner_candidate = pos+down_leaning+right_leaning;

            if (false) {
                std::print(
                    "\n\tat: {} scan:{} {}"
                    ,pos.to_string()
                    ,down_leaning.to_string()
                    ,right_leaning.to_string()
                );
            }

            if (not grid.on_grid(lower_left_corner_candidate)) continue;
            if (grid.at(lower_left_corner_candidate) != '#') continue;            

            if (not grid.on_grid(upper_right_corner_candidate)) continue;
            if (grid.at(upper_right_corner_candidate) != '#') continue;
            
            if (not grid.on_grid(fourth_corner_candidate)) continue;
            if (grid.at(fourth_corner_candidate) != '#') continue;

            Square square{
                    pos
                ,lower_left_corner_candidate
                ,upper_right_corner_candidate
                ,fourth_corner_candidate
            };

            std::print(
                "\nsquare {} {} {} {}"
                ,pos.to_string()
                ,lower_left_corner_candidate.to_string()
                ,upper_right_corner_candidate.to_string()
                ,fourth_corner_candidate.to_string()
            );
            result.push_back(square);

        }
        ++manhattan_distance;
    }
    return result;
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

bool the_seen_mechanism_REALLY_works(Square candidate) {
    bool result{true};
    std::string caption{};
    for (auto corner: candidate) {
        caption += std::format(" {}",corner.to_string());
    }
    std::print("\nthe_seen_mechanism_REALLY_works({})",caption);

    std::vector<Vec> corners{candidate.begin(), candidate.end()};
    // std::next_permutation requires start permutation to be sorted
    // NOTE: We clone from Square being an std::set so it 'should?' be sorted already?
    std::sort(corners.begin(), corners.end()); 

    std::vector<Square> same_square_candidates{};

    do {
        same_square_candidates.push_back(Square{
             corners[0]
            ,corners[1]
            ,corners[2]
            ,corners[3]
        });
    } while (std::next_permutation(corners.begin(), corners.end()));

    std::print("\n\tsame_square_candidates:{}", same_square_candidates.size());    
    std::set<Square> seen{};
    for (auto candidate : same_square_candidates) {
        seen.insert(candidate);
    }
    std::print("\n\tseen as {}",seen.size());
    if (not (seen.size() == 1)) {
        std::print("\n\tERROR: seen is not 1");
        result = false;
    }

    return result;
}

bool is_REALLY_a_valid_square(Grid const& grid,Square candidate) {
    std::string caption{};
    for (auto corner: candidate) {
        caption += std::format(" {}",corner.to_string());
    }
    std::print("\nis_REALLY_a_valid_square({})?",caption);

    bool result{true};

    std::vector<Vec> corners{candidate.begin(),candidate.end()};
    std::map<int64_t,int> manhattan_lengths{};
    std::map<float,int> arithmetic_lengths{};
    for (int lhs = 0;lhs<corners.size();++lhs) {
        for (int rhs = lhs+1;rhs<corners.size();++rhs) {
            auto edge = corners[lhs] - corners[rhs];
            ++manhattan_lengths[edge.manhattan_length()];
            ++arithmetic_lengths[edge.arithmetic_length()];
        }
    }

    for (auto const& entry : manhattan_lengths) {
        std::print("\n\ttmanhattan_lengths[{}]",entry);
    }
    for (auto const& entry : arithmetic_lengths) {
        std::print("\n\tarithmetic_lengths[{}]",entry);
    }

    // NO! For a 45 degree rotated square the diagonals AND the sides gets the SAME manhattan lengths!
    // if (manhattan_lengths.size()!=2) {
    //     std::print("\nERROR: manhattan_lengths:{}",manhattan_lengths.size());
    //     result = false;
    // }
    // if (manhattan_lengths.begin()->second != 4) {
    //     std::print("\nERROR: Four edges of equal sides required");
    //     result = false;
    // }
    if (arithmetic_lengths.size()!=2) {
        std::print("\nERROR: arithmetic_lengths:{}",arithmetic_lengths.size());
        result = false;
    }
    if (arithmetic_lengths.begin()->second != 4) {
        std::print("\nERROR: Four edges of equal sides required");
        result = false;
    }

    // if (arithmetic_lengths.begin()->first != std::round(arithmetic_lengths.begin()->first)) {
    //     std::print("\nERROR: Require integer side lengths");
    //     result = false;
    // }

    for (auto corner: corners) {
        if (grid.at(corner) != '#') {
            std::print("\nERROR: No tree at {}",corner.to_string());
            result = false;
            break;
        }
    }

    std::print("\n\t==> {}",result);
    return result;
}

void solve_for(int part,std::istream& in) {
    auto in_str = in_to_string(in);
    std::print("\nsolve_for p{}\n{}",part,in_str);
    auto lines = string_to_lines(in_str);
    auto grid = lines_to_string_grid(lines);

    size_t result{};
    std::set<Square> seen{};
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
                    auto candidates = upper_left_corner_rotated_squares(grid,pos);
                    for (auto candidate : candidates) {
                        if (not is_REALLY_a_valid_square(grid,candidate)) {
                            std::print("\nERROR: Not really a square in candidates!");
                            continue;
                        }

                        if (!the_seen_mechanism_REALLY_works(candidate)) {
                            std::print("\nERROR: The seen mechanism failed");
                            return;
                        }
                        if (seen.contains(candidate)) {
                            std::print(" ONE SEEN");
                            continue;
                        }
                        seen.insert(candidate);

                        ++result;                        
                        std::print("\n==> acc:{}",result);
                    }
                }
            }
        }
    }

    std::print("\nin seen:{}",seen.size());

    std::print("\nresult:{}",result);
    // part 2 - Too high 1484
    // part 2 - Too low 333 (filtered out non integer side lengths)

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
                for (auto p : test_count_196_rotated) {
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