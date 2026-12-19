#include <print>
#include <fstream>
#include <string>
#include <tuple>
#include <set>
#include <bitset>
#include <algorithm>

#include "in_to_string.cpp"
#include "string_to_lines.cpp"
#include "to_splits_view.cpp"

// acc = acc + 48 if acc < 460 
// acc = 1538 - acc
// acc = 2109 - acc if acc > 1055
// acc = acc + 513
// acc = acc + -8 if acc > 1554
// acc = 3937 - acc
// acc = 4773 - acc if acc > 2385
// acc = acc + 1 if acc > 2380
// acc = 4765 - acc if acc < 2382
// acc = acc + -1 if acc < 2384
// acc = 4769 - acc if acc < 2385
// acc = acc + -359

using instr_t = std::vector<std::string>;
using program_t = std::vector<instr_t>;

bool do_eval(int64_t in,instr_t instr) {
    bool do_eval{true};
    if (instr.size()>5) {
        // if
        if (instr[6]=="acc") {
            auto Y = std::stoll(instr[8]);
            do_eval = (instr[7] == ">")?(in > Y):(in < Y);
        }
        else {
            auto Y = std::stoll(instr[8]);
            do_eval = (instr[7] == ">")?(Y > in):(Y < in);
        }
    }
    return do_eval;
}

int64_t eval(int64_t in,instr_t instr) {
    int64_t out{};
    if (instr[2]=="acc") {
        // out = in + X
        auto X = std::stoll(instr[4]);
        out = in + X;
    }
    else {
        // out = X - in
        auto X = std::stoll(instr[2]);
        out = X - in;
    }

    // std::print("\neval({},{}) -> {}",in,instr,out);

    return out;
}

int64_t reval(int64_t out,instr_t instr) {
    int64_t in{};

    auto op = instr[3];
    if (instr[2] == "acc") {
        // out = in + X
        // in = out - X
        auto X = std::stoll(instr[4]);
        in = out -  X;
    }
    else {
        // out = X - in
        // in = X - out
        auto X = std::stoll(instr[2]);
        in = X - out;
    }
    
    return in;

}

using path_t = std::vector<std::string>;
std::tuple<int64_t,path_t> execute(int64_t in,program_t const& program,size_t start=0) {
    int64_t out{in};
    path_t path{};
    for (int i=start;i<program.size();++i) {
        auto instr = program[i];
        auto candidate = eval(in,instr);
        if (do_eval(in,instr)) {
            out = candidate;
            path.push_back(std::to_string(in));
        }
        else {
            path.push_back(std::format("!{}",std::to_string(in)));
        }
        in = out;
    }
    path.push_back(std::to_string(out));
    return std::make_tuple(out,path);
}

namespace p2 {
    // Part 2
    using interval_t = std::tuple<int64_t,int64_t>;
    interval_t make_interval(int64_t begin,int64_t end) {
        const int64_t MAX_VALUE = std::numeric_limits<int64_t>::max() - 100;
        const int64_t MIN_VALUE = std::numeric_limits<int64_t>::min() + 100;
        if (begin < MIN_VALUE or begin > MAX_VALUE) throw std::runtime_error(
            std::format("Out of range begin:{}",begin)
        );
        if (end < MIN_VALUE or end > MAX_VALUE) throw std::runtime_error(
            std::format("Out of range end:{}",end)
        );
        return {begin,end};
    }

    using intervals_t = std::vector<interval_t>;
    void extend_intervals(intervals_t& intervals,int64_t value) {
        // Assume sorted
        bool consumed{false};
        for (auto& interval : intervals) {
            auto& [begin,end] = interval;
            if (value == begin-1) {
                --begin;
                consumed=true;
            }
            else if (value==end) {
                ++end;
                consumed=true;
            }
            else if (begin <= value and value < end) {
                consumed = true;
            }
            if (consumed) break;
        }
        if (not consumed) {
            intervals.push_back({value,value+1});
        }

        // return sorted
        std::ranges::sort(intervals);

        // TODO: Merge (Coalesce?) adjacent intervals

    }

