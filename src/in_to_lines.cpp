std::vector<std::string> in_to_lines(std::istream& in) {
    std::vector<std::string> result{};
    std::string line{};
    while (std::getline(in,line)) result.push_back(line);
    return result;
}
