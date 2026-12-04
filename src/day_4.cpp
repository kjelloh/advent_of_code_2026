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
const auto COLOURS = std::string{"roygbv"};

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

    for (size_t i=0;i<lines.size();++i) {
        // i=1;
        auto line = lines[i];
        std::print("\nsolve for '{}'",line);

        size_t best{1000};
        std::vector<std::string> candidates{};
        candidates.push_back(std::string{});
        while (candidates.size()>0) {
            // pop next (dfs)
            auto current = candidates.back();
            candidates.resize(candidates.size()-1);

            if (current.size()>line.size()) continue;
            if (current.size() > best) continue; // skip already worse

            std::print("\n\ttry:'{}'",current);

            auto consumes_input = [&line](auto pattern) -> bool {
                bool result{true};
                size_t n{0};
                while (n*pattern.size() < line.size()) {
                    for (size_t ix=0;ix<pattern.size();++ix) {
                        std::print("\n\t{} vs {}",n*pattern.size() + ix,ix);
                        if (n*pattern.size()+ix>=line.size()) {
                            std::print(" consumed");
                            break; // done
                        }
                        if (line[n*pattern.size()+ix] == '?') {
                            std::print(" {} == {}",line[n*pattern.size()+ix],pattern[ix]);
                            continue; // matches
                        }
                        if (line[n*pattern.size()+ix] == pattern[ix]) {
                            std::print(" {} == {}",line[n*pattern.size()+ix],pattern[ix]);
                            continue; // matches 
                        }
                        std::print(" {} != {}",line[n*pattern.size()+ix],pattern[ix]);
                        // no match
                        result = false;
                    }
                    if (!result) break;
                    ++n; // next window
                }
                return result;
            };

            if (current.size() > 0 and consumes_input(current)) {
                std::print("\n'{}' consumes {}",current,line);
                best = std::min(best,current.size());
                std::print(" best so far:{}",best);
            }

            char in_code = line[current.size()];

            if (in_code == '?') {
                for (auto code : COLOURS) {
                    auto next = current + code;
                    candidates.push_back(next);
                }
            }
            else {
                auto next = current + in_code;
                candidates.push_back(next);
            }
        }

        result += best;

        // break;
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
    catch (std::exception const& e) {
        std::print("\nException:{}",e.what());
    }
    catch (...) {
        std::print("ERROR: General Exception caught");
    }
    std::print("\nBYE!");
    return 0;
}