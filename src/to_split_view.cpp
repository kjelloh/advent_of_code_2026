std::pair<std::string_view,std::string_view> to_split_view(std::string_view s,char delimeter) {
    std::pair<std::string_view,std::string_view> result{};
    auto pos = s.find(delimeter,0);
    if (pos == std::string_view::npos) {
        return std::make_pair(
             std::string_view(s)
            ,std::string_view()
        );
    }
    return std::make_pair(
         std::string_view(&s[0],pos)
        ,std::string_view(&s[pos+1],s.size()-pos)
    );
}
