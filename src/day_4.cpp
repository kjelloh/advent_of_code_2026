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
void p2(std::string barcode) {
    // barcode = "rgbrgbrgbr";
    // split into larger and larger chunks until we find chunks that all 'match'
    for (size_t size=1;size<barcode.size();++size) {
        std::vector<std::string> chunks{};
        std::print("\nsize:{}",size);
        for (size_t bx=0;bx<barcode.size();bx += size) {
            // std::print(" at:{}",bx);
            chunks.push_back(barcode.substr(bx,size));
        }
        while (chunks.back().size()<size) chunks.back() += '?';
        // std::print("\nchunks:{}",chunks);

        std::map<size_t,std::set<char>> conjunctions{};
        for (size_t px=0;px<size;++px) {
    
            for (auto code : COLOURS) {
                conjunctions[px].insert(code);
            }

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

        if (has_valid_pattern) return;

        // if (size==3) return;

    }
}

void solve_for(int part,std::istream& in) {
    size_t result{};
    auto in_str = in_to_string(in);
    std::print("\nsolve_for p{}\n{}",part,in_str);
    auto lines = string_to_lines(in_str);

    std::string single_bar_code{};
    if (part == 2) {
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
        p2(single_bar_code);
        return;
    }

    bool const do_log{false};

    std::vector<Timer::elapsed_time_t> elapsed_times{};

    for (size_t i=0;i<lines.size();++i) {
        // i=1;
        auto line = lines[i];
        std::print("\nsolve for '{}'",line);

        auto timer = start_timer();

        size_t best{1000};
        std::vector<std::string> candidates{};
        candidates.push_back(std::string{});
        while (candidates.size()>0) {
            // pop next (dfs)
            // auto current = candidates.back();
            // candidates.resize(candidates.size()-1);

            // pop next (bfs)
            auto current = candidates.front();
            candidates.erase(candidates.begin());

            if (current.size()>line.size()) continue;
            if (current.size() >= best) continue; // skip already worse 

            std::print("\n\ttry:'{}' to beat best:{}",current,best);

            auto consumes_input = [&line](auto pattern) -> bool {
                bool result{true};
                size_t n{0};
                while (n*pattern.size() < line.size()) {
                    for (size_t ix=0;ix<pattern.size();++ix) {
                        if (do_log) std::print("\n\t{} vs {}",n*pattern.size() + ix,ix);
                        if (n*pattern.size()+ix>=line.size()) {
                            if (do_log) std::print(" consumed");
                            break; // done
                        }
                        if (line[n*pattern.size()+ix] == '?') {
                            if (do_log) std::print(" {} == {}",line[n*pattern.size()+ix],pattern[ix]);
                            continue; // matches
                        }
                        if (line[n*pattern.size()+ix] == pattern[ix]) {
                            if (do_log) std::print(" {} == {}",line[n*pattern.size()+ix],pattern[ix]);
                            continue; // matches 
                        }
                        if (do_log) std::print(" {} != {}",line[n*pattern.size()+ix],pattern[ix]);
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
                std::print("\nOptions for ? at:{}",current.size()+1);
                for (auto code : COLOURS) {
                    auto next = current + code;

                    // Use only if code repeats with any larger period in the input barcode.
                    bool has_a_matching_period{false};
                    for (size_t candidate_period = next.size();candidate_period < line.size();++candidate_period) {
                        bool matches_all_future_locations{true};
                        for (size_t n=1;n*candidate_period<line.size();++n) {
                            auto x = line[n*candidate_period];
                            // std::print("\n{} vs {}:{}",code,n*candidate_period,x);
                            if (x == '?') continue; // ok
                            if (x == code) continue;
                            // std::print(" invalid");
                            matches_all_future_locations = false;
                            break;
                        }
                        if (matches_all_future_locations) {
                            has_a_matching_period = true;
                            break;                        
                        }
                    }
                    if (has_a_matching_period) {
                        // OK to try
                        std::print(" picked:{}",next.back());
                        candidates.push_back(next);
                    }
                }
            }
            else {
                auto next = current + in_code;
                candidates.push_back(next);
            }
        }

        elapsed_times.push_back(timer.since_started());
        std::print("\ngot result:{} after:{}",best,elapsed_times.back());

        result += best;

        // break;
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