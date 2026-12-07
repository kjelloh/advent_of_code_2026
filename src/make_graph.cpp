enum class MakeDirected {
    Unknown
    ,True
    ,False
    ,Undefined
};
class Graph {
public:
    using AdjacencyList = std::map<size_t,std::set<size_t>>;
    Graph(MakeDirected make_directed = MakeDirected::False) 
        : m_make_directed{make_directed} {} 
    std::string to_string() const {
        std::string result{};
        for (auto const& adj : m_adjs) {
            result += std::format("\n{}",adj);
        }
        result += std::format("\nV:{} E:{}",v_count(),e_count());
        return result;
    }
    Graph& add_vertex(size_t v) {
        m_adjs[v];
        return *this;
    }
    Graph& add_edge(size_t lhs,size_t rhs) {
        // Unidirectional
        m_adjs[lhs].insert(rhs);
        if (m_make_directed == MakeDirected::False) m_adjs[rhs].insert(lhs);
        return *this;
    }
    size_t v_count() const {
        // vertex count
        return m_adjs.size();
    }
    size_t e_count() const {
        auto count = std::accumulate(
            m_adjs.begin()
            ,m_adjs.end()
            ,size_t{0}
            ,[](auto acc,auto const& entry){
                acc += entry.second.size();
                return acc;
            }
        );
        if (m_make_directed == MakeDirected::False) return count/2; // unidirectional
        return count; // all unique
    }
    AdjacencyList const& adjs() const {
        return m_adjs;
    }
    std::set<size_t> const& adj(size_t v) const {
        if (not m_adjs.contains(v)) throw std::format("graph don't contain vertex {}",v);
        return m_adjs.at(v);
    }
private:
    MakeDirected m_make_directed;
    AdjacencyList m_adjs{};
}; // Graph
size_t to_int_vertex(std::string_view v) {
    return static_cast<size_t>(std::stoi(std::string(v)));
}
std::vector<size_t> to_int_verteces(std::vector<std::string_view> vs) {
    std::vector<size_t> result{};
    for (auto v : vs) result.push_back(to_int_vertex(v));
    return result;
}
Graph make_graph() {
    return Graph{};
}
