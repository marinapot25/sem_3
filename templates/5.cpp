#include <iostream>

template<typename T>
class Array {
};

template<typename T>
void flatten(const T& elem, std::ostream& out) {
    out << elem << " ";
}

template<typename T>
void flatten(const Array<T>& array, std::ostream& out) {
    for (const auto& elem: array) {
        flatten(elem, out);
    }
}