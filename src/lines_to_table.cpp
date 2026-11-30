#include "to_tokens_view.cpp"

struct Pos {
    size_t row;
    size_t col;
    std::string to_string() const {
        return std::format(
            "[row:{},col:{}]"
            ,row
            ,col);
    }
};

class Table{
public:
    void push_row(tokens_view tv) {
        if (m_rows.size() > 0 and tv.size() != m_rows.back().size()) throw std::format(
            "ERROR: Different columns count table:{} vs row:{}"
            ,m_rows.back().size()
            ,tv.size()
        );
        this->m_rows.push_back(tv);
    }
    size_t row_count() const {return m_rows.size();}
    size_t col_count() const {
        if (m_rows.size() == 0) throw std::format("ERROR: col_count() on empty table");
        return m_rows.back().size();
    }
    bool in_table(Pos pos) {
        if (pos.row >= row_count()) return false;
        if (pos.col >= col_count()) return false;
        return true;        
    }
    std::string_view at(Pos pos) {
        if (not in_table(pos)) {
            throw std::format(
                 "ERROR: at:{} not in table {}x{}"
                ,pos.to_string()
                ,row_count()
                ,col_count()
            );
        }
        return m_rows[pos.row][pos.col];
    }
    tokens_view at_row(size_t r) {
        if (r >= row_count()) throw std::format("ERROR: at_row:{} not in table",r);
        return m_rows[r];
    }
    tokens_view at_column(size_t c) {
        tokens_view result{};
        for (size_t r=0;r<row_count();++r) {
            result.push_back(at(Pos{.row=r,.col=c}));
        }
        return result;
    }
private:
    std::vector<tokens_view> m_rows{};
}; // table_t

Table lines_to_table(lines_view lines) {
    Table result{};
    std::ranges::for_each(
         lines
        ,[&result](auto line){
            auto tokens = to_tokens_view(line);
            std::print("\ntokens:{}",tokens);
            result.push_row(tokens);
        }
    );
    return result;
}
