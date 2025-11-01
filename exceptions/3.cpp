#include <string>
#include <sstream>
#include <exception>

class bad_from_string: public std::exception {
private:
    std::string message;
public:
    bad_from_string(const char* message): message(message) {}
    bad_from_string(const std::string& message): message(message) {}
    const char* what() const noexcept override {
        return message.c_str();
    }
};

template<class T>
T from_string(std::string const& s)
{
    T tmp;
    std::istringstream iss(s);
    iss >> std::noskipws >> tmp;
    if(iss.fail() || !iss.eof()) {
        throw bad_from_string("Failed");
    }
    return tmp;
}

template<>
std::string from_string<std::string>(std::string const& s)
{
    return s;
}