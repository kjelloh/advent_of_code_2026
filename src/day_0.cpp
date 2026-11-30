#include <string> // std::getline,
#include <print>
#include <sstream>
#include <fstream>
#include <algorithm>
#include <set>

auto in_0 = R"()";

#include "in_to_string.cpp"

size_t p1(std::string_view in_str) {
    size_t result{};
    return result;
}

int main(int argc,char* argv[]) {
    std::size_t result{};
    std::print("Hello from day_0");
    try {
        if (argc > 1) {
            auto file = argv[1];
            std::fstream in{file};
            auto const in_str = in_to_string(in);
            result = p1(in_str);
        }
        else {
            std::istringstream in{in_0};
            auto const in_str = in_to_string(in);
            result = p1(in_str);
        }
    }
    catch (std::string const& s) {
        std::print("\n{}",s);
    }
    catch (...) {
        std::print("ERROR: General Exception cought");
    }
    std::print("\n\nresult:{}",result);
    return 0;
}