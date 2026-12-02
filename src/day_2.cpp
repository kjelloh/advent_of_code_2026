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

void solve_for(std::istream& in) {
    size_t p1{};
    auto prog = in_to_string(in);
    p1 = to_distance(waypoints,prog);
    std::print("\np1 = {}",p1);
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