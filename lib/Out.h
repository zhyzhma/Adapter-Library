struct Out {
    Out(std::ostream& os) 
        : os_(os)
    {}

    std::ostream& os_;
};

template <typename Range>
int operator|(const Range& prev_range, Out out) {
    for (const auto& el : prev_range) {
        out.os_ << el << " ";
    }
    return 0;
}