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

using instr_t = std::vector<std::string>;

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

int64_t execute(int64_t in,std::vector<std::vector<std::string>> const& program,size_t start=0) {
    int64_t out{in};
    for (int i=start;i<program.size();++i) {
        auto instr = program[i];
        auto candidate = eval(in,instr);
        if (do_eval(in,instr)) out = candidate;
        // std::print("\n\t{} ->  acc:{}",instr,acc);
        std::print("\n{}: {} -> {} {}",i,in,out,instr);
        in = out;
    }
    return out;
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
            auto candidate = eval(acc,instr);
            if (do_eval(acc,instr)) acc = candidate;
            std::print("\n{} ->  acc:{}",instr,acc);
        }
        std::print("\n\np1:{}",acc);

    }
    else {
        // part 2
        int64_t out{2026};
        int64_t in{};
        for (int i=program.size()-1;i>=0;--i) {
            auto instr = program[i];
            int off = i-program.size()+1;

            auto candidate = reval(out,instr);
            auto possible = do_eval(candidate,instr);

            std::print("\n{}: {}? <- {}",i,candidate,out);


            // TEST
            auto out_again = eval(candidate,instr);
            if (out_again != out) {
                std::print("\nout:{} vs out_again:{}",out,out_again);
                return 0;
            }

            // check
            auto forward_out = execute(candidate,program,i);
            if (forward_out != 2026) {
                std::print("\nforward_out:{} is not 2026",forward_out);
                return 0;
            }

            if (possible) in = candidate;

            // std::print("\n{:4} out:{:<4} {:<82} -> {} in:{}",off,out,instr,possible,in);
            std::print("\n{}: {} <- {}",i,in,out);

            out = in;

        }

        // check
        std::print("\neval({}) = {}",in,execute(in,program));
    }
    
    std::println("\n\nBYE");
    return 0;
}