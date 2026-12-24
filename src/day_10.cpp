#include <print>
#include <fstream>
#include <map>
#include <set>
#include <numeric>
#include <chrono>

#include "in_to_string.cpp"
#include "string_to_lines.cpp"
#include "to_sections_view.cpp"
#include "start_timer.cpp"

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

                } // if potential
            } // for neighbors        
        } // while q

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

    using to_end_map_t = std::map<vec_t,size_t>; // map position -> distance to end

    to_end_map_t flood_fill(auto const& region,vec_t start,vec_t end) {
        size_t R = region.size();
        size_t C = region[0].size();
        to_end_map_t best{};
        using state_t = std::tuple<vec_t,size_t>; // map pos -> distance traveled
        best[start] = 0;
        std::deque<state_t> q{};
        q.push_front({start,0});
        while (q.size() > 0) {
            auto current = q.front();
            q.pop_front();
            auto [at,distance] = current;
            auto [r,c] = at;

            // // End?
            // if (at == end) {
            //     std::print("\nEND:{} {}",at,distance);
            //     break;
            // }

            // Explore
            for (auto dp : DPS) {
                auto [dr,dc] = dp;
                auto nr = r + dr;
                auto nc = c + dc;
                vec_t next{nr,nc};

                // Valid?
                if (nr<0) continue;
                if (nc<0) continue;
                if (nr>=R) continue;
                if (nc>=C) continue;
                if (region[nr][nc] == '#') continue;

                // New?
                size_t next_distance = distance+1;
                auto iter = best.find(next);
                if (iter == best.end()) {
                    q.push_front({next,next_distance});
                    best[next] = next_distance;
                }
            }
        }

        return best;
    }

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

        to_end_map_t to_end_map{};
        for (uint i=0;i<shelters.size();++i) {
            auto map = flood_fill(region,shelters[i],robots[i]);
            to_end_map.insert(map.begin(),map.end());
        }

        size_t best{std::numeric_limits<size_t>::max()};

        auto const X = region.size();
        auto const Y = region[0].size();

        auto start = robots;
        auto end = shelters;

        std::print("\n\nfind:{} -> {} on {} x {}", start,end,X,Y);

        using state_t = std::tuple<vecs_t,size_t>; // pos,distance

        // Manhattan distance diff
        auto vec_diff = [](vec_t lhs,vec_t rhs){
            return (lhs.first - rhs.first) + (lhs.second - rhs.second);
        };

        // Create a 'pull' for the priority queue
        auto manhattan_gravity = [vec_diff,&end](state_t const& lhs,state_t const& rhs) -> bool {
            auto [lhs_pos,lhs_dist] = lhs;
            auto [rhs_pos,rhs_dist] = rhs;
            size_t lhs_heuristic{};
            size_t rhs_heuristic{};
            for (uint i=0;i<end.size();++i) {
                lhs_heuristic += vec_diff(end[i],lhs_pos[i]);
                rhs_heuristic += vec_diff(end[i],rhs_pos[i]);
            }
            return lhs_heuristic > rhs_heuristic;
        };
        auto shortest_path_gravity = [&to_end_map](state_t const& lhs,state_t const& rhs) -> bool {
            auto [lhs_pos,lhs_distance] = lhs;
            auto [rhs_pos,rhs_distance] = rhs;
            size_t lhs_heuristic = lhs_distance;
            size_t rhs_heuristic = rhs_distance;
            size_t max_lhs{};
            size_t max_rhs{};
            for (uint i=0;i<lhs_pos.size();++i) {
                // lhs_heuristic +=  to_end_map.at(lhs_pos[i]);
                // rhs_heuristic +=  to_end_map.at(rhs_pos[i]);
                max_lhs = std::max(max_lhs,to_end_map.at(lhs_pos[i]));
                max_rhs = std::max(max_rhs,to_end_map.at(rhs_pos[i]));

            }
            lhs_heuristic += max_lhs;
            rhs_heuristic += max_rhs;
            return lhs_heuristic > rhs_heuristic;
        };
        auto gravity = shortest_path_gravity;
        using unvisited_t = std::vector<state_t>;
        std::priority_queue<state_t,unvisited_t,decltype(gravity)> q(gravity);
        // std::queue<state_t> q{}; // Try simple DFS to explore example search space

        q.push(std::make_tuple(start,0)); // at start traveled 0 steps

        std::map<vecs_t,size_t> seen{}; // pos -> distance
        size_t loop_count{};
        auto elapsed = start_timer();

        // Analyze
        size_t explored{};
        size_t generated{};
        size_t discarded{};

        while (q.size() > 0) {
            auto current = q.top(); q.pop();
            // auto current = q.front(); q.pop();

            auto [at,distance] = current;

            // Stale?
            auto iter = seen.find(at);
            if (iter != seen.end() and (distance != iter->second)) {
                ++discarded;
                continue;
            } 

            ++explored;

            if (loop_count++ % 10000 == 0) std::print("\n{} {} {} {} {}",seen.size(),explored,generated,discarded,current);

            // There?
            if (at == end) {
                best = std::min(distance,best);
                std::print("\n{} {} {} {} END {}",seen.size(),explored,generated,discarded,current);
            }

            // Explore
            for (auto next : vecs_neighbors(region,at)) {
                ++generated;
                auto next_distance = distance +1;

                size_t optimistic_to_end = std::accumulate(
                    next.begin()
                    ,next.end()
                    ,size_t{0}
                    ,[to_end_map](auto acc,auto pos){
                        acc = std::max(acc,to_end_map.at(pos));
                        return acc;
                    }
                );
                 
                // Potential?
                auto iter = seen.find(next);
                if (     (next_distance + optimistic_to_end >= best) // already worse than current best
                      or (iter != seen.end() and next_distance >= iter->second) // Already worse than already seen
                    ) {
                    ++discarded;
                    continue;
                }

                // Yes
                q.push({
                     next
                    ,next_distance
                });
                seen[next] = next_distance;

            }
        } // while q

        std::print("\nseen:{} elapsed:{}",seen.size(),elapsed.since_started());

        // ---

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