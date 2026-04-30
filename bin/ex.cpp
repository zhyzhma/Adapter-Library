#include <iostream>
#include <sstream>
#include <fstream>
#include <functional>

template <typename Func>
struct s {
    s(Func f) 
        : f_(f)
    {}

    void invoke() {
        std::cout << f_();
    }

    std::function<Func> f_;
};

int func(int) {
    return 1;
}

int main() {
    auto a = func;
    s lv(a);
    lv.invoke();
}