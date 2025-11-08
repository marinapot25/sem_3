#include <cassert>

template <typename T, unsigned N>
class Grid;

template <typename T>
class Grid<T, 1> final {
public:
    using value_type = T;
    using size_type = unsigned;
private:
    T* data;
    size_type size;
public:
    Grid(T const &t): size(1) {
        data = new T[1];
        data[0] = t;
    }
    Grid(size_type size, T const& t): size(size) {
        data = new T[size];
        for(size_type i = 0; i < size; ++i) {
            data[i] = t;
        }
    }
    Grid(): data(nullptr), size(0) {}
    Grid(Grid const &other): size(other.size) {
        data = new T[size];
        for(size_type i = 0; i < size; ++i) {
            data[i] = other.data[i];
        }
    }
    Grid& operator=(Grid const &other) {
        if(this != &other) {
            delete[] data;
            size = other.size;
            data = new T[size];
            for (size_type i = 0; i < size; ++i) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }
    Grid(Grid &&other): data(other.data), size(other.size) {
        other.data = nullptr;
        other.size = 0;
    }
    Grid& operator=(Grid &&other) {
        if(this != &other) {
            delete[] data;
            data = other.data;
            size = other.size;
            other.data = nullptr;
            other.size = 0;
        }
        return *this;
    }
    ~Grid() {
        delete[] data;
    }
    T operator()(size_type idx) const {
        return data[idx];
    }
    T& operator()(size_type idx) {
        return data[idx];
    }
    T operator[](size_type idx) const {
        return data[idx];
    }
    T& operator[](size_type idx) {
        return data[idx];
    }
    size_type get_size() const { return size; }
    Grid& operator=(T const &t) {
        for(size_type i = 0; i < size; ++i) {
            data[i] = t;
        }
        return *this;
    }
};

template <typename T, unsigned N>
class Grid final {
public:
    using value_type = T;
    using size_type = unsigned;
private:
    Grid<T, N-1>* data;
    size_type size;
public:
    Grid(T const &t): size(1) {
        data = new Grid<T, N-1>[1];
        data[0] = Grid<T, N-1>(t);
    }
    template <typename... Args>
    Grid(size_type first, Args... rest): size(first) {
        data = new Grid<T, N-1>[size];
        for(size_type i = 0; i < size; ++i) {
            data[i] = Grid<T, N-1>(rest...);
        }
    }
    Grid(): data(nullptr), size(0) {}
    Grid(Grid const &other): size(other.size) {
        data = new Grid<T, N-1>[size];
        for(size_type i = 0; i < size; ++i) {
            data[i] = other.data[i];
        }
    }
    Grid& operator=(Grid const &other) {
        if(this != &other) {
            delete[] data;
            size = other.size;
            data = new Grid<T, N-1>[size];
            for(size_type i = 0; i < size; ++i) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }
    Grid(Grid &&other): data(other.data), size(other.size) {
        other.data = nullptr;
        other.size = 0;
    }
    Grid& operator=(Grid &&other) {
        if(this != &other) {
            delete[] data;
            data = other.data;
            size = other.size;
            other.data = nullptr;
            other.size = 0;
        }
        return *this;
    }
    ~Grid() {
        delete[] data;
    }
    template <typename... Args>
    auto operator()(size_type first, Args... rest) const {
        return data[first](rest...);
    }
    template <typename... Args>
    auto& operator()(size_type first, Args... rest) {
        return data[first](rest...);
    }
    Grid<T, N-1> operator[](size_type idx) const {
        return data[idx];
    }
    Grid<T, N-1>& operator[](size_type idx) {
        return data[idx];
    }
    size_type get_size() const { return size; }
    Grid& operator=(T const &t) {
        for(size_type i = 0; i < size; ++i) {
            data[i] = t;
        }
        return *this;
    }
};

int main() {
    Grid<float, 3> const g3(2, 3, 4, 1.0f);
    assert(1.0f == g3(1, 1, 1));
    Grid<float, 2> g2(2, 5, 2.0f);
    assert(2.0f == g2(1, 1));
    g2 = g3[1];
    assert(1.0f == g2(1, 1));
    return 0;
}