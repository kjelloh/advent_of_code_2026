#include <string>
#include <print>
#include <sstream>
#include <fstream>
#include <algorithm>
#include <map>
#include <numeric>
#include <chrono>

auto in_0 = R"()";

void solve_for(std::istream& in) {}

int main(int argc,char* argv[]) {
    std::print("Hello from day_1");
    try {
        if (argc > 1) {
            auto file = argv[1];
            std::fstream in{file};
            solve_for(in);
        }
        else {
            std::istringstream in{in_0};
            solve_for(in);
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