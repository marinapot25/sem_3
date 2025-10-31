#include <iostream>

template<typename Func, typename... Args>
auto invoke(Func&& func, Args&&... args) {
    return std::forward<Func>(func)(std::forward<Args>(args)...);
}

int foo(int a, int b, int c) {
    return a * a * a + b * b + c;
}

float bar(float r) {
    return 3.14f * r * r;
}

int main() {
    int res1 = invoke(foo, 1, 2, 3);
    float res2 = invoke(bar, 1.0f);
    
    std::cout << "foo(1, 2, 3) = " << res1 << std::endl; // 8
    std::cout << "bar(1.0) = " << res2 << std::endl; // 3.14
    
    return 0;
}