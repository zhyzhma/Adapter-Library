template<typename Iterator>
class OpenFilesIterator {
    public:
    using value_type = std::stringstream;
    using pointer = std::stringstream*;
    using reference = std::stringstream&;
    using difference_type = std::ptrdiff_t;
    using iterator_category = std::input_iterator_tag;

    OpenFilesIterator(const Iterator& it) 
        : it_(it)
    {}

    bool operator!=(const OpenFilesIterator& other) const {
        return it_ != other.it_;
    }
    const value_type operator*() const {
        std::ifstream ifstrm((*it_));
        std::stringstream ss;
        ss << ifstrm.rdbuf();
        return ss;
    }
    OpenFilesIterator& operator++() {
        ++it_;
        return *this;
    }
    OpenFilesIterator operator++(int) {
        OpenFilesIterator<Iterator> tmp = *this;
        ++it_;
        return tmp;
    }
private:
    Iterator it_;
};

struct OpenFiles {};

template<typename Range>
class OpenFilesRange {
public:
    using iterator = OpenFilesIterator<typename Range::iterator>;
    using value_type = Range::value_type;

    OpenFilesRange(const Range& range) 
        : range_(range)
    {}

    auto begin() const {return iterator(range_.begin());}
    auto end() const {return iterator(range_.end());}
private:
    Range range_;
};

template <typename Range>
auto operator|(const Range& prev_range, const OpenFiles& open_files) {
    return OpenFilesRange<Range>(prev_range);
}