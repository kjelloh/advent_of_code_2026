using sections_view = std::vector<lines_view>;
sections_view to_sections_view(lines_view lines) {
    sections_view result{};
    result.push_back(lines_view{});
    std::ranges::for_each(
        lines
        ,[&result](auto line){
            if (line.size()==0) {
                if (result.back().size()>0) {
                    result.push_back(lines_view{});
                }               
                return;
            }
            result.back().push_back(line);            
        }
    );
    return result;
}
