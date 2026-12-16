#include <print>
#include <fstream>
#include <map>
#include <vector>
#include <tuple>
#include <sstream>
#include <queue>
#include <set>
#include <deque>

#include "in_to_string.cpp"
#include "string_to_lines.cpp"
#include "to_sections_view.cpp"
#include "to_split_view.cpp"

// helper view -> concrete strings (to allow for += expand)
std::vector<std::string> to_string_grid(std::vector<std::string_view> lines) {
    std::vector<std::string> result{};

    for (auto row : lines) {
        result.push_back(std::string(row));
    }

    return result;
}

using vec_t = std::tuple<int64_t,int64_t>;
using row_t = std::string;
using grid_t = std::vector<row_t>;
using rooms_t = std::map<char,std::tuple<grid_t,grid_t>>;

enum class ExpandTo {
    Unknown
    ,Recursive
    ,Mundane
    ,Undefined
}; // ExpandTo

grid_t to_expanded(size_t S,rooms_t const& rooms,grid_t const& current,ExpandTo to) {
    grid_t next{};
    for (uint r=0;r<current.size();++r) {
        auto const& row = current[r];
        // Init S rows for each current row
        for (uint i=0;i<S;++i) next.push_back(row_t{});
        // Expand row id -> grid
        for (auto const& id : row) {
            auto const& [recursive,mundane] = rooms.at(id);
            for (uint i=0;i<S;++i) {
                if (to == ExpandTo::Recursive) next[r*S+i] += recursive[i];
                else next[r*S+i] += mundane[i];;
            }
        }
    }
    return next;
}

using RoomEdge = char;

size_t to_shortest_path(size_t S,vec_t start,grid_t const& grid,RoomEdge exit_edge) {
    size_t best{std::numeric_limits<size_t>::max()};
    std::map<vec_t,std::tuple<size_t,vec_t>> tracked{}; // Dijkstra pos -> distance,prev
    using state_t = std::tuple<vec_t,size_t>; // pos,distance
    std::deque<state_t> q{};
    tracked[start] = {0,vec_t{}};
    q.push_front(std::make_tuple(start,0));
    while (q.size()>0) {
        state_t current = q.front();
        q.pop_front();
        auto [at,traveled] = current;

        // // prune?
        // if (traveled >= best) continue;

        // Log
        if (false) std::print("\n{}",current);

        auto [r,c] = at;

        // There?
        if (       (exit_edge == 'R') and (c == S-1)
                or (exit_edge == 'T') and (r == 0)
                or (exit_edge == 'L') and (c == 0)
                or (exit_edge == 'B') and (r == S-1)) {
            best = std::min(best,traveled);
            if (false) std::print("\nthere:{} best:{}",current,best);
        }

        // explore
        for (auto dp : std::vector<vec_t>{{0,1},{1,0},{0,-1},{-1,0}}) {
            auto [dr,dc] = dp;
            auto nr = r + dr;
            auto nc = c + dc;

            if (nr >= S) continue;
            if (nc >= S) continue;
            if (nr < 0) continue;
            if (nc < 0) continue;

            if (grid[nr][nc] == '#') continue;

            vec_t next{nr,nc};

            // Tracked?
            if (not tracked.contains(next)) {
                tracked[next] = {std::numeric_limits<size_t>::max(),at};
            }

            // Better?
            auto& [td,prev] = tracked[next]; // ref to tracked distance, prev
            if (traveled+1 < td) {
                // new better
                td = traveled+1;
                prev = at;

                q.push_front(std::make_tuple(
                        next
                    ,traveled+1
                ));
            }
        }

    } // while q

    return best;
}

size_t to_shortest_path(size_t S,RoomEdge entry_edge,grid_t const& grid,RoomEdge exit_edge) {
    size_t best{std::numeric_limits<size_t>::max()};
    std::vector<vec_t> entries{};
    switch (entry_edge) {
        case 'L': {
            for (uint r=0;r<S;++r) {
                if (grid[r][0] == '.') entries.push_back(vec_t{r,0});
            }
        }
        break;
        case 'T': 
            for (uint c=0;c<S;++c) {
                if (grid[0][c] == '.') entries.push_back(vec_t{0,c});
            }
        break;
        case 'B': 
            for (uint c=0;c<S;++c) {
                if (grid[S-1][c] == '.') entries.push_back(vec_t{S-1,c});
            }
        break;
        default: break;
    }; // entry_edge
    for (auto entry : entries) {
        best = std::min(best,to_shortest_path(S,entry,grid,exit_edge));

    }
    return best;
}


