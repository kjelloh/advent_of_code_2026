#include <string> // std::getline,
#include <print>
#include <sstream>
#include <fstream>
#include <algorithm>
#include <map>

auto in_0 = R"(57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76)";

#include "in_to_string.cpp"
#include "string_to_lines.cpp"

size_t p2(std::string_view in_str) {
    size_t result{};
    auto ids = string_to_lines(in_str);
    std::map<int,size_t> histogram{};
    for (auto id : ids) {
        auto int_id = std::stoi(std::string(id));
        std::print(" {}",int_id);
        ++histogram[int_id];
    }
    std::vector<std::pair<int,size_t>> sorted(histogram.begin(),histogram.end());
    std::sort(
         sorted.begin()
        ,sorted.end()
        ,[](auto const& lhs,auto const& rhs){
            return (lhs.second < rhs.second);
        }
    );
    std::print("\n{} {} {}",sorted[0],sorted[1],sorted[2]);
    result = sorted[0].first * sorted[1].first * sorted[2].first;
    return result;
}

int main(int argc,char* argv[]) {
    std::size_t result{};
    std::print("Hello from day_1");
    try {
        if (argc > 1) {
            auto file = argv[1];
            std::fstream in{file};
            auto const in_str = in_to_string(in);
            result = p2(in_str);
        }
        else {
            std::istringstream in{in_0};
            auto const in_str = in_to_string(in);
            result = p2(in_str);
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