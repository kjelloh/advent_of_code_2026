#include <string>
#include <print>
#include <sstream>
#include <fstream>
#include <algorithm>
#include <map>
#include <numeric>
#include <chrono>

#include "in_to_string.cpp"

std::string wps = "roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv";
std::vector<std::string> in_0 = {
     "obbvb"
    ,"roygbv"
    ,"vbgyor"
    ,"vvvvvv"
};

void solve_for(std::istream& in) {
    size_t result{};
    auto prog = in_to_string(in);
    std::print("\nprog:'{}'",prog);
    size_t pos{};
    for (char wp : prog) {
        pos = (pos+1 < wps.size())?pos+1:0; // next wrapped
        size_t dist{1};
        while (wps[pos] != wp) {
            pos = (pos+1 < wps.size())?pos+1:0; // next wrapped        
            ++dist;
        }
        std::print(" {}",dist);
        result += dist;
    }
    std::print(" = {}",result);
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
            for (auto p : in_0) {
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