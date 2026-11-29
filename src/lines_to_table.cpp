#include "to_tokens_view.cpp"

using table_view = std::vector<tokens_view>;
table_view lines_to_table(lines_view lines) {
    table_view result{};
    std::ranges::for_each(
         lines
        ,[&result](auto line){
            auto tokens = to_tokens_view(line);
            std::print("\ntokens:{}",tokens);
            result.push_back(tokens);
        }
    );
    return result;
}
