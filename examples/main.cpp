#include <utility>
#include <typerpato/typerpato.hpp>

int main() {
    int x = 0;
    const int cx = 1;
    volatile int vx = 2;
    int* p = &x;
    const int* pc = &cx;
    int* const cp = &x;
    int arr[4]{};

    PRINT_TYPE(x);            // int
    PRINT_TYPE((x));          // int&
    PRINT_TYPE(cx);           // const int
    PRINT_TYPE((cx));         // const int&
    PRINT_TYPE(vx);           // volatile int
    PRINT_TYPE(p);            // int*
    PRINT_TYPE(pc);           // const int*
    PRINT_TYPE(cp);           // int* const
    PRINT_TYPE(arr);          // int [4]
    PRINT_TYPE(foo);          // int(double, char)
    PRINT_TYPE(&foo);         // int (*)(double, char)
    PRINT_TYPE(std::move(x)); // int&&
}
