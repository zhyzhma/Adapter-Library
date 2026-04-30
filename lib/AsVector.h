struct AsVector {};

template <typename Range>
auto operator|(const Range& prev_range, AsVector as_vector) {
    return std::vector<typename Range::value_type>(prev_range.begin(), prev_range.end());
}