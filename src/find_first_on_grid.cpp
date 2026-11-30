Vec find_first_on_grid(Grid const& grid,char key) {
    for (int64_t r=0;r<grid.row_count();++r) {
        for (int64_t c=0;c<grid.col_count();++c) {
            Vec v{r,c};
            if (grid.at(v) == key) return v;
        }
    }
    throw std::format("ERROR: key:'{}' not found on grid",key);
}
