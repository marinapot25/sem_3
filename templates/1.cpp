//is_same<T, U>::value

#include <iostream>

template<typename T, typename U>
struct is_same {
    static const bool value = false;
};

template<typename T>
struct is_same<T, T> {
    static const bool value = true;
};

int main() {
    std::cout << "int and int: " << is_same<int, int>::value << std::endl;   // true
    std::cout << "int and double: " << is_same<int, double>::value << std::endl; // false  
    return 0;
}