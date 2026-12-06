std::vector<std::string_view> to_encloseds_views(char lsh,std::string_view entry,char rhs) {
    std::vector<std::string_view> result{};
    size_t first{0};
    bool is_inside{false};
    for (size_t i=0;i<entry.size();++i) {
        char ch = entry[i];
        if (not is_inside) {
            if (ch == '[') {
                is_inside = true;
                first = i+1;
                continue;
            }
        }
        else {
            if (ch == ']') {
                is_inside = false;
                result.push_back(std::string_view{&entry[first],i-first});
                continue;
            }

        }
    }
    return result;
}
