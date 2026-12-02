#include <string>
#include <print>
#include <sstream>
#include <fstream>
#include <algorithm>
#include <set>
#include <numeric>
#include <chrono>

#include "in_to_string.cpp"

//                             0         1         2         3         4         5
//                             01234567890123456789012345678901234567890123456789
const std::string waypoints = "roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv";

std::vector<std::string> test_programs = {
     "obbvb"
    ,"roygbv"
    ,"vbgyor"
    ,"vvvvvv"
};

std::pair<size_t,size_t> to_next(std::string const& waypoints,size_t pos,char wp) {
    pos = (pos+1 < waypoints.size())?pos+1:0; // to_next wrapped
    size_t dist{1};
    while (waypoints[pos] != wp) {
        pos = (pos+1 < waypoints.size())?pos+1:0; // to_next wrapped        
        ++dist;
    }
    return std::make_pair(pos,dist);
}

size_t to_distance(std::string const& waypoints,std::string const& path) {
    size_t result{};
    std::print("\npath:'{}'",path);
    size_t pos{};
    for (char wp : path) {
        size_t dist{};
        std::tie(pos,dist) = to_next(waypoints,pos,wp);
        std::print(" {}",dist);
        result += dist;
    }
    std::print(" = {}",result);
    return result;
}

size_t to_p2(std::string const& waypoints,std::string const& program) {
    size_t result{};
    auto worst_path = program;
    const auto PROGRAM_LEN = worst_path.size();
    size_t pos=0;

    for (size_t lhs=0;lhs<PROGRAM_LEN;++lhs) {

        size_t best{0};
        std::print("\nat {}",worst_path.substr(0,lhs));
        std::set<char> seen{};

        for (size_t rhs=lhs;rhs<PROGRAM_LEN;++rhs) {

            auto candidate = worst_path[rhs];

            if (seen.contains(candidate)) continue;
            seen.insert(candidate);

            auto [pos_option,distance_option] = to_next(waypoints,pos,candidate);

            std::print(
                "\n\tcandidate:{} distance:{}"
                ,candidate
                ,distance_option
            );

            if (distance_option > best) {
                best = distance_option;
                std::swap(worst_path[lhs],worst_path[rhs]); // pick

                std::print(
                    " -> {}"
                    ,worst_path.substr(0,lhs+1)
                );

            }
        }

    }
    result = to_distance(waypoints,worst_path);
    return result;
}

void solve_for(int part,std::istream& in) {
    auto program = in_to_string(in);
    std::print("\nsolve_for({},{})",part,program);
    switch (part) {
        case 1: {
            auto p1 = to_distance(waypoints,program);
            std::print("\np1 = {}",p1);
        }
        break;
        case 2: {
            auto p2 = to_p2(waypoints,program);
            std::print("\np2 = {}",p2);
        }
        break;
        default:
            auto p1 = to_distance(waypoints,program);
            std::print("\np1 = {}",p1);
            auto p2 = to_p2(waypoints,program);
            std::print("\np2 = {}",p2);
            break;
    }
}

int main(int argc,char* argv[]) {
    std::print("Hello from day_1");
    try {
        if (argc == 1) {
            // Run p2 and p2 tests
            for (auto p : test_programs) {
                std::istringstream in{p};
                solve_for(1,in);
            }
            std::istringstream in{"rybryb"};
            solve_for(2,in);
        }
        else if (argc == 2) {
            // Run required test
            size_t part = std::stoi(argv[1]);
            if (part == 1) {
                for (auto p : test_programs) {
                    std::istringstream in{p};
                    solve_for(1,in);
                }
            }
            else if (part == 2) {
                std::istringstream in{"rybryb"};
                solve_for(2,in);
            }
            else {
                throw std::format("Please provide valid part + optional file");
            }

        }
        else if (argc > 2) {
            // run required part on proivided file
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
        std::print("ERROR: General Exception cought");
    }
    std::print("\nBYE!");
    return 0;
}