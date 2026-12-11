#include <print>
#include <fstream>
#include <string>
#include <tuple>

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


int64_t eval(int64_t acc,auto instr) {
    auto op = instr[3];
    bool do_eval{true};
    if (instr.size()>5) {
        // if
        if (instr[6]=="acc") {
            auto rhs = std::stoll(instr[8]);
            do_eval = (instr[7] == ">")?(acc > rhs):(acc < rhs);
        }
        else {
            auto lhs = std::stoll(instr[8]);
            do_eval = (instr[7] == ">")?(lhs > acc):(lhs<acc);
        }
    }

    if (not do_eval) return acc;


    if (instr[2]=="acc") {
        auto rhs = std::stoll(instr[4]);
        acc = (instr[3] == "+")?acc+rhs:acc-rhs;
    }
    else {
        auto lhs = std::stoll(instr[2]);
        acc = (instr[3] == "+")?lhs+acc:lhs-acc;
    }

    return acc;
}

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
std::tuple<instr_t,int64_t> reval(int64_t out,instr_t instr) {
    int64_t in{};

    auto rinstr = instr; // reverse instruction

    auto op = instr[3];
    if (instr[2] == "acc") {
        // acc = acc + -359 (out = in + rhs)
        auto rhs = std::stoll(instr[4]);
        // in = out - rhs
        auto rop = (op=="+")?"-":"+";
        rinstr[3] = rop;
        rinstr[4] = std::to_string(rhs);
        return std::make_tuple(rinstr,eval(out,rinstr));
    }
    else {

    }

    
    in = out-1; // Dummy
    return std::make_tuple(instr,in);

}

int main(int argc,char* argv[]) {
    std::print("\nHello from day 11");
    std::ifstream in{argv[1]};
    auto s = in_to_string(in);
    auto lines = string_to_lines(s);
    int64_t acc{2026};
    std::vector<std::vector<std::string>> program{};
    for (auto line : lines) {
        auto tokens = to_splits_view(line,' ');
        std::vector<std::string> instr{tokens.begin(),tokens.end()};
        program.push_back(instr);
    }

    int part = 2;
    if (part == 1) {
        for (auto const& instr : program) {
            acc = eval(acc,instr);
            std::print("\n{} ->  acc:{}",instr,acc);
        }
    }
    else {
        int64_t out{2026};
        int64_t in{};
        for (int i=program.size()-1;i>=0;--i) {
            auto instr = program[i];
            int off = i-program.size()+1;
            std::print("\n{:4} out:{:<4} {:<82}",off,out,instr,in);
            auto [rinstr,in] = reval(out,instr);
            std::print("\n{:4} {:<8} {:<82} -> in:{}",off,"",rinstr,in);
            out = in;
        }
    }
    
    std::print("\n\nacc:{}",acc);
    std::println("\n\nBYE");
    return 0;
}