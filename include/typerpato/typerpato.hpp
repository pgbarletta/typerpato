#include <cstdio>
#include <string_view>

namespace debug {

template <typename T>
constexpr std::string_view type_name() {
#if defined(__clang__)
    std::string_view p = __PRETTY_FUNCTION__;
    auto start = p.find("T = ") + 4;
    auto end   = p.rfind(']');
    return p.substr(start, end - start);
#elif defined(__GNUC__)
    std::string_view p = __PRETTY_FUNCTION__;
    auto start = p.find("with T = ") + 9;
    auto end   = p.rfind(';');
    return p.substr(start, end - start);
#else
    return "unsupported compiler";
#endif
}

template <typename T>
void print_type(const char* expr) {
    constexpr auto name = type_name<T>();
    std::printf("%s : %.*s\n", expr, (int)name.size(), name.data());
}

} // namespace debug

#define PRINT_TYPE(expr) \
    ::debug::print_type<decltype(expr)>(#expr)


static int foo(double, char) { return 0; }

