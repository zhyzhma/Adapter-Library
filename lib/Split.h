template <typename Iterator>
class SplitIterator{
public:
    using value_type = std::string;
    using pointer = std::string*;
    using reference = std::string&;
    using difference_type = std::ptrdiff_t;
    using iterator_category = std::input_iterator_tag;

    SplitIterator(const Iterator& it, const Iterator& end, const std::string& delims)
        : delims_(delims) 
        , it_(it)
        , end_(end)
        , index_(0)
        , word_len_(0)
    {
        if (!(it_ != end_)) {
            return;
        }

        bool is_delimeter = ((*it_).str().length() == 0);
        while (!is_delimeter) {
            for (char c : delims_) {
                if ((*it_).str()[index_ + word_len_] == c) {
                    is_delimeter = true;
                    break;
                }
            }
            if (!is_delimeter) {
                ++word_len_;
            }
            if ((word_len_ + index_) == (*it_).str().length()) {
                is_delimeter = true;
            }
        } 
    }

    bool operator!=(const SplitIterator& other) const {
        return (it_ != other.it_) || (index_ != other.index_);
    }
    const value_type operator*() const {
        return (*it_).str().substr(index_, word_len_);
    }
    SplitIterator& operator++() {
        index_ += word_len_;
        ++index_;
        word_len_ = 0;
        if ((index_ >= (*it_).str().length())) {
            ++it_;
            index_ = 0;
        }
        if (!(it_ != end_)) {
            return *this;
        }
        bool is_delimeter = ((*it_).str().length() == 0);
        while (!is_delimeter) {
            for (char c : delims_) {
                if ((*it_).str()[index_ + word_len_] == c) {
                    is_delimeter = true;
                    break;
                }
            }
            if (!is_delimeter) {
                ++word_len_;
            }
            if ((word_len_ + index_) == (*it_).str().length()) {
                is_delimeter = true;
            }
        } 
        return *this;
    }
    SplitIterator operator++(int) {
        SplitIterator<Iterator> tmp = *this;
        index_ += word_len_;
        ++index_;
        word_len_ = 0;
        if ((index_ >= (*it_).str().length())) {
            ++it_;
            index_ = 0;
        }
        if ((it_ == end_)) {
            return *this;
        }
        bool is_delimeter = ((*it_).str().length() == 0);
        while (!is_delimeter) {
            for (char c : delims_) {
                if ((*it_).str()[index_ + word_len_] == c) {
                    is_delimeter = true;
                    break;
                }
            }
            if (!is_delimeter) {
                ++word_len_;
            }
            if ((word_len_ + index_) == (*it_).str().length()) {
                is_delimeter = true;
            }
        } 
        return tmp;
    }
private:
    std::string delims_;
    Iterator it_;
    Iterator end_;
    size_t index_;
    size_t word_len_;
};

struct Split {
    Split (const std::string& str) 
        : str_(str)
    {}

    const std::string& str_;
};

template <typename Range>
class SplitRange {
public:
    using iterator = SplitIterator<typename Range::iterator>;
    using value_type = std::string;

    SplitRange(const Range& range, const std::string& delims) 
    : range_(range)
    , delims_(delims)
    {}

    auto begin() const {return iterator(range_.begin(), range_.end(), delims_);}
    auto end() const {return iterator(range_.end(), range_.end(), delims_);}
private:
    Range range_;
    std::string delims_;
};

template <typename Range>
auto operator|(const Range& prev_range, const Split& split) {
    return SplitRange<Range>(prev_range, split.str_);
}
