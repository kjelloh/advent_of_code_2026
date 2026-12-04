#define DAY "day 4"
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

// red (r), orange (o), yellow (y), green (g), blue (b), and violet (v).
const auto COLOURS = "roygbv";

std::vector<std::string> test_in = {
R"(rgbrgbrgbr
?rv
o??v???y
??bg?v??
??b?????
???)"
};

void solve_for(int part,std::istream& in) {
    size_t result{};
    auto in_str = in_to_string(in);
    std::print("\nsolve_for p{}\n{}",part,in_str);
    auto lines = string_to_lines(in_str);

    for (auto line : lines) {
        std::print("\nsolve for '{}'",line);
        // Which pattern generates line when repeated?
        auto const X = line.size();
        // Try candidate lengths
        for (size_t Y=1;Y<X;++Y) {
            auto candidate = line.substr(0,Y);
            std::print("\n\tcandidate:{}",candidate);

            // Does candidate consume line?
            size_t n{0};
            bool matches{true};
            do {
                // Matches at n:th repetition?
                auto const x = n*Y;
                for (size_t y = 0;y<Y;++y) {
                    if (x+y >= X) break; // Done
                    if (line[x+y] == candidate[y]) continue; // matches
                    // No match
                    matches=false;
                    break;
                }
                ++n; // next
            } while (matches and n*Y<X);
            std::print(" matches:{} ",matches);
            if (matches) {
                result += candidate.size();
                std::print(" result:{}",result);
                break;
            }
        }
        break;
    }

    std::print("\nresult:{}",result);
}

int main(int argc,char* argv[]) {
    std::print("Hello from day {}",DAY);
    try {
        if (argc == 1) {
            for (auto p : test_in) {
                std::istringstream in{p};
                solve_for(1,in);
            }
        }
        else if (argc == 2) {
            // Run required test
            size_t part = std::stoi(argv[1]);
            if (part==1) for (auto p : test_in) {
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