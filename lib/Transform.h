template <typename Iterator, typename Func>
class TransformIterator{
private:
    Iterator it_;
    Func func_;
public:
    using value_type = std::invoke_result<Func, typename Iterator::value_type>::type;
    using pointer = value_type*;
    using reference = value_type&;
    using difference_type = std::ptrdiff_t;
    using iterator_category = std::input_iterator_tag;

    TransformIterator(const Iterator& it, Func func) 
        : it_(it)
        , func_(func)
    {}
    bool operator!=(const TransformIterator& other) const {
        return it_ != other.it_;
    }
    const value_type operator*() const {
        return func_(*it_);
    }
    TransformIterator& operator++() {
        ++it_;
        return *this;
    }
    TransformIterator operator++(int) {
        TransformIterator<Iterator, Func> tmp = *this;
        ++it_;
        return tmp;
    }
};

template <typename Func>
struct Transform {
    Transform(Func func) 
        : func_(func)
    {}

    Func func_;
};

template <typename Range, typename Func>
class TransformRange {
private:
    Range range_;
    Func func_;
public:
    using iterator = TransformIterator<typename Range::iterator, Func>;
    using value_type = std::invoke_result<Func, typename Range::value_type>::type;

    TransformRange(const Range& range, Func func) 
        : range_(range)
        , func_(func)
    {}

    auto begin() const {return iterator(range_.begin(), func_);}
    auto end() const {return iterator(range_.end(), func_);}
};

template <typename Range, typename Func>
auto operator|(const Range& prev_range, const Transform<Func>& transform) {
    return TransformRange<Range, Func>(prev_range, transform.func_);
}