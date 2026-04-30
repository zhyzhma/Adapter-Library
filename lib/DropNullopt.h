struct DropNullopt {};

template <typename Range>
auto operator|(const Range& prev_range, const DropNullopt& drop_nullopt) {
    return FilterRange(prev_range, [](Range::value_type x){return x != std::nullopt;});
}