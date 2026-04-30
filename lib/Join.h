template <typename Iterator, typename Flow>
class KVJoinIterator {
public:
    using value_type = JoinResult<typename Iterator::value_type::value_type, 
                                  typename Flow::value_type::value_type>;
    using pointer = value_type*;
    using reference = value_type&;
    using difference_type = std::ptrdiff_t;
    using iterator_category = std::input_iterator_tag;

    KVJoinIterator(const Iterator& it, const Flow& flow) 
        : it_(it)
        , flow_(flow)
    {}

    bool operator!=(const KVJoinIterator& other) const {
        return it_ != other.it_;
    }
    const value_type operator*() const {
        value_type res;
        res.base = (*(it_)).value;
        auto key = (*(it_)).key;
        bool found = false;
        for (auto obj : flow_) {
            if (obj.key == key) {
                res.joined = obj.value;
                found = true;
                break;
            }
        }
        if (!found) {
            res.joined = std::nullopt;
        }
        return res;
    }
    KVJoinIterator& operator++() {
        ++it_;
        return *this;
    }
    KVJoinIterator operator++(int) {
        KVJoinIterator<Iterator, Flow> tmp = *this;
        ++it_;
        return tmp;
    }
private:
    Iterator it_;
    const Flow& flow_;
};

template <typename Iterator, typename Flow, typename Func1, typename Func2>
class JoinIterator{
public:
    using value_type = JoinResult<typename Iterator::value_type, typename Flow::value_type>;
    using pointer = value_type*;
    using reference = value_type&;
    using difference_type = std::ptrdiff_t;
    using iterator_category = std::input_iterator_tag;

    JoinIterator(const Iterator& it, const Flow& flow, 
                 Func1 left_func, Func2 right_func) 
        : it_(it)
        , flow_(flow)
        , left_func_(left_func)
        , right_func_(right_func)
    {}

    bool operator!=(const JoinIterator& other) const {
        return it_ != other.it_;
    }
    const value_type operator*() const {
        value_type res;
        res.base = *(it_);
        auto key = left_func_(res.base);
        bool found = false;
        for (auto obj : flow_) {
            if (right_func_(obj) == key) {
                res.joined = obj;
                found = true;
                break;
            }
        }
        if (!found) {
            res.joined = std::nullopt;
        }
        return res;
    }
    JoinIterator& operator++() {
        ++it_;
        return *this;
    }
    JoinIterator operator++(int) {
        JoinIterator<Iterator, Flow, Func1, Func2> tmp = *this;
        ++it_;
        return tmp;
    }
private:
    Iterator it_;
    const Flow& flow_;
    Func1 left_func_;
    Func2 right_func_;
};

template <typename Flow>
struct KVJoinObj {
    KVJoinObj(const Flow& flow) 
        : flow_(flow)
    {}

    const Flow& flow_;
};

template <typename Flow, typename Func1, typename Func2>
struct JoinObj {
    JoinObj(const Flow& flow, Func1 left_func, Func2 right_func) 
        : flow_(flow)
        , left_func_(left_func)
        , right_func_(right_func)
    {}

    const Flow& flow_;
    Func1 left_func_;
    Func2 right_func_;
};

template <typename Flow>
auto Join(const Flow& flow) {
    return KVJoinObj<Flow>(flow);
}

template <typename Flow, typename Func1, typename Func2>
auto Join(const Flow& flow, Func1 left_func, Func2 right_func) {
    return JoinObj<Flow, Func1, Func2>(flow, left_func, right_func);
}

template <typename LeftRange, typename RightRange>
class KVJoinRange {
public:
    using iterator = KVJoinIterator<typename LeftRange::iterator, RightRange>;
    using value_type = iterator::value_type;

    KVJoinRange(const LeftRange& left_range, const RightRange& right_range) 
    : left_range_(left_range)
    , right_range_(right_range)
    {}

    auto begin() const {return iterator(left_range_.begin(), right_range_);}
    auto end() const {return iterator(left_range_.end(), right_range_);}
private:
    LeftRange left_range_;
    RightRange right_range_;
};

template <typename LeftRange, typename RightRange, typename Func1, typename Func2>
class JoinRange {
public:
    using iterator = JoinIterator<typename LeftRange::iterator, RightRange, Func1, Func2>;
    using value_type = iterator::value_type;

    JoinRange(const LeftRange& left_range, const RightRange& right_range, 
             const Func1& left_func, const Func2& right_func) 
    : left_range_(left_range)
    , right_range_(right_range)
    , left_func_(left_func)
    , right_func_(right_func)
    {}

    auto begin() const {return iterator(left_range_.begin(), right_range_, left_func_, right_func_);}
    auto end() const {return iterator(left_range_.end(), right_range_, left_func_, right_func_);}
private:
    LeftRange left_range_;
    RightRange right_range_;
    Func1 left_func_;
    Func2 right_func_;
};

template <typename LeftRange, typename RightRange>
auto operator|(const LeftRange& prev_range, const KVJoinObj<RightRange>& obj) {
    return KVJoinRange<LeftRange, RightRange>(prev_range, obj.flow_);
}

template <typename LeftRange, typename RightRange, typename Func1, typename Func2>
auto operator|(const LeftRange& prev_range, const JoinObj<RightRange, Func1, Func2>& obj) {
    return JoinRange<LeftRange, RightRange, Func1, Func2>
    (prev_range, obj.flow_, obj.left_func_, obj.right_func_);
}