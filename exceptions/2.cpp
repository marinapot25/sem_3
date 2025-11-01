#include <iostream>

template<typename T>
class shared_ptr {
private:
    T* ptr = nullptr;
    ControlBlock* control_block;
    struct ControlBlock {
        size_t count;
        ControlBlock():count(1) {}
    };
public:
    shared_ptr(): ptr(nullptr), control_block(nullptr) {}
    shared_ptr(T* ptr): ptr(ptr), control_block(new ControlBlock()) {}
    shared_ptr(const shared_ptr& other): ptr(other.ptr), control_block(other.control_block) {
        if(control_block) {
            ++control_block->count;
        }
    }
    shared_ptr& operator=(const shared_ptr& other) {
        if(this != &other) {
            if (control_block) {
                --control_block->count;
                if(control_block->count == 0) {
                    delete ptr;
                    delete control_block;
                }
            }
            ptr = other.ptr;
            control_block = other.control_block;
            if(control_block) {
                ++control_block->count;
            }
        }
        return *this;
    }
    shared_ptr(shared_ptr&& other) noexcept: ptr(other.ptr), control_block(other.control_block) {
        other.ptr = nullptr;
        other.control_block = nullptr;
    }
    shared_ptr& operator=(shared_ptr&& other) noexcept {
        if(this != &other) {
            if(control_block) {
                --control_block->count;
                if(control_block->count == 0) {
                    delete ptr;
                    delete control_block;
                }
            }
            ptr = other.ptr;
            control_block = other.control_block;
            other.ptr = nullptr;
            other.control_block = nullptr;
        }
        return *this;
    }
    ~shared_ptr() {
        if(control_block) {
            --control_block->count;
            if(control_block->count == 0) {
                delete ptr;
                delete control_block;
            }
        }
    }
    T& operator*() const {
        return *ptr;
    }
    T* operator->() const {
        return ptr;
    }
    size_t use_count() const {
        return control_block ? control_block->count : 0;
    }
private:
    template<typename U, typename... Args>
    friend shared_ptr<U> make_shared(Args&&... args);
};

template <typename T, typename... Args>
shared_ptr<T> make_shared(Args&&... args) {
    auto ptr = new T(std::forward<Args>(args)...);
    return shared_ptr<T>(ptr);
}
