#include <string> // std::getline,
#include <print>
#include <sstream>
#include <fstream>
#include <algorithm>
#include <map>
#include <numeric>
#include <chrono>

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

// Inspired by https://cppreference.com/cpp/chrono#Duration
class Timer {
public:
private:

}; // Timer

void solve_for(std::istream& in) {
    size_t result{};
    auto ids = in_to_tokens(in);
    std::print("\nids:{}",ids);

    // Produce a histogram
    std::map<int,size_t> histogram{};
    {
        std::println("");

        const auto start{std::chrono::steady_clock::now()};

        for (auto id : ids) {
            auto int_id = std::stoi(std::string(id));
            ++histogram[int_id];
        }

        const auto finish{std::chrono::steady_clock::now()};
        const auto elapsed{finish - start};

        std::print("\nhistogram:{}",histogram);
        std::print("\ncomputed in:{}",elapsed);

    }

    // Pick the thre most and three least common idnetifiers
    {

        std::println("");

        const auto start{std::chrono::steady_clock::now()};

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

        const auto finish{std::chrono::steady_clock::now()};
        const auto elapsed{finish - start};

        std::print("\np1={}\np2={}",p1,p2);
        std::print("\ncomputed in:{}",elapsed);

    } // anonymous namespace

    // Try at more efficient pick
    if (true) {

        std::println("");

        const auto start{std::chrono::steady_clock::now()};

        // Alternative picking nth element (avoid sorting the whole candiadte list)
        // Also std::accumulate to perform the product
        // Cumbersome and quite obscure?

        std::vector<std::pair<int,size_t>> selected(histogram.begin(),histogram.end());

        std::nth_element(
            selected.begin()
            ,selected.begin() + 3
            ,selected.end()
            ,[](auto const& lhs,auto const& rhs){
                return (lhs.second > rhs.second);
            }
        );
        std::print("\nmost common {} {} {}",selected[0],selected[1],selected[2]);
        auto p1 = std::accumulate(selected.begin(),selected.begin()+3,size_t{1},[](auto acc,auto entry){
            acc = acc * entry.first;
            return acc;
        });

        std::nth_element(
            selected.begin()
            ,selected.begin() + 3
            ,selected.end()
            ,[](auto const& lhs,auto const& rhs){
                return (lhs.second < rhs.second);
            }
        );
        std::print("\nleast common {} {} {}",selected[0],selected[1],selected[2]);
        auto p2 = std::accumulate(selected.begin(),selected.begin()+3,size_t{1},[](auto acc,auto entry){
            acc = acc * entry.first;
            return acc;
        });


        const auto finish{std::chrono::steady_clock::now()};
        const auto elapsed{finish - start};

        std::print("\np1={}\np2={}",p1,p2);
        std::print("\ncomputed in:{}",elapsed);
    } // anonymous namespace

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