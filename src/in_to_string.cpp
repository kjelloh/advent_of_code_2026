std::string in_to_string(std::istream& in) {
    std::string result{};
    const std::streamsize BUF_SIZE = 1024;
    char buf[BUF_SIZE];
    // While read ok or EOF with nonzero bytes read
    while (in.read(buf,BUF_SIZE) or (in.gcount() > 0) ) {
        result.append(buf,static_cast<size_t>(in.gcount()));
    }
    if (in.bad()) {
        throw std::format("in_to_string stream-read ended in bad state");
    }
    return result;
}
