template <typename ValueType, typename AggFunc, typename KeyFunc>
struct AggregateByKey {
    AggregateByKey(const ValueType& default_value, const AggFunc& agg_func, const KeyFunc& key_func) 
        : default_value_(default_value)
        , agg_func_(agg_func)
        , key_func_(key_func)
    {}

    const ValueType& default_value_;
    const AggFunc& agg_func_;
    const KeyFunc& key_func_;
};

template <typename Range, typename ValueType, typename AggFunc, typename KeyFunc>
class AggregateByKeyRange {
public:
    using KeyType = std::invoke_result<KeyFunc, typename Range::value_type>::type;
    using value_type = std::pair<KeyType, ValueType>;
    using iterator = std::vector<value_type>::const_iterator;
    
    AggregateByKeyRange(const Range& range, const ValueType& default_value, 
                        const AggFunc& agg_func, const KeyFunc& key_func) 
    {
        for (auto obj : range) {
            KeyType key = key_func(obj);
            bool found = false;
            for (size_t i = 0; i < vec_.size(); ++i) {
                if (vec_[i].first == key) {
                    found = true;
                    agg_func(obj, vec_[i].second);
                    break;
                }
            }
            if (!found) {
                ValueType new_value = default_value;
                agg_func(obj, new_value);
                vec_.push_back(std::make_pair(key, new_value));
            }
        }
    }

    iterator begin() const {return vec_.begin();}
    iterator end() const {return vec_.end();}
private:
    std::vector<value_type> vec_;
};

template <typename Range, typename ValueType, typename AggFunc, typename KeyFunc>
auto operator|(const Range& prev_range, const AggregateByKey<ValueType, AggFunc, KeyFunc>& abk) {
    return AggregateByKeyRange(prev_range, abk.default_value_, abk.agg_func_, abk.key_func_);
}