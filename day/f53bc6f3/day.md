# --- Day 6: Obscured Airfield ---

Today I introduced a Graph type based on an adjacency list.

```cpp
class Graph {
public:
    using AdjacencyList = std::map<size_t,std::set<size_t>>;
    std::string to_string() {
        std::string result{};
        for (auto const& adj : m_adjs) {
            result += std::format("\n{}",adj);
        }
        return result;
    }
    Graph& add_edge(size_t lhs,size_t rhs) {
        m_adjs[lhs].insert(rhs);
        m_vs.insert(lhs);
        m_vs.insert(rhs);
        return *this;
    }
    size_t v_count() {
        return m_vs.size();
    }
    size_t e_count() {
        return std::accumulate(
            m_adjs.begin()
            ,m_adjs.end()
            ,size_t{0}
            ,[](auto acc,auto const& entry){
                acc += entry.second.size();
                return acc;
            }
        );
    }
private:
    std::set<size_t> m_vs{};
    AdjacencyList m_adjs{};
}; // Graph
```