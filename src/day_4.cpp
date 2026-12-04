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
#include <iterator>

#include "in_to_string.cpp"
#include "string_to_lines.cpp"
#include "start_timer.cpp"

// red (r), orange (o), yellow (y), green (g), blue (b), and violet (v).
const auto COLOURS = std::string{"roygbv"};

std::vector<std::string> test_in_p1 = {
R"(rgbrgbrgbr
?rv
o??v???y
??bg?v??
??b?????
???)"
};

std::vector<std::string> test_in_p2 = {
R"(rro??
?g
?g???
??r?????
??g?
??
yy?v?o
???v
b?g??
?y??v?or
????r?o
??
?????
?r??v?r)"
};

size_t solve_for(std::string barcode) {
    size_t result{barcode.size()};

    // split into larger and larger chunks until we find chunks that all 'match'
    for (size_t size=1;size<barcode.size();++size) {
        std::vector<std::string> chunks{};
        // std::print("\nsize:{}",size);
        for (size_t bx=0;bx<barcode.size();bx += size) {
            // std::print(" at:{}",bx);
            chunks.push_back(barcode.substr(bx,size));
        }
        while (chunks.back().size()<size) chunks.back() += '?';
        // std::print("\nchunks:{}",chunks);

        // calculate pos-vize conjunction
        std::map<size_t,std::set<char>> conjunctions{};
        for (size_t px=0;px<size;++px) {
    
            // Init (all valid)
            for (auto code : COLOURS) {
                conjunctions[px].insert(code);
            }

            // Is there a anon-empty conjunction?
            for (auto const& chunk : chunks) {
                char ch = chunk[px];

                if (ch=='?') continue;

                auto& lhs = conjunctions[px];
                std::set<char> rhs{ch};
                std::set<char> intersection{};
                std::set_intersection(
                        lhs.begin()
                    ,lhs.end()
                    ,rhs.begin()
                    ,rhs.end()
                    ,std::inserter(intersection,intersection.begin())
                );
                lhs = intersection;
                // std::print("\nconjunctions[{}]:{}",px,conjunctions[px]);
                if (lhs.size()==0) break;
            }
            // std::print("\nconjunctions[{}]:{}",px,conjunctions[px]);
        }

        auto has_valid_pattern = std::all_of(
             conjunctions.begin()
            ,conjunctions.end()
            ,[](auto const& entry){
                return entry.second.size() > 0;
            }
        );

        std::print("\nsize:{} has_valid_pattern:{}",size,has_valid_pattern);

        if (has_valid_pattern) {
            std::print("\nvalid:{}\nsize:{}",conjunctions,conjunctions.size());
            result= conjunctions.size();
            break;
        }

    }
    return result;
}

void solve_for(int part,std::istream& in) {
    size_t result{};

    auto in_str = in_to_string(in);
    std::print("\nsolve_for p{}\n{}",part,in_str);
    auto lines = string_to_lines(in_str);

    if (part == 2) {
        std::string single_bar_code{};
        single_bar_code = std::accumulate(
             lines.begin()
            ,lines.end()
            ,std::string{}
            ,[](auto acc,auto const& bc) {
                // std::print("\nacc:'{}' bc:'{}'",acc,bc);
                acc.append(bc);
                return acc;
            }
        );
        std::print("\nsingle_bar_code:{}",single_bar_code);
        lines = string_to_lines(single_bar_code);
    }

    std::vector<Timer::elapsed_time_t> elapsed_times{};

    for (size_t i=0;i<lines.size();++i) {
        std::string line{lines[i]};
        std::print("\nsolve for '{}'",line);

        auto timer = start_timer();
        result += solve_for(line);

        elapsed_times.push_back(timer.since_started());
        std::print("\ngot result:{} after:{}",result,elapsed_times.back());

    }

    auto total_elapsed = std::accumulate(elapsed_times.begin(),elapsed_times.end(),Timer::elapsed_time_t{});

    std::print("\nresult:{} after elapsed time:{}",result,total_elapsed);
}

int main(int argc,char* argv[]) {
    std::print("Hello from day {}",DAY);
    try {
        if (argc == 1) {
            for (auto p : test_in_p1) {
                std::istringstream in{p};
                solve_for(1,in);
            }
        }
        else if (argc == 2) {
            // Run required test
            size_t part = std::stoi(argv[1]);
            if (part == 1) for (auto p : test_in_p1) {
                std::istringstream in{p};
                solve_for(part,in);
            }
            else if (part == 2) for (auto p : test_in_p2) {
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