using lines_view = std::vector<std::string_view>;
lines_view string_to_lines(std::string_view sv) {
    lines_view result{};
    size_t lhs = 0;
    auto rhs=lhs;
    while (rhs < sv.size()) {
        if (sv[rhs] == '\n') {
            result.push_back(std::string_view(&sv[lhs],rhs-lhs-1));
            lhs = rhs+1;
        }
        ++rhs;
    }
    if (rhs>lhs) result.push_back(std::string_view(&sv[lhs],rhs-lhs-1));
    return result;
}
