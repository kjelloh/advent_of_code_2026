#include <print>
#include <fstream>
#include <map>
#include <set>
#include <numeric>

#include "in_to_string.cpp"
#include "string_to_lines.cpp"
#include "to_sections_view.cpp"

int main(int argc,char* argv[]) {
    std::ifstream in{argv[1]};
    auto s = in_to_string(in);
    auto lines = string_to_lines(s);
    auto sections = to_sections_view(lines);

    auto solve_region = [](auto section) -> size_t {

        std::vector<std::string> region{};
        for (auto const& row : section) {
            region.push_back(std::string(row));
        }

        using vec_t = std::pair<int,int>;
        std::vector<vec_t> shelters{};
        std::vector<vec_t> robots{};
        for (uint r=0;r<region.size();++r) {
            for (uint c=0;c<region[0].size();++c) {
                if (region[r][c] == '@') shelters.push_back(std::make_pair(r,c));
                if (region[r][c] == 'S') robots.push_back(std::make_pair(r,c));
            }
        }
        std::print("\n{} {}",shelters,robots);

        // Dijkstra
        auto start = robots[2];
        auto end = shelters[2];

        auto solve_robot = [&region](vec_t start,vec_t end) -> size_t {

            auto const X = region.size();
            auto const Y = region[0].size();

            size_t result{};
            // ---
            std::print("\n{} -> {}",start,end);
            std::map<vec_t,std::tuple<size_t,vec_t>> tracked{}; // dijkstra pos -> distance,prev
            tracked[start] = std::make_tuple(
                std::numeric_limits<size_t>::max()
                ,vec_t{}
            );
            using state_t = std::tuple<vec_t,size_t>; // pos,distance
            std::deque<state_t> q{};
            q.push_back(std::make_tuple(start,0)); // at start traveled 0 steps
            std::set<vec_t> visited{};
            std::vector<vec_t> dps {
                {-1,0} // up
                ,{0,1} // right
                ,{1,0} // down
                ,{0,-1} // left
            };
            while (q.size() > 0) {
                auto current = q.front();
                q.pop_front();

                std::print("\n{}",current);

                auto [at,distance] = current;

                // There?
                if (at == end) {
                    result = distance;
                    std::print("\nEND {}",current);
                    break;
                }

                // visited?
                if (visited.contains(at)) continue;
                visited.insert(at);

                // Explore
                auto [x,y] = at;
                for (auto dp : dps) {
                    auto [dx,dy] = dp;
                    auto nx = x+dx;
                    auto ny = y+dy;

                    // Bounds (redundant? Bounded by '#')
                    if (nx > X) continue;
                    if (ny>Y) continue;
                    if (nx < 0) continue;
                    if (ny < 0) continue;

                    auto next = std::make_pair(nx,ny);

                    // obstacle
                    auto ch = region[nx][ny];
                    if (ch=='#') continue;

                    // expand tracked
                    if (not tracked.contains(next)) {
                        // init
                        tracked[next] = std::make_tuple(
                            std::numeric_limits<size_t>::max() 
                            ,vec_t{}
                        );
                    }

                    // Better?
                    auto& entry = tracked[next];
                    auto& [best,prev] = entry; // refs for in-place mutation below
                    if (distance < best) {
                        best = distance; // mutate ref
                        prev = at; // mutate ref

                        std::print("\n{} <- {} tracked:{}",next,at,entry);

                        // Explore
                        q.push_back({
                            next
                            ,distance+1
                        });

                    }
                }        
            }

            if (false) {
                // path
                std::vector<vec_t> path{};
                size_t count{};
                for (vec_t pos = end;pos != start;pos = std::get<1>(tracked[pos])) {
                    path.push_back(pos);
                    std::print("\npath:{}",path);
                    // if (++count > 2) break;
                }
            }

            return result;

        }; // solve_robot

        size_t result{};

        for (int i=0;i<robots.size();++i) {
            auto start = robots[i];
            auto end = shelters[i];
            auto best = solve_robot(start,end);
            result += best;
            std::print("\nbest:{} -> result:{}",best,result);

        }

        std::print("\n\nresult:{}",result);

        return result;
    }; // solve_region

    std::vector<size_t> results{};

    for (auto const& section : sections) {
        results.push_back(solve_region(section));
    }

    auto answer = std::accumulate(
         results.begin()
        ,results.end()
        ,size_t{1}
        ,[](auto acc, auto x){
            acc *= x;
            return acc;
        }
    );

    std::print("\n\nanswer:{}",answer);

    return 0;
}