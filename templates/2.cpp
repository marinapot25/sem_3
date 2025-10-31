//are_same<Args...>::value

#include <iostream>

template<typename T, typename U>
struct is_same {
    static const bool value = false;
};

template<typename T>
struct is_same<T, T> {
    static const bool value = true;
};

template<typename First, typename... Args>
struct are_same {
    static const bool value = (is_same<First, Args>::value && ...);
};

template<typename T>
struct are_same<T> {
    static const bool value = true;
};

int main() {
    std::cout << "int: " << are_same<int>::value << std::endl;    // true
    std::cout << "int and int: " << are_same<int, int>::value << std::endl;   // true
    std::cout << "int and double: " << are_same<int, double>::value << std::endl; // false
    std::cout << "int, int and int: " << are_same<int, int, int>::value << std::endl; // true
    std::cout << "int, int and double: " << are_same<int, int, double>::value << std::endl;   // false
    
    return 0;
}