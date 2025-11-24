#include <array>
#include <ostream>
#include <string_view>

class string_forge;

class [[clang::consumable(unconsumed)]] safe_buffered_string {
protected:
    std::string_view data;

    friend string_forge;

    [[clang::return_typestate(unconsumed)]]
    safe_buffered_string(std::string_view s): data(s) {}

public:
    safe_buffered_string(const safe_buffered_string &other) = delete;
    safe_buffered_string &operator=(const safe_buffered_string &other) = delete;

    safe_buffered_string([[clang::param_typestate(unconsumed)]] safe_buffered_string &&other);
    safe_buffered_string &operator=([[clang::param_typestate(unconsumed)]] safe_buffered_string &&other);

    friend std::ostream& operator<<(std::ostream&, [[clang::param_typestate(unconsumed)]] const safe_buffered_string&);

    [[clang::callable_when(unconsumed)]]
    [[clang::set_typestate(consumed)]]
    void consume();
};

safe_buffered_string::safe_buffered_string([[clang::param_typestate(unconsumed)]] safe_buffered_string &&other) {
    other.consume();
    data = other.data;
}
safe_buffered_string& safe_buffered_string::operator=([[clang::param_typestate(unconsumed)]] safe_buffered_string &&other) {
    other.consume();
    data = other.data;
    return *this;
}

std::ostream& operator<<(std::ostream& os, const safe_buffered_string& self) {
    os << self.data;
    return os;
}

[[clang::callable_when(unconsumed)]]
[[clang::set_typestate(consumed)]]
void safe_buffered_string::consume() {}



class [[clang::consumable(unconsumed)]] string_forge {
    std::array<char, 1024> data;

public:

    [[clang::return_typestate(unconsumed)]]
    string_forge() = default;

    string_forge(const string_forge &other) = delete;
    string_forge &operator=(const string_forge &other) = delete;
    string_forge(string_forge &&other) = delete;
    string_forge &operator=(string_forge &&other) = delete;

    [[clang::callable_when(unconsumed)]]
    [[clang::set_typestate(consumed)]]
    [[clang::return_typestate(unconsumed)]]
    safe_buffered_string produce();

    [[clang::callable_when(consumed)]]
    [[clang::set_typestate(unconsumed)]]
    void consume([[clang::param_typestate(unconsumed)]] safe_buffered_string&& s);
};

[[clang::callable_when(unconsumed)]]
[[clang::set_typestate(consumed)]]
safe_buffered_string string_forge::produce() {
    size_t size = 5;
    std::fill(data.begin(), data.begin() + size, 'a');
    return safe_buffered_string{std::string_view(data.begin(), size)};
}

[[clang::callable_when(consumed)]]
[[clang::set_typestate(unconsumed)]]
void string_forge::consume([[clang::param_typestate(unconsumed)]] safe_buffered_string&& s) {
    s.consume();
}

// string_forge produces a safe_buffered_string
// safe_buffered_string references data inside string_forge
// string_forge::produce reuses/overwrites the internal buffer
// so safe_buffered_string must not be used after the next call to produce

// clang "consumed annotation checking" https://clang.llvm.org/docs/AttributeReference.html#consumed-annotation-checking
// can be used to enforce "one alive at any time" and "doesn't outlive buffer"

// the string can be used multiple times
// but for other use cases it would be possible to enforce "only used once"
// by calling safe_buffered_string::consume in the operator<<
// instead of in string_forge::consume

#include <iostream>

int main() {
    string_forge sf{};
    {
        auto s = sf.produce();
        std::cout << s << '\n';
        auto x = std::move(s);
        std::cout << x << '\n';
        sf.consume(std::move(x));
    }
    {
        sf.consume(sf.produce());
    }
    {
        auto s = sf.produce();
        std::cout << s << '\n';
        std::cout << s << '\n';
        std::cout << s << '\n';
        sf.consume(std::move(s));
    }

    // error: calling a private constructor of class 'safe_buffered_string'
    // {
    //     sf.produce();
    //     sf.consume(safe_buffered_string{std::string_view{}});
    // }

    // error: invalid invocation of method 'produce' on object 'sf' while it is in the 'consumed' state [-Werror,-Wconsumed]
    // {
    //     sf.produce();
    //     sf.produce();
    // }

    // error: invalid invocation of method 'produce' on object 'sf' while it is in the 'consumed' state [-Werror,-Wconsumed]
    // {
    //     string_forge sf{};
    //     {
    //         sf.produce();
    //     }
    //     {
    //         sf.produce();
    //     }
    // }
    return 0;
}
