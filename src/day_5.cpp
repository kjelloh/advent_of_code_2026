#define DAY "day 5"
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
#include "to_tokens_view.cpp"

std::vector<std::string> test_in = {
R"([9] [*9] [/2] [1->9] [oct] [bksp])"
};

class Microwave {
public:
private:
};

void solve_for(int part,std::istream& in) {
    size_t result{};
    auto in_str = in_to_string(in);
    std::print("\nsolve_for p{}\n{}",part,in_str);
    auto lines = string_to_lines(in_str);

    for (auto line : lines) {
        auto tokens = to_tokens_view(line);
        std::print("\nbuttons:{}",tokens);

        for (auto token : tokens) {
            std::print("\n\tbutton:{}",token);

            auto button_text = token.substr(1,token.size()-2);

            std::print(" text:'{}'",button_text);

            if (button_text.contains("->")) {
                auto src_digit = button_text[0];
                auto target_digit = button_text[3];
                std::print(" REPLACE {} with {}",src_digit,target_digit);
            }
            else if (button_text.contains("oct")) {
                std::print(" Toggle Oct");
            }
            else if (button_text.contains("bksp")) {
                std::print(" Back space");
            }
            else if (button_text.contains("*")) {
                auto factor_digit = button_text[1];
                std::print(" Multiply with {}",factor_digit);
            }
            else if (button_text.contains("/")) {
                auto denom_digit = button_text[1];
                std::print(" Divide by {}",denom_digit);
            }
            else {
                auto digit = button_text[0];
                std::print(" A digit {}",digit);
            }

        }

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