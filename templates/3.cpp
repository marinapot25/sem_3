// size(Array<T,N>)

#include <iostream>

template<typename T, size_t N>
struct Array {
    T data[N];
};

template<typename T, size_t N>
const size_t get_size(const Array<T, N>&) {
    return N;
}

int main() {
    Array<int, 5> arr;
    std::cout << get_size(arr) << std::endl;    // 5
    return 0;
}