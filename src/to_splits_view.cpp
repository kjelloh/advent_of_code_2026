std::vector<std::string_view> to_splits_view(std::string_view s,char delimeter) {
    std::vector<std::string_view> result{};
    size_t lhs = 0;
    while (true) {
        auto rhs = s.find(delimeter,lhs);
        if (rhs == std::string_view::npos) {
            result.push_back(std::string_view(&s[lhs],s.size()-lhs));
            break;
        }
        result.push_back(std::string_view(&s[lhs],rhs-lhs));
        lhs = rhs+1;
    }
    return result;
}
