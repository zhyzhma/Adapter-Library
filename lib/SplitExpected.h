struct SplitExpected {
    SplitExpected() = default;
};

template <typename Range>
auto operator|(const Range& prev_range, const SplitExpected& split_expected) {
    auto unex = FilterRange (prev_range, [](const Range::value_type& x){return !x.has_value();}) |
                Transform ([](const Range::value_type& x){return x.error();});
    auto ex = FilterRange (prev_range, [](const Range::value_type& x){return x.has_value();}) |
              Transform ([](const Range::value_type& x){return x.value();});
    return std::make_pair(unex, ex);
}