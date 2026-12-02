#include <string>
#include <print>
#include <sstream>
#include <fstream>
#include <algorithm>
#include <set>
#include <numeric>
#include <chrono>

#include "in_to_string.cpp"

const std::string waypoints = "roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv";

std::vector<std::string> test_programs = {
     "obbvb"
    ,"roygbv"
    ,"vbgyor"
    ,"vvvvvv"
};

std::pair<size_t,size_t> next(std::string const& waypoints,size_t pos,char wp) {
    pos = (pos+1 < waypoints.size())?pos+1:0; // next wrapped
    size_t dist{1};
    while (waypoints[pos] != wp) {
        pos = (pos+1 < waypoints.size())?pos+1:0; // next wrapped        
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
        std::tie(pos,dist) = next(waypoints,pos,wp);
        std::print(" {}",dist);
        result += dist;
    }
    std::print(" = {}",result);
    return result;
}

size_t to_p2(std::string const& waypoints,std::string const& program) {
    size_t result{};
    auto worst_path = program;
    size_t picked_pos{0};
    for (size_t lhs=0;lhs<worst_path.size();++lhs) {
        for (size_t rhs=lhs;rhs<worst_path.size();++rhs) {
            auto wp_option = worst_path[rhs];
            auto [pos_option,dist_option] = next(waypoints,picked_pos,wp_option);
            std::print("\n\tlhs:{},wp_option:{} distance:{}",lhs,wp_option,dist_option);
        }
    }
    return result;
}

void solve_for(std::istream& in) {
    size_t p1{};
    auto program = in_to_string(in);
    p1 = to_distance(waypoints,program);
    std::print("\np1 = {}",p1);
    auto p2 = to_p2(waypoints,program);
    std::print("\np2 = {}",p2);
}

int main(int argc,char* argv[]) {
    std::print("Hello from day_1");
    try {
        if (argc > 1) {
            auto file = argv[1];
            std::fstream in{file};
            solve_for(in);
        }
        else {
            for (auto p : test_programs) {
                std::istringstream in{p};
                solve_for(in);
            }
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