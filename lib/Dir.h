class DirIterator {
public:
    using value_type = std::filesystem::path;
    using pointer = std::filesystem::path*;
    using reference = std::filesystem::path&;
    using difference_type = std::ptrdiff_t;
    using iterator_category = std::input_iterator_tag;

    DirIterator(const std::filesystem::directory_iterator& it, 
                const std::filesystem::recursive_directory_iterator& rec_it, 
                bool recursive) 
        : it_(it)
        , rec_it_(rec_it)
        , recursive_(recursive)
    {
        if (recursive_) {
            while ((it_ != std::filesystem::end(it_)) && !((*it_).is_regular_file())) {
                ++it_;
            }
        } else {
            while ((rec_it_ != std::filesystem::end(rec_it_)) && !((*rec_it_).is_regular_file())) {
                ++rec_it_;
            }
        }
    }
    bool operator!=(const DirIterator& other) const {
        if (recursive_) {
            return rec_it_ != other.rec_it_;
        }
        return it_ != other.it_;
    }
    const value_type operator*() const {
        if (recursive_) {
            return (*rec_it_).path();
        }
        return (*it_).path();
    }
    DirIterator& operator++() {
        if (recursive_) {
            ++rec_it_;
            while ((rec_it_ != std::filesystem::end(rec_it_)) && !((*rec_it_).is_regular_file())) {
                ++rec_it_;
            }
        } else {
            ++it_;
            while ((it_ != std::filesystem::end(it_)) && !((*it_).is_regular_file())) {
                ++it_;
            }
        }
        return *this;
    }
    DirIterator operator++(int) {
        DirIterator tmp = *this;
        if (recursive_) {
            ++rec_it_;
            while ((rec_it_ != std::filesystem::end(rec_it_)) && !((*rec_it_).is_regular_file())) {
                ++rec_it_;
            }
        } else {
            ++it_;
            while ((it_ != std::filesystem::end(it_)) && !((*it_).is_regular_file())) {
                ++it_;
            }
        }
        return tmp;
}
private:
    const bool recursive_;
    std::filesystem::directory_iterator it_;
    std::filesystem::recursive_directory_iterator rec_it_;
};

class Dir {
public:
    using iterator = DirIterator;
    using value_type = std::filesystem::path;

    Dir(std::filesystem::path path, bool recursive) 
        : path_(path)
        , recursive_(recursive)
    {}

    DirIterator begin() const {
        std::filesystem::directory_iterator it(path_);
        std::filesystem::recursive_directory_iterator rec_it(path_);
        return DirIterator(it, rec_it, recursive_);
    }

    DirIterator end() const {
        std::filesystem::directory_iterator it;
        std::filesystem::recursive_directory_iterator rec_it;
        return DirIterator(it, rec_it, recursive_);
    }
private:
    std::filesystem::path path_;
    const bool recursive_;
};