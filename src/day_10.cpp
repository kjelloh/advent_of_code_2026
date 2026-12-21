#include <print>
#include <fstream>
#include <map>
#include <set>
#include <numeric>

#include "in_to_string.cpp"
#include "string_to_lines.cpp"
#include "to_sections_view.cpp"

using vec_t = std::pair<int,int>;

const std::vector<vec_t> DPS {
    {0,-1} // left
    ,{1,0} // down
    ,{-1,0} // up
    ,{0,1} // right
};

namespace part1 {

    auto solve_robot = [](auto const& region,vec_t start,vec_t end) -> size_t {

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
            for (auto dp : DPS) {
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
                    q.push_front({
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

} // part1

namespace part2 {

    using vecs_t = std::vector<vec_t>;

    auto vecs_neighbors = [](auto const& region,vecs_t at) -> std::vector<vecs_t> {
        std::vector<vecs_t> result{};

        // explore steps
        for (auto step : DPS) {
            auto [dx,dy] = step;

            auto next = at; // default no step possible

            // step those possible
            for (int i=0;i<at.size();++i) {

                auto [x,y] = at[i];

                auto nx = x+dx;
                auto ny = y+dy;

                auto ch = region[nx][ny];

                if (ch == '#') continue;

                // valid step candidate from at[i]
                next[i] = std::make_pair(nx,ny);

            }

            if (next != at) result.push_back(next); // a step was possible

        }

        // std::print("\nnext:{}",result);

        return result;
    }; // vecs_neighbors

    auto solve_robots = [](auto const& region,vecs_t robots,vecs_t shelters) -> size_t {
        size_t best{std::numeric_limits<size_t>::max()};

        auto const X = region.size();
        auto const Y = region[0].size();

        auto start = robots;
        auto end = shelters;

        bool found{false};

        for (size_t max_path_length=5;not found;++max_path_length) {

            std::print("\ntry:{} {} -> {} on {} x {}",max_path_length, start,end,X,Y);
            std::map<vecs_t,std::tuple<size_t,vecs_t>> tracked{}; // dijkstra pos -> distance,prev
            tracked[start] = std::make_tuple(
                std::numeric_limits<size_t>::max()
                ,vecs_t{}
            );
            using state_t = std::tuple<vecs_t,size_t>; // pos,distance

            auto vec_diff = [](vec_t lhs,vec_t rhs){
                return (lhs.first - rhs.first) + (lhs.second - rhs.second);
            };

            // Create a 'pull' for the priority queue
            auto gravity = [vec_diff,&end](state_t const& lhs,state_t const& rhs) -> bool {
                auto [lhs_pos,lhs_dist] = lhs;
                auto [rhs_pos,rhs_dist] = rhs;
                size_t lhs_heuristic{};
                size_t rhs_heuristic{};
                for (uint i=0;i<end.size();++i) {
                    lhs_heuristic += vec_diff(end[i],lhs_pos[i]);
                    rhs_heuristic += vec_diff(end[i],rhs_pos[i]);
                }
                return lhs < rhs;
            };
            using unvisited_t = std::vector<state_t>;
            std::priority_queue<state_t,unvisited_t,decltype(gravity)> q(gravity);
            
            q.push(std::make_tuple(start,0)); // at start traveled 0 steps
            std::map<vecs_t,size_t> seen{}; // pos -> distance

            size_t loop_count{};
            while (q.size() > 0) {
                auto current = q.top(); q.pop();

                if (loop_count++ % 10000 == 0) std::print("\n{} next:{}",loop_count,current);

                auto [at,distance] = current;

                // There?
                if (at == end) {
                    best = std::min(distance,best);
                    std::print("\nEND {}",current);
                    found = true;
                    break;
                }

                if (distance > best) continue;

                // seen a better?
                if (seen.contains(at)) {
                    auto seen_distance = seen[at];
                    if (seen_distance < distance) continue; // skip / give up

                }
                seen[at] = distance;

                if (distance > max_path_length) continue; // Give up on evidently to long path

                // Explore
                for (auto next : vecs_neighbors(region,at)) {

                    // expand tracked
                    if (not tracked.contains(next)) {
                        // init
                        tracked[next] = std::make_tuple(
                            std::numeric_limits<size_t>::max() 
                            ,vecs_t{}
                        );
                    }

                    // Better?
                    auto& entry = tracked[next];
                    auto& [best,prev] = entry; // refs for in-place mutation below
                    if (distance < best) {
                        best = distance; // mutate ref
                        prev = at; // mutate ref

                        // std::print("\n{} <- {} tracked:{}",next,at,entry);

                        // Explore
                        q.push({
                            next
                            ,distance+1
                        });

                    }
                }
            } // while q

            std::print("\nseen:{}",seen.size());

        } // for max_path_length

        return best;
    }; // solve_robots

}

int main(int argc,char* argv[]) {
    std::ifstream in{argv[1]};
    auto s = in_to_string(in);
    auto lines = string_to_lines(s);
    auto sections = to_sections_view(lines);

    auto solve_region = [](auto region) -> size_t {

        std::vector<vec_t> shelters{};
        std::vector<vec_t> robots{};
        for (uint r=0;r<region.size();++r) {
            for (uint c=0;c<region[0].size();++c) {
                if (region[r][c] == 'S') shelters.push_back(std::make_pair(r,c));
                if (region[r][c] == '@') robots.push_back(std::make_pair(r,c));
            }
        }
        std::print("\n@:{} S:{}",robots,shelters);

        int part = 2;

        size_t result{};

        if (part == 1) {
            for (int i=0;i<robots.size();++i) {
                auto start = robots[i];
                auto end = shelters[i];
                auto best = part1::solve_robot(region,start,end);
                result += best;
                std::print("\nbest:{} -> result:{}",best,result);
            }
        }
        else {
            result += part2::solve_robots(region,robots,shelters);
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