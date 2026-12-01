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

#include "in_to_tokens.cpp"

void solve_for(std::istream& in) {
    size_t result{};
    auto ids = in_to_tokens(in);
    std::print("\nids:{}",ids);
    std::map<int,size_t> histogram{};
    for (auto id : ids) {
        auto int_id = std::stoi(std::string(id));
        ++histogram[int_id];
    }
    std::print("\nhistogram:{}",histogram);

    std::vector<std::pair<int,size_t>> sorted(histogram.begin(),histogram.end());
    std::sort(
         sorted.begin()
        ,sorted.end()
        ,[](auto const& lhs,auto const& rhs){
            return (lhs.second < rhs.second);
        }
    );
    auto id_count = sorted.size();
    std::print("\nmost common {} {} {}",sorted[id_count-1],sorted[id_count-2],sorted[id_count-3]);
    std::print("\nleast common {} {} {}",sorted[0],sorted[1],sorted[2]);
    auto p1 = sorted[id_count-1].first * sorted[id_count-2].first * sorted[id_count-3].first;
    auto p2 = sorted[0].first * sorted[1].first * sorted[2].first;
    std::print("\np1={}\np2={}",p1,p2);
}

int main(int argc,char* argv[]) {
    std::print("Hello from day_1");
    try {
        if (argc > 1) {
            auto file = argv[1];
            std::fstream in{file};
            solve_for(in);
        }
        else {
            std::istringstream in{in_0};
            solve_for(in);
        }
    }
    catch (std::string const& s) {
        std::print("\n{}",s);
    }
    catch (...) {
        std::print("ERROR: General Exception cought");
    }
    std::print("\nBYE!");
    return 0;
}