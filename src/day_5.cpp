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

    Microwave on_button_text(std::string_view button_text) {
        if (button_text.contains("->")) {
            auto src_digit = button_text[0];
            auto target_digit = button_text[3];
            std::print("\nREPLACE {} with {}",src_digit,target_digit);
            return this->on_replace(src_digit,target_digit);
        }
        else if (button_text.contains("oct")) {
            std::print("\nToggle Oct");
            return this->on_toggle_oct();
        }
        else if (button_text.contains("bksp")) {
            std::print("\nBack space");
            return this->on_backspace();
        }
        else if (button_text.contains("*")) {
            auto factor_digit = button_text[1];
            std::print("\nMultiply with {}",factor_digit);
            return this->on_multiply(factor_digit);
        }
        else if (button_text.contains("/")) {
            auto denom_digit = button_text[1];
            std::print("\nDivide by {}",denom_digit);
            return this->on_divide(denom_digit);
        }
        else {
            auto digit = button_text[0];
            std::print("\nA digit {}",digit);
            return this->on_digit(digit);
        }
        return Microwave{*this}; // fallback
    }

    size_t display_value() {return m_value;}

private:

    size_t m_value{};

    Microwave on_digit(char digit) {
        return Microwave{*this};
    }
    Microwave on_multiply(char digit) {
        return Microwave{*this};
    }
    Microwave on_divide(char digit) {
        return Microwave{*this};
    }
    Microwave on_replace(char lhs,char rhs) {
        return Microwave{*this};
    }
    Microwave on_toggle_oct() {
        return Microwave{*this};
    }
    Microwave on_backspace() {
        return Microwave{*this};
    }

};

void solve_for(int part,std::istream& in) {
    size_t result{};
    auto in_str = in_to_string(in);
    std::print("\nsolve_for p{}\n{}",part,in_str);
    auto lines = string_to_lines(in_str);

    for (auto line : lines) {
        auto tokens = to_tokens_view(line);
        std::print("\nbuttons:{}",tokens);

        std::vector<std::string_view> button_texts{};

        for (auto token : tokens) {
            std::print("\n\tbutton:{}",token);

            auto button_text = token.substr(1,token.size()-2);
            button_texts.push_back(button_text);

            std::print(" text:'{}'",button_text);
        }

        std::set<size_t> seen{};
        // Try all permutations of three
        size_t take{};
        std::sort(button_texts.begin(),button_texts.end());
        do {
            std::print("\ntake:{}",++take);
            Microwave mv{};
            mv = mv.on_button_text(button_texts[0]);
            mv = mv.on_button_text(button_texts[1]);
            mv = mv.on_button_text(button_texts[2]);
            seen.insert(mv.display_value());
        } while (std::next_permutation(button_texts.begin(),button_texts.end()));

        result = seen.size();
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