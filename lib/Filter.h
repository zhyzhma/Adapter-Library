template <typename Iterator, typename Func>
class FilterIterator{
public:
    using value_type = Iterator::value_type;
    using pointer = Iterator::pointer;
    using reference = Iterator::reference;
    using difference_type = Iterator::difference_type;
    using iterator_category = std::input_iterator_tag;

    FilterIterator(const Iterator& it, const Iterator& end, const Func& func) 
        : it_(it)
        , end_(end)
        , func_(func)
    {
        while ((it_ != end_) && !func_(*it_)) {
            ++it_;
        }
    }
    bool operator!=(const FilterIterator& other) const {
        return it_ != other.it_;
    }
    const value_type operator*() const {
        return *it_;
    }
    FilterIterator& operator++() {
        ++it_;
        while ((it_ != end_) && !func_(*it_)) {
            ++it_;
        }
        return *this;
    }
    FilterIterator operator++(int) {
        FilterIterator<Iterator, Func> tmp = *this;
        ++it_;
        while ((it_ != end_) && !func_(*it_)) {
            ++it_;
        }
        return tmp;
    }
private:
    Iterator it_;
    Iterator end_;
    Func func_;
};

template <typename Func>
struct Filter {
    Filter(Func func) 
        : func_(func)
    {}

    Func func_;
};

template <typename Range, typename Func>
class FilterRange {
public:
    using iterator = FilterIterator<typename Range::iterator, Func>;
    using value_type = Range::value_type;

    FilterRange(const Range& range, Func func) 
    : range_(range)
    , func_(func)
    {}

    auto begin() const {return iterator(range_.begin(), range_.end(), func_);}
    auto end() const {return iterator(range_.end(), range_.end(), func_);}
private:
    Range range_;
    Func func_;
};

template <typename Range, typename Func>
auto operator|(const Range& prev_range, const Filter<Func>& filter) {
    return FilterRange<Range, Func>(prev_range, filter.func_);
}