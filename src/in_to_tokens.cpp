std::vector<std::string> in_to_tokens(std::istream& in) {
    std::vector<std::string> result{};
    std::string token{};
    while (in >> token) result.push_back(token);
    return result;
}
