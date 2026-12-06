struct DijkstraEntry{
    size_t v;
    size_t distance;
    std::optional<size_t> maybe_prev;
    std::string to_string() {
        return std::format(
            "v:{} distance:{} maybe_prev:{}"
            ,v
            ,distance
            ,(maybe_prev)?std::to_string(maybe_prev.value()):"nullopt"
        );
    }
    bool operator<(DijkstraEntry const& other) const {
        return this->distance < other.distance;
    }
};
using DijkstraTable = std::map<size_t,DijkstraEntry>;
DijkstraTable dijkstra(Graph const& graph,size_t start) {
    std::print("\nDIJKSTRA");
    DijkstraTable result{};
    std::set<size_t> unvisited{};
    for (auto const& adj : graph.adjs()) {
        auto v = adj.first;
        unvisited.insert(v);
        result[v] = DijkstraEntry{
             .v = v
            ,.distance = (v==start)?0:std::numeric_limits<size_t>::max()
            ,.maybe_prev = std::nullopt
        };
    }
    std::set<size_t> visited{};
    auto current = start;
    while (unvisited.size() > 0) {
        std::print("\ncurrent:{} distance:{}",current,result[current].distance);

        // Update shortest distance to neighbors given current knowledge
        auto next_best_candidate = result[current].distance + 1; // one step to neighbor
        for (auto neighbor : graph.adj(current)) {
            auto& next = result[neighbor];
            if (next_best_candidate < next.distance) {
                next.distance = next_best_candidate;
                next.maybe_prev = current;
            }
        }
        unvisited.erase(current);
        visited.insert(current);

        auto iter = std::min_element(
             unvisited.begin()
            ,unvisited.end()
            ,[&result](auto lhs,auto rhs){
                return result[lhs].distance < result[rhs].distance;
            }
        );
        current = *iter;

        // std::print("\ndijkstra PROTECTIVE BREAK");
        // break;
    }
    return result;
}
