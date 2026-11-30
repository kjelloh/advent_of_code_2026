std::vector<int> cells_to_ints(std::vector<std::string_view> cells) {
    std::vector<int> result{};
    std::ranges::transform(
         cells
        ,std::back_inserter(result)
        ,[](auto cell) -> int {
            return std::stoi(std::string(cell));
        }
    );
    return result;
}
