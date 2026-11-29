// split on space(s)
using tokens_view = std::vector<std::string_view>;
tokens_view to_tokens_view(std::string_view row_view) {
    tokens_view result{};
    size_t lhs=0;
    auto rhs = lhs;
    int state=0;
    while (rhs < row_view.size()) {
        switch (state) {
            // Eat lhs-space until token
            case 0: 
                if (row_view[lhs] == ' ') {
                    ++lhs; // eat
                }
                else {
                    rhs = lhs; // close-up
                    state = 1;
                }
                break;

            // Eat non-space until push-token
            case 1:
                if (row_view[rhs] != ' ') {
                    ++rhs; // eat
                }
                else {
                    result.push_back(std::string_view(&row_view[lhs],rhs-lhs));
                    lhs = rhs+1; // next token
                    state = 0;
                }
                break;
        }
    }
    // residue token
    if (rhs>lhs) result.push_back(std::string_view(&row_view[lhs],rhs-lhs));

    return result;
}
