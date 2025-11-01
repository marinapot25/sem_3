#include <string>

class MathException {
private:
    std::string message; 
public:
    MathException(): message("Math error occurred") {}
    MathException(const std::string& message): message(message) {}
    const char* what() const noexcept {
        return message.c_str();
    }
};

