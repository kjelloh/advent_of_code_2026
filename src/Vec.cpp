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
    std::string to_string() const {return std::format("({},{})",row,col);}
};
