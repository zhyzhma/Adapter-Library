struct Write {
    Write(std::ostream& os, char delim) 
        : os_(os)
        , delim_(delim)
    {}

    std::ostream& os_;
    char delim_;
};

template <typename Range>
int operator|(const Range& prev_range, Write write) {
    for (const auto& el : prev_range) {
        write.os_ << el << write.delim_;
    }
    return 0;
}