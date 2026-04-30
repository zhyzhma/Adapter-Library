template <typename Container>
class AsDataFlow {
public: 
    using iterator = Container::const_iterator;
    using value_type = Container::const_iterator::value_type;

    AsDataFlow(const Container& container) 
        : begin_(container.begin())
        , end_(container.end())
    {}

    iterator begin() const {return begin_;}
    iterator end() const {return end_;}
private:
    iterator begin_;
    iterator end_;
};