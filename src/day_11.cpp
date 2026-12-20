#include <print>
#include <fstream>
#include <string>
#include <tuple>
#include <set>
#include <bitset>
#include <algorithm>
#include <sstream>
#include <numeric>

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

program_t parse(std::istream& in) {
    auto s = in_to_string(in);
    auto lines = string_to_lines(s);
    program_t program{};
    for (auto line : lines) {
        auto tokens = to_splits_view(line,' ');
        std::vector<std::string> instr{tokens.begin(),tokens.end()};
        program.push_back(instr);
    }
    return program;
} // parse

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

    bool not_empty(interval_t const& interval) {
        auto [begin,end] = interval;
        return (begin<end);
    }

    interval_t make_interval(int64_t begin,int64_t end) {
        if (begin > end) throw std::runtime_error(
            std::format("Invalid range [{},{})",begin,end)
        );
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

    // In-place compact intervals to only unique intervals
    void coalesce_intervals(intervals_t& intervals) {

        if (intervals.empty()) return;

        // Assume sorted on begin, then end (See extend functions)

        auto last_unique = intervals.begin(); // working surviving interval

        // Invariant: Everything from intervals.begin() through last_unique
        //            contains the coalesced result so far

        // Iterate merge candidates
        for (auto candidate = last_unique + 1; candidate != intervals.end(); ++candidate) {
            auto& [_, last_unique_end] = *last_unique;
            auto& [candidate_begin, candidate_end] = *candidate;

            // candidate extends?
            if (candidate_begin <= last_unique_end) {
                // Yes (extend to largest end)
                last_unique_end = std::max(last_unique_end, candidate_end);
            }
            else {
                // No (use candidate as next last unique)
                ++last_unique;
                // assign
                *last_unique = *candidate;
            }
        }

        // Erase unconsumed candidate tail
        intervals.erase(last_unique+1, intervals.end());
    } // coalesce_intervals

    void extend_intervals(intervals_t& intervals, interval_t new_interval) {
        if (not_empty(new_interval)) {
            // Tuple begin,end lexicographical order makes lower_bound work as we want
            auto iter = std::ranges::lower_bound(
                intervals
                ,new_interval
            );
            intervals.insert(iter,new_interval);
            coalesce_intervals(intervals);
        }
    }

    void extend_intervals(intervals_t& intervals, int64_t new_value) {
        return extend_intervals(
             intervals
            ,make_interval(new_value,new_value+1)
        );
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

    intervals_t eval(intervals_t const& in,instr_t const& instr) {
        intervals_t result = in;
        for (auto& interval : result) {
            // trust all intervals non-empty
            auto& [begin,end] = interval;
            begin = ::eval(begin,instr);
            end = ::eval(end,instr);
            if (begin > end) {
                // Try pivot around zero
                // positive: [10,20) -> [-10,-20) 
                // Should be elements -19,-18,-17,...,-10 = [-19,-9)
                // Negative: [-19,-9) -> [19,9)
                // Should be elements 10,11,...19 = [10,20)
                // So swap and add one in both ends AFTER swap?

                std::swap(begin,end);
                ++begin;
                ++end;
            }
        }

        std::ranges::sort(result);

        return result;
    }

    intervals_t reval(intervals_t const& out,instr_t const& instr) {
        intervals_t result = out;
        for (auto& interval : result) {
            // trust all intervals non-empty
            auto& [begin,end] = interval;
            begin = ::reval(begin,instr);
            end = ::reval(end,instr);
            if (begin > end) {
                // Try pivot around zero
                // positive: [10,20) -> [-10,-20) 
                // Should be elements -19,-18,-17,...,-10 = [-19,-9)
                // Negative: [-19,-9) -> [19,9)
                // Should be elements 10,11,...19 = [10,20)
                // So swap and add one in both ends AFTER swap?

                std::swap(begin,end);
                ++begin;
                ++end;
            }
        }
        std::ranges::sort(result);

        return result;
    }

    // tuple to_modify,untouched
    std::tuple<intervals_t,intervals_t> to_split(intervals_t const& in,instr_t const& instr) {

        intervals_t to_modify{};
        intervals_t untouched{};

        if (instr.size() <= 5) return {in,{}}; // No condition

        {
            intervals_t lower{};
            intervals_t upper{};

            //  5  6  7  8  
            // if acc op Y
            int64_t Y = stoll(instr[8]);
            char op = instr[7][0];
            for (auto const& interval : in) {
                auto const& [begin,end] = interval;

                // interval [10,20) Y=20 ALL 10..19 is in lower
                if (end <= Y) lower.push_back(interval);
                else if (begin > Y) upper.push_back(interval);
                else {
                    // begin <= Y and Y < end
                    if (op == '<') {
                        // Y excluded in lower, included in upper
                        // Makes to_modify exclude Y
                        if (begin < Y) lower.push_back(make_interval(begin,Y)); // Exclude Y
                        if (Y < end) upper.push_back(make_interval(Y,end)); // Include Y
                    }
                    else {
                        // Y INCLUDED in lower, EXCLUDED in upper
                        // Makes swap correctly have to_modify exclude Y
                        if (begin < Y+1) lower.push_back(make_interval(begin,Y+1)); // Include Y
                        if (Y+1 < end) upper.push_back(make_interval(Y+1,end)); // Exclude Y
                    }
                }
            }

            to_modify = std::move(lower);
            untouched = std::move(upper);
            if (op == '>') std::swap(to_modify,untouched);

        }

        return {to_modify,untouched};
    } // to_split

    intervals_t execute(intervals_t in,instr_t const& instr,size_t start=0) {
        std::print("\n  in:{} \n  {}",in,instr);

        auto [to_modify,untouched] = to_split(in,instr);
        std::print("\n  untouched:{}\n  to_modify:{}",untouched,to_modify);
        auto out = eval(to_modify,instr);
        std::print("\n  eval:{}",out);
        for (auto const& interval : untouched) {
            extend_intervals(out,interval);
        }

        std::print("\n  out:{}",out);
        return out;
    };

    intervals_t rexecute(intervals_t const& out,instr_t const& instr) {
        // std::print("\n  out:{} \n  {}",out,instr);
        // 1. firs reverse eval all wanted out
        auto candidate_in = reval(out,instr);
        // std::print("\n  reval:{}",candidate_in);
        // Then split to get what actually would be modified
        auto [to_modify,_1] = to_split(candidate_in,instr);
        // Then split the out we wnt to pass through
        auto [_2,untouched] = to_split(out,instr);
        // std::print("\n  untouched:{}\n  to_modify:{}",untouched,to_modify);
        // Assemble the in we need
        auto in = to_modify;
        for (auto const& interval : untouched) {
            extend_intervals(in,interval);
        }
        // std::print("\n  in:{}",in);
        return in;
    }


    using path_t = std::vector<std::string>;
    intervals_t execute(intervals_t in,program_t const& program,size_t start=0) {
        intervals_t out{};
        path_t path{};
        for (int i=start;i<program.size();++i) {
            std::print("\n\ninstr:{}",i);
            auto instr = program[i];
            out = execute(in,instr);
            in = out;

            // if (i==1) break; // Explore restricted number of steps
        }
        path.push_back(std::format("{}",out));
        return out;
    } // execute


    bool test_1(program_t const& program) {
        bool result{false};
        intervals_t in{};
        for (auto value : expected) {
            extend_intervals(in,value);
        }
        print_intervals(in);

        for (uint i=0;i<in.size();++i) {
            result = false;
            if (i<in.size()) {
                auto const& interval = in[i];
                std::print("\n\n{}",interval);
                auto out = execute(intervals_t{interval},program);
                std::print("\nfinal:{}",out);
                std::set<int64_t> outs{};
                for (auto interval : out) {
                    auto [begin,end] = interval;
                    for (auto i=begin;i<end;++i) outs.insert(i);
                }
                if (outs.size() == 0) break;
                if (outs.size() > 1) break;
                if (not outs.contains(2026)) break;
                result = true;
            }
        }
        if (result) {
            // Run program on all intervals at once!
            auto out = execute(in,program);
            std::set<int64_t> outs{};
            for (auto interval : out) {
                auto [begin,end] = interval;
                for (auto i=begin;i<end;++i) outs.insert(i);
            }
            result = result and (outs.size() == 1);
            result = result and (outs.contains(2026));

        }
        return result;
    }

    bool test_2() {
        bool result{true};
        if (result) {
            // ERROR in step 7
            // in:[(2380, 2381)] 
            //   ["acc", "=", "acc", "+", "1", "if", "acc", ">", "2380"]
            //   [(2381, 2381)],[(2380, 2381)]
            //   [(2382, 2382)]
            //   out:[(2380, 2381), (2382, 2382)]
            instr_t instr{
                "acc", "=", "acc", "+", "1", "if", "acc", ">", "2380"                
            };   
            intervals_t in{
                 {2380,2381}
            };
            auto out = execute(in,instr);
            result = out == in;

        }
        if (result) {
            // Error in reverse eval step 8
            //   out:[(2384, 2386)] 
            //   ["acc", "=", "4765", "-", "acc", "if", "acc", "<", "2382"]
            //   reval:[(2380, 2382)]
            //   untouched:[(2384, 2386)]
            //   to_modify:[(2380, 2382)]
            //   in:[(2380, 2382), (2384, 2386)]
            // 8 in:[(2380, 2382), (2384, 2386)] vs [(2380, 2381), (2384, 2386)]
            instr_t instr{
                "acc", "=", "4765", "-", "acc", "if", "acc", "<", "2382"
            };   
            intervals_t in{
                 {2380,2382}
            };
            std::print("\n\nin:{}",in);
            auto [to_modify,untouched] = to_split(in, instr);
            std::print("\nto_modify:{} untouched:{}",to_modify,untouched);

        }
        return result;
    } // test_2

    bool test_3(program_t const& program) {
        bool result{};

        intervals_t in{};
        for (auto value : expected) {
            extend_intervals(in,value);
        }

        // Run forward to register intermediate results
        std::vector<intervals_t> expected_in{};
        expected_in.push_back(in);
        for (auto const& instr : program) {
            auto out = execute(in,instr);
            expected_in.push_back(out);
            in = out;
        }

        // log intermediate
        for (uint i=0;i<expected_in.size();++i) {
            std::print("\n{} {}",i,expected_in[i]);
        }

        // Now execute in reverse (recreate each in all the way back to the initial in)
        auto out = expected_in.back();
        for (int i = program.size()-1;i>=0;--i) {
            auto expected = expected_in[i];

            auto instr = program[i];
            auto in = rexecute(out,instr);

            std::print("\n{} vs {}",i,expected);

            // Our in is sufficient if we can NOT extend it with expected.
            bool sufficient{};
            {
                intervals_t covered = in;
                for (auto const& required : expected) {
                    extend_intervals(covered,required);
                }
                sufficient = (covered == in);
            }
            if (not sufficient) {
                std::print("\n  ==> not sufficient");
                break;
            }

            out = in;
        }

        return result;
    }

    size_t solve(program_t program) {
        intervals_t in{};
        // Now execute in reverse (recreate each in all the way back to the initial in)
        intervals_t out{{2026,2027}};
        for (int i = program.size()-1;i>=0;--i) {
            std::print("\n{}",i);
            auto instr = program[i];
            in = rexecute(out,instr);
            out = in;
        }
        size_t result = std::accumulate(
             in.begin()
            ,in.end()
            ,size_t{}
            ,[](auto acc,auto const& interval){
                auto [begin,end] = interval;
                acc += end-begin;
                return acc;
            }
        );
        return result;
    }

} // p2

int main(int argc,char* argv[]) {
    std::print("\nHello from day 11");
    std::ifstream in{argv[1]};
    auto program = parse(in);
    int64_t acc{2026};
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

        // std::print("\n{}",p2::test_1(program));
        // std::print("\n{}",p2::test_2());
        // std::print("\np2::test_3:{}",p2::test_3(program));

        std::print("\np2:{}",p2::solve(program));
    }
    
    std::println("\n\nBYE");
    return 0;
}