class StringGrid {
public:
    struct Vec {
        int64_t row;
        int64_t col;
        Vec operator+(Vec other) {
            return Vec{
                 .row = this->row + other.row
                ,.col = this->col + other.col
            };
        }
        bool operator==(Vec const& other) const {
            return false;
        }
        std::string to_string() const {return std::format("[{},{}]",row,col);}
    };
    void append_row(std::string const& s) {
        m_col_count = std::max(
             static_cast<int64_t>(s.size())
            ,m_col_count);
        m_grid.push_back(s);
        m_row_count = static_cast<int64_t>(m_grid.size());
        std::print(
            "\nappend:'{}', rows:{} cols:{}"
            ,s
            ,m_row_count
            ,m_col_count
        );
    }
    bool on_grid(Vec Vec) {
        if (Vec.row >= m_row_count) return false;
        if (Vec.col >= m_col_count) return false;
        return true;
    }
    char at(Vec Vec) {
        if (this->on_grid(Vec)) return m_grid[Vec.row][Vec.col];
        return '\0';
    }
    int64_t col_count() {return m_col_count;}
    int64_t row_count() {return m_row_count;}
private:
    std::vector<std::string> m_grid;
    int64_t m_row_count{};
    int64_t m_col_count{};
};

StringGrid lines_to_string_grid(std::vector<std::string_view> lines) {
    StringGrid result{};
    std::ranges::for_each(
         lines
        ,[&result](auto lv){
            result.append_row(std::string(lv));
        }
    );
    return result;
}