namespace test {
    const char* example_0  = R"(##.####.####.####.####.##
###.##..####..###..####.#
..#....#....#....#....#..
#.#####..##..###..###.###
##.####.####.####.####.##
##.####.####.####.####.##
#..#####.##..#####.###..#
..#....#....#....#....#..
##..##.#####..##.####..##
##.####.####.####.####.##
##.####.####.####.####.##
##..###..###..##..####..#
..#....#....#....#....#..
#...##...##..####..##...#
##.####.####.####.####.##
##.####.####.####.####.##
##..###..###..##..#####.#
..#....#....#....#....#..
#..###..###..####..##.###
##.####.####.####.####.##
##.####.####.####.####.##
###.####.###..####.###..#
..#....#....#....#....#..
#.####.####..###.####..##
##.####.####.####.####.##)";

    void print_grid(grid_t grid) {
        for (auto const& row : grid) {
            std::print("\n{}",row);
        }
    }

    bool test_0(rooms_t const& rooms) {
        std::istringstream in{example_0};
        auto s = in_to_string(in);
        auto lines = string_to_lines(s);
        auto expected_grid = to_string_grid(lines);

        // expand T with mundane rooms
        auto const& [sr,sm] = rooms.at('T');
        size_t S = sr.size(); // side
        grid_t current = sr;
        auto  next = to_expanded(S,rooms,current,ExpandTo::Mundane);
        return (expected_grid == next);

    }

    char const* rmexpected = R"(##.####.####.####.####.####.####.####.####.####.####.####.####.####.## -->
###.##..###..###..#####.####.##..###..#####.####.###..####.###..###..#
..#....#....#....#....#....#....#....#....#....#....#....#....#....#..
#.#####..###..###..##.####.#####..###..##.####.####..###.####..###..##
##.####.####.####.####.####.####.####.####.####.####.####.####.####.##   M
##.####.####.####.####.####.####.####.####.####.####.####.####.####.##   o
##..###..###..####.###..##..###..###..####..##..#####.###..##..####..#   r
..#....#....#....#....#....#....#....#....#....#....#....#....#....#..   e
#..###..###..###.####..####..###..###..##..####..##.####..####..##..##
##.####.####.####.####.####.####.####.####.####.####.####.####.####.##   m
##.####.####.####.####.####.####.####.####.####.####.####.####.####.##   a
##..##..####..###..###..##..###..###..####..##..####..####.###..####.#   p
..#....#....#....#....#....#....#....#....#....#....#....#....#....#..
#..####..##..###..###..####..###..###..##..####..##..###.####..###.###   t
##.####.####.####.####.####.####.####.####.####.####.####.####.####.##   h
##.####.####.####.####.####.####.####.####.####.####.####.####.####.##   i
##..####.###..##..#####.####.###..##..###..###..####..###..##..###..##   s
..#....#....#....#....#....#....#....#....#....#....#....#....#....#..
#..###.####..####..##.####.####..####..###..###..##..###..####..###..#   w
##.####.####.####.####.####.####.####.####.####.####.####.####.####.##   a
##.####.####.####.####.####.####.####.####.####.####.####.####.####.##   y
###.###..###..####.###..##..#####.##..###..#####.####.###..###..##..##   !
..#....#....#....#....#....#....#....#....#....#....#....#....#....#..
#.####..###..###.####..####..##.#####..###..##.####.####..###..####..#
##.####.####.####.####.####.####.####.####.####.####.####.####.####.##
##.####.####.####.####.####.####.####.####.####.####.####.####.####.## -->
                                                                      
|                                                                    |
V                         More map this way!                         V)";

    const char* rexpected = R"(9222992299t9tt9t9tt992229
ttt9t222t29t2tt9t2ttttt9t
t2ttt222t2t9t9tt9t9tt2ttt
t9t299t222tt22ttt22tt9t29
9tt9t292299tt299tt299tt9t
92299922299229992229t9tt9
222t2ttt9t222t2ttt9t9t2tt
222t2t2ttt222t2t2tttt9t9t
9t222t9t299t222t9t29tt22t
292299tt9t292299tt9t9tt29
92tt992tt9t9tt99229992tt9
2929t2929t9t2tt222t22929t
TTt2TTTt2Tt9t9t222t2TTt2T
ttt29ttt29tt22t9t222ttt29
99t9t99t9t9tt292922999t9t
t9tt9t9tt9t9tt99229992229
9t2tt9t2tt9t2tt222t2ttt9t
t9t9tt9t9tt9t9t222t2t2ttt
tt22ttt22ttt22t9t222t9t29
9tt299tt299tt29292299tt9t
9222992229t9tt992229t9tt9
ttt9tttt9t9t2ttttt9t9t2tt
t2tttt2tttt9t9tt2tttt9t9t
t9t29t9t29tt22tt9t29tt22t
9tt9t9tt9t9tt299tt9t9tt29)";

    bool test_1(rooms_t const& rooms) {
        std::istringstream in{rmexpected};
        auto s = in_to_string(in);
        auto lines = string_to_lines(s);
        auto expected_grid = to_string_grid(lines);

        // expand T with recursive rooms
        auto const& [sr,sm] = rooms.at('T');
        size_t S = sr.size(); // side

        grid_t current = sr;
        auto next = to_expanded(S,rooms,current,ExpandTo::Recursive);
        current = next;
        next = to_expanded(S,rooms,current,ExpandTo::Mundane);

        std::print("\n{} x{}",next.size(),next[0].size());
        print_grid(next);

        bool matches{true};
        size_t ER = std::min(size_t{25},next.size());
        size_t EC = std::min(size_t{70},next[0].size());
        for (size_t r=0;r<ER;++r) {
            for (size_t c=0;c<EC;++c) {
                matches = matches and (expected_grid[r][c] == next[r][c]);
            }
        }

        return matches;

    }

    bool test_2() {

        // grid
        std::istringstream in{example_0};
        auto s = in_to_string(in);
        auto lines = string_to_lines(s);
        auto grid = to_string_grid(lines);
        size_t S = grid.size(); // square side

        std::print("\nS:{}",S);

        // Entries
        std::vector<vec_t> entry{};
        for (uint r=0;r<S;++r) {
            if (grid[r][0] == '.') entry.push_back(vec_t{r,0});
        }
        
        size_t best{std::numeric_limits<size_t>::max()};

        // try entries
        for (auto const& start : entry) {
            best = std::min(best,to_shortest_path(S,start,grid,'R'));
        }

        return (best == 40);
    } // test_2

    std::optional<size_t> to_shortest_path(char trace,grid_t const& grid) {
        size_t S = grid.size();
        auto NO_PATH = std::numeric_limits<size_t>::max();
        size_t candidate = std::numeric_limits<size_t>::max();
        switch (trace) {
            using ::to_shortest_path; // Make compiler see outer namespace overload!
            case '|': candidate = to_shortest_path(S,'T',grid,'B');break;
            case '-': candidate = to_shortest_path(S,'L',grid,'R');break;
            case 'F': candidate = to_shortest_path(S,'B',grid,'R');break;
            case '7': candidate = to_shortest_path(S,'L',grid,'B');break;
            case 'L': candidate = to_shortest_path(S,'T',grid,'R');break;
            case 'J': candidate = to_shortest_path(S,'L',grid,'T'); break;
        } // switch trace
        if (candidate != NO_PATH) return candidate;
        return std::nullopt;
    }

    using best_trace_t = std::tuple<char,size_t>; // trace -> shortest distance

    bool test_4(rooms_t const& rooms) {

        for (auto const& [id,rm] : rooms) {
            std::vector<best_trace_t> possible{};

            auto const& [recursive,mundane] = rm;
            auto grid = mundane;
            size_t S = grid.size();
            auto NO_PATH = std::numeric_limits<size_t>::max();
            for (auto trace : "|-F7LJ") {
                if (auto maybe_best = to_shortest_path(trace,grid)) possible.push_back(best_trace_t{
                     trace
                    ,maybe_best.value()
                });
            } // for trace
            std::print("\n'{}' possible:{}",id,possible);

        } // for rooms


        return true;
    } // test_4

    bool test_5(rooms_t const& rooms) {
        for (auto const& [id,rm] : rooms) {
            std::vector<best_trace_t> possible{};
            auto const& [recursive,mundane] = rm;
            size_t S = recursive.size();

            auto current = recursive;            
            auto next = to_expanded(S,rooms,current,ExpandTo::Mundane);
            current = next;

            for (auto trace : "|-JL7F") {
                if (auto maybe_best = to_shortest_path(trace,current)) {
                    possible.push_back(best_trace_t{trace,maybe_best.value()});
                }
            }
            std::print("\n'{}' side:{} {}",id,current.size(),possible);
        }
        return true;
    }

    using traced_t = std::map<char,size_t>; // Compressed room into possible trace -> distance
    using seen_t = std::map<std::tuple<char,size_t>,traced_t>; // lookup id,level -> traced_t

    traced_t to_traced(size_t S,char id,size_t level,rooms_t const& rooms, seen_t& seen) {
        traced_t result{};

        std::print("\nto_traced {}:{} seen:{}",id,level,seen.size());

        if (seen.contains({id,level})) {
            return seen.at({id,level});
        }
        seen[{id,level}]; // init

        auto const& [recursive,mundane] = rooms.at(id);

        using traceds_grid = std::vector<std::vector<traced_t>>; // grid of traced_t

        if (level==0) {
           // trace single mundane
           std::print("\nmundane:{}",mundane);
            for (auto trace : "-|JL7F") {
                if (auto maybe_best = to_shortest_path(trace,mundane)) {
                    std::print("\n!{}:{} {}:{}",id,level,trace,maybe_best.value());
                    result[trace] = maybe_best.value();
                }
            }
        }
        else {
            // level > 0 (expand recursive room 'id' to grid-of-traced, then compress it to new traced)


            // first expand
            traceds_grid expanded(
                 S
                ,std::vector<traced_t>(S,traced_t{})
            );
            for (uint r=0;r<S;++r) {
                for (uint c=0;c<S;++c) {
                    char id = recursive[r][c];
                    expanded[r][c] = to_traced(S,id,level-1,rooms,seen); // recurse
                }
            }

            // Then compress it to a new traced
            for (char trace : "-|JL7F") {
                // Dijkstra for trace
                RoomEdge entry_edge{};
                RoomEdge exit_edge{};
                switch(trace) {
                    case '-': 
                        entry_edge = 'L';
                        exit_edge = 'R';
                        break;
                    case '|': 
                        entry_edge = 'T';
                        exit_edge = 'B';
                        break;
                    case 'J': 
                        entry_edge = 'L';
                        exit_edge = 'T';
                        break;
                    case 'L': 
                        entry_edge = 'T';
                        exit_edge = 'R';
                        break;
                    case '7': 
                        entry_edge = 'L';
                        exit_edge = 'B';
                        break;
                    case 'F': 
                        entry_edge = 'B';
                        exit_edge = 'R';
                        break;
                }; // switch trace
                using pos_t = std::tuple<size_t,size_t,RoomEdge>; // position r,c and edge
                std::map<pos_t,std::tuple<size_t,pos_t>> tracked{}; // pos -> distance, prev
                pos_t start_pos{0,0,entry_edge};
                tracked[start_pos] = std::make_tuple(0,start_pos);
                using state_t = std::tuple<pos_t,size_t>;
                std::deque<state_t> q{};
                state_t start{start_pos,0};
                q.push_front(start);
                while (q.size() > 0) {
                    auto current = q.front(); q.pop_front();

                    auto const& [at,distance] = current;
                    auto [r,c,edge] = at;

                    // There?
                    if (    (c == S-1 and edge == 'R' and exit_edge == 'R')
                         or (r == S-1 and edge == 'B' and exit_edge == 'B')
                         or (c == 0 and edge == 'L' and exit_edge == 'L')
                         or (r == 0 and edge == 'T' and exit_edge == 'T')) {

                        result[trace] = distance;
                        std::print("\nEND:{}",at);                                                
                        break; // Dijkstra, bfs = first END is the best we can do
                    }

                    // Explore CURRENT traced to see what next edge we can reach (and to what cost)
                    auto traced = expanded[r][c];
                    switch (edge) {
                        case 'L': {
                            // At left (can travel '-','J' and '7')
                            if (traced.contains('-')) {
                                pos_t next_pos{r,c+1,'L'}; // left of right traced
                                state_t next{next_pos,distance+traced['-']+1};
                                q.push_front(next);
                            }
                            if (traced.contains('J')) {
                                pos_t next_pos{r-1,c,'B'}; // bottom ov traced above
                                state_t next{next_pos,distance+traced['J']+1};
                                q.push_front(next);
                            }
                            if (traced.contains('7')) {
                                pos_t next_pos{r-1,c,'T'}; // top of traced below 
                                state_t next{next_pos,distance+traced['7']+1};
                                q.push_front(next);
                            }
                        }
                        break;
                        case 'R': 
                            // At right (can travel '-', 'L' or 'F')
                            if (traced.contains('-')) {
                                pos_t next_pos{r,c-1,'R'}; // Right of left traced
                                state_t next{next_pos,distance+traced['-']+1};
                                q.push_front(next);
                            }
                            if (traced.contains('L')) {
                                pos_t next_pos{r-1,c,'B'}; // bottom ov above
                                state_t next{next_pos,distance+traced['L']+1};
                                q.push_front(next);
                            }
                            if (traced.contains('F')) {
                                pos_t next_pos{r+1,c,'T'}; // top of below
                                state_t next{next_pos,distance+traced['F']+1};
                                q.push_front(next);
                            }
                            break;
                        case 'T': 
                            // At top (can travel '|' , 'J' , 'L' ) 
                            if (traced.contains('|')) {
                                pos_t next_pos{r+1,c,'T'}; // top of traced below
                                state_t next{next_pos,distance+traced['|']+1};
                                q.push_front(next);
                            }
                            if (traced.contains('J')) {
                                pos_t next_pos{r,c-1,'R'}; // right of left traced
                                state_t next{next_pos,distance+traced['J']+1};
                                q.push_front(next);
                            }
                            if (traced.contains('L')) {
                                pos_t next_pos{r,c+1,'L'}; // left or right traced
                                state_t next{next_pos,distance+traced['L']+1};
                                q.push_front(next);
                            }
                            break;
                        case 'B': 
                            // At bottom (can travel '|', '7', 'F')
                            if (traced.contains('|')) {
                                pos_t next_pos{r-1,c,'B'}; // bottom of traced above
                                state_t next{next_pos,distance+traced['|']+1};
                                q.push_front(next);
                            }
                            if (traced.contains('7')) {
                                pos_t next_pos{r,c-1,'R'}; // right of left traced
                                state_t next{next_pos,distance+traced['7']+1};
                                q.push_front(next);
                            }
                            if (traced.contains('F')) {
                                pos_t next_pos{r,c+1,'L'}; // left or right traced
                                state_t next{next_pos,distance+traced['F']+1};
                                q.push_front(next);
                            }
                            break;
                    }

                } // while q

            } // for trace

        }

        seen[{id,level}] = result;
        return result;
    }

    bool test_6(rooms_t const& rooms) {

        size_t S = std::get<0>(rooms.at('T')).size(); // awkward, but this is the scaling factor / room side size
        seen_t seen{};

        auto traced = to_traced(S,'T',1,rooms,seen);
        std::print("\ntraced:{}",traced);

        return traced.contains('-') and (traced['-'] == 40);
    }

} // test

int main(int argc,char * argv[]) {
    std::ifstream in{argv[1]};
    auto s = in_to_string(in);
    auto lines = string_to_lines(s);
    auto sections = to_sections_view(lines);
    rooms_t rooms{};
    for (int i=0;i<sections.size();++i) {
        size_t room_ix = i/3;
        size_t part_ix = i%3;
        if (part_ix==0) {
            // Trust there is always three parts
            auto [_1,rt] = to_split_view(sections[i][0],' ');
            char room_id = rt[1];
            rooms[room_id] = std::make_tuple(
                 to_string_grid(sections[i+1])
                ,to_string_grid(sections[i+2])
            );
        }
    }
    // std::print("\ntest_0:{}",test::test_0(rooms));
    // std::print("\ntest_1:{}",test::test_1(rooms));
    // std::print("\ntest_2:{}",test::test_2());
    // std::print("\ntest_r:{}",test::test_4(rooms));
    // std::print("\ntest_5:{}",test::test_5(rooms));
    std::print("\ntest_6:{}",test::test_6(rooms));
    return 0;
}