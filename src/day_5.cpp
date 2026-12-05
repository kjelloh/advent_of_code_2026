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
#include "to_split_view.cpp"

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

    std::string display_string() {
        if (m_display_string.size()==0) return "0";
        return m_display_string;
    }
    size_t display_value_as_decimal() {
        size_t result{};
        std::istringstream iss{this->m_display_string};
        iss >> std::dec >> result;
        return result;
    }

private:

    std::string m_display_string{};

    Microwave on_digit(char digit) {
        auto x = static_cast<size_t>(digit - '0'); 
        // No. Ignore mode. Just add the digit as-is.
        // if (this->m_in_octal_mode and x>7) throw std::format("on_digit({}) in octal mode",x);
        this->m_display_string += digit;
        std::print(" => {}",display_string());
        return Microwave{*this};
    }
    Microwave on_multiply(char digit) {
        auto x = static_cast<size_t>(digit - '0'); 
        // No! Always Treat display value and digit as decimal
        // if (this->m_in_octal_mode and x>7) throw std::format("on_multiply({}) in octal mode",x);
        auto y = this->display_value_as_decimal() * x;
        m_display_string = std::to_string(y);
        std::print(" => {}",display_string());
        return Microwave{*this};
    }
    Microwave on_divide(char digit) {
        auto x = static_cast<size_t>(digit - '0'); 
        // No! Always Treat display value and digit as decimal
        // if (this->m_in_octal_mode and x>7) throw std::format("on_multiply({}) in octal mode",x);
        auto y = this->display_value_as_decimal() / x;
        m_display_string = std::to_string(y);
        std::print(" => {}",display_string());
        return Microwave{*this};
    }
    Microwave on_replace(char lhs,char rhs) {
        for (size_t i=0;i<m_display_string.size();++i) {
            if (m_display_string[i]==lhs) m_display_string[i] = rhs;
        }
        std::print(" => {}",display_string());
        return Microwave{*this};
    }
    Microwave on_toggle_oct() {
        // Treat current display value as decimal but transform to octal representation!

        auto decimal_value = this->display_value_as_decimal();
        std::ostringstream oss{};
        oss << std::oct << decimal_value;
        m_display_string = oss.str();

        std::print(" => {}",this->display_string());
        return Microwave{*this};
    }
    Microwave on_backspace() {
        if (m_display_string.size()>0) m_display_string.resize(m_display_string.size()-1);
        return Microwave{*this};
    }

};

std::optional<std::string> eval(std::vector<std::string_view> button_views) {
    std::optional<std::string> result{};

    Microwave mv{};
    try {
        for (auto button_view : button_views) {
            mv = mv.on_button_text(button_view);
        }
        auto display_string = mv.display_string();
        std::print("\n==> {}",display_string);
        result = display_string;
    }
    catch (...) {}

    return result;
}

std::vector<std::string_view> to_buttons_view(std::string_view line) {
    std::vector<std::string_view> button_texts{};

    auto tokens = to_tokens_view(line);
    std::print("\nbuttons:{}",tokens);

    for (auto token : tokens) {
        std::print("\n\tbutton:{}",token);

        auto button_text = token.substr(1,token.size()-2);
        button_texts.push_back(button_text);

        std::print(" text:'{}'",button_text);
    }
    return button_texts;
}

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
            std::print("\ntake:{}",take);
            Microwave mv{};
            try {
                mv = mv.on_button_text(button_texts[0]);
                mv = mv.on_button_text(button_texts[1]);
                mv = mv.on_button_text(button_texts[2]);
                auto decimal_value = mv.display_value_as_decimal();
                std::print("\n==> {}",decimal_value);
                seen.insert(decimal_value);
            }
            catch (...) {
                std::print("\n==> Invalid");
            }
        } while (std::next_permutation(button_texts.begin(),button_texts.end()));

        result = std::accumulate(
             seen.begin()
            ,seen.end()
            ,size_t{0}
            ,[](auto acc,auto const& entry){
                acc += entry;
                return acc;
            }
        );
    }

    std::print("\nresult:{}",result);
}

std::vector<std::string_view> to_encloseds_views(char lsh,std::string_view entry,char rhs) {
    std::vector<std::string_view> result{};
    size_t first{0};
    bool is_inside{false};
    for (size_t i=0;i<entry.size();++i) {
        char ch = entry[i];
        if (not is_inside) {
            if (ch == '[') {
                is_inside = true;
                first = i+1;
                continue;
            }
        }
        else {
            if (ch == ']') {
                is_inside = false;
                result.push_back(std::string_view{&entry[first],i-first});
                continue;
            }

        }
    }
    return result;
}

void test() {
    std::print("\nTEST!");
    auto expected_doc = R"(0: (no buttons pushed)
1: [9][oct][bksp]
2: [9][/2][/2]
4: [9][/2]
5: [9][oct][/2]
8: [9][*9][bksp]
9: [9]
11: [9][oct]
13: [9][oct][oct]
36: [9][/2][*9]
40: [9][*9][/2]
49: [9][9][/2]
81: [9][*9]
89: [9][*9][1->9]
99: [9][9]
119: [9][oct][9]
121: [9][*9][oct]
143: [9][9][oct]
729: [9][*9][*9]
819: [9][*9][9]
891: [9][9][*9]
999: [9][9][9])";

    std::istringstream iss{expected_doc};
    auto s = in_to_string(iss);
    auto lines = string_to_lines(s);

    std::vector<std::string> display_values{};
    for (auto line : lines) {
        auto lhs_rhs = to_split_view(line,':');
        std::print("\n{}",lhs_rhs);
        auto [lhs,rhs] = lhs_rhs;
        auto buttons_view = to_encloseds_views('[',rhs,']');
        std::print("\nbuttons:{}",buttons_view);
        auto maybe_result = eval(buttons_view);
        if (maybe_result) {
            if (maybe_result.value() == lhs) {
                std::print(" PASSED");
                display_values.push_back(maybe_result.value());
            }
            else {
                std::print(" FAILED {} != {}",maybe_result.value(),lhs);
            }
        }
        else {
            std::print(" FAILED nullopt != {}",lhs);
        }
    }
    std::print("\nTESTS {} of {}",display_values.size(),lines.size());
    auto result = std::accumulate(
         display_values.begin()
        ,display_values.end()
        ,size_t{0}
        ,[](auto acc,auto const& entry){
            acc += std::stoi(entry);
            return acc;
        }        
    );
    std::print("\nresult:{}",result);
    std::print("\nTEST END!");
}

int main(int argc,char* argv[]) {
    std::print("Hello from day {}",DAY);
    try {

        test();
        return 0;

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
        std::print("\nEXCEPTION:{}",s);
    }
    catch (...) {
        std::print("ERROR: General Exception caught");
    }
    std::print("\nBYE!");
    return 0;
}