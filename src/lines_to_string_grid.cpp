struct Vec {
    int64_t row;
    int64_t col;
    Vec operator+(Vec other) const {
        return Vec{
                .row = this->row + other.row
            ,.col = this->col + other.col
        };
    }
    Vec operator-(Vec other) const {
        return Vec{
                .row = this->row - other.row
            ,.col = this->col - other.col
        };
    }
    auto operator<=>(Vec const&) const = default;
    int64_t manhattan_length() const {
        return std::abs(row) + std::abs(col);        
    }
    float arithmetic_length() const {
        // requires header <cmath>
        return std::hypot(row,col);
    }
    std::string to_string() const {return std::format("[{},{}]",row,col);}
};

class Grid {
public:
    void append_row(std::string const& s) {
        m_col_count = std::max(
             static_cast<int64_t>(s.size())
            ,m_col_count);
        m_grid.push_back(s);
        m_row_count = static_cast<int64_t>(m_grid.size());
        if (false) std::print(
            "\nappend:'{}', rows:{} cols:{}"
            ,s
            ,m_row_count
            ,m_col_count
        );
    }
    bool on_grid(Vec Vec) const {
        if (Vec.row >= m_row_count) return false;
        if (Vec.col >= m_col_count) return false;
        return true;
    }
    char at(Vec Vec) const {
        if (this->on_grid(Vec)) return m_grid[Vec.row][Vec.col];
        return '\0';
    }
    std::string const& at_row(int64_t row) const {
        Vec start_pos{.row=row,.col=0};
        if (not on_grid(start_pos)) throw std::format("ERROR: Not on grid {}",start_pos.to_string());
        return m_grid[row];
    }
    int64_t col_count() const {return m_col_count;}
    int64_t row_count() const {return m_row_count;}
    void set(Vec pos,char ch) {
        if (not on_grid(pos)) throw std::format("ERROR: Not on grid {}",pos.to_string());
        m_grid[pos.row][pos.col] = ch;
    }
private:
    std::vector<std::string> m_grid;
    int64_t m_row_count{};
    int64_t m_col_count{};
};

void print_grid(Grid const& grid) {
    for (int64_t r=0;r<grid.row_count();++r) {
        std::print("\n{}",grid.at_row(r));
    }
}

Grid lines_to_string_grid(std::vector<std::string_view> lines) {
    Grid result{};
    std::ranges::for_each(
         lines
        ,[&result](auto lv){
            result.append_row(std::string(lv));
        }
    );
    return result;
}