    void print_intervals(intervals_t const& intervals) {
        std::print("\n[");
        for (int i=0;i<intervals.size();++i) {
            auto interval = intervals[i];
            auto [begin,end] = interval;
            std::print("\n  {}[{},{})",(i==0)?" ":",",begin,end);
        }
        std::print("\n]");
    }

        // Test example
std::vector<int> expected{412, 415, 416, 421, 422, 423, 424, 429, 430, 433, 438, 441, 442, 447,
448, 449, 450, 455, 456, 459, 460, 463, 464, 469, 470, 471, 472, 477,
478, 481, 486, 489, 490, 495, 496, 497, 498, 503, 504, 507};


    bool test_0(program_t const& program) {
        std::set<path_t> paths{};
        for (auto in : expected) {
            auto [out,path] = execute(in,program);
            paths.insert(path);
            if (out != 2026) {
                std::print("\nERROR: in:{} produced out:{}",in,out);
                return false;
            }
        }
        std::print("\n{} in produces {} different paths",expected.size(),paths.size());
        using bit_path_t = std::bitset<12>;
        std::vector<bit_path_t> bit_paths;
        for (auto const& path : paths) {
            bit_path_t bit_path{};
            for (int i=0;i<path.size();++i) {
                auto e = path[i];
                bit_path[i] = e.contains("!")?false:true;
            }
            std::print("\n{} {}",bit_path.to_string(),path);
        }
        return false;
    }

    intervals_t eval(intervals_t& in,instr_t const& instr) {
        // TODO: What happens to intervals by the instruction?
        return in;
    }

    bool do_eval(intervals_t& in,instr_t const& instr) {
        // TODO: How can we determine if (what) intervals gets evaluated?
        return false;
    }

    using path_t = std::vector<std::string>;
    intervals_t execute(intervals_t in,program_t const& program,size_t start=0) {
        intervals_t out{};
        path_t path{};
        for (int i=start;i<program.size();++i) {
            std::print("\n\ninstr:{}",i);
            auto instr = program[i];
            std::print("\n  in:{} \n  {}",in,instr);
            auto candidate = eval(in,instr);
            if (do_eval(in,instr)) {
                out = candidate;
                std::print("\n  transformed");
            }
            else {
                out = in;
                std::print("\n  untouched");
            }
            std::print("\n  out:{}",out);
            in = out;

            if (i==0) break; // Explore restricted number of steps
        }
        path.push_back(std::format("{}",out));
        return out;
    } // execute


    bool test_1(program_t const& program) {
        intervals_t in{};
        for (auto value : expected) {
            extend_intervals(in,value);
        }
        print_intervals(in);

        for (uint i=0;i<in.size();++i) {
            auto const& interval = in[i];
            std::print("\n\n{}",interval);
            auto out = execute(intervals_t{interval},program);

            if (i==0) break; // Explore a restricted number of intervals
        }
        return false;
    }


} // p2

int main(int argc,char* argv[]) {
    std::print("\nHello from day 11");
    std::ifstream in{argv[1]};
    auto s = in_to_string(in);
    auto lines = string_to_lines(s);
    int64_t acc{2026};
    program_t program{};
    for (auto line : lines) {
        auto tokens = to_splits_view(line,' ');
        std::vector<std::string> instr{tokens.begin(),tokens.end()};
        program.push_back(instr);
    }

    int part = 2;
    if (part == 1) {
        for (auto const& instr : program) {
            auto candidate = eval(acc,instr);
            if (do_eval(acc,instr)) acc = candidate;
            std::print("\n{} ->  acc:{}",instr,acc);
        }
        std::print("\n\np1:{}",acc);

    }
    else {
        // part 2

        p2::test_1(program);

    }
    
    std::println("\n\nBYE");
    return 0;
}