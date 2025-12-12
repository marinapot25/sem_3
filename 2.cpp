#include <iostream>
#include <sstream>
#include <string>

class numfilterbuf: public std::streambuf {
private:
	std::istream *in;
	std::ostream *out;
	int cur;
protected:
    virtual int overflow(int c) override {
        if(std::isdigit(c) || c == ' ') {
            *out << c;
            return c;
        }
        return traits_type::eof();
	}
	virtual int uflow() override {
        int c = underflow();
        if(c != traits_type::eof()) {
            cur = traits_type::eof();
        }
        return c;
	}
	virtual int underflow() override {
        if(cur != traits_type::eof()) {
            return cur;
        }
        while(in) {
            int c = (*in).get();
            if(c == traits_type::eof()) {
                cur = traits_type::eof();
                return traits_type::eof();
            }
            if(std::isdigit(c) || c == ' ') {
                cur = c;
                return c;
            }
        }
        return traits_type::eof();		
	}
public:
	numfilterbuf(std::istream &in, std::ostream &out): in(&in), out(&out), cur(traits_type::eof()) {}
};

int main(int argc, char **argv){
	const char str1[] = "In 4 bytes contains 32 bits";
	const char str2[] = "Unix time starts from Jan 1, 1970";
	std::istringstream str(str1);
	numfilterbuf buf(str, std::cout);
	std::iostream numfilter(&buf);
	std::string val;
	std::getline(numfilter, val);
	numfilter.clear();
	std::cout << "Original: '" << str1 << "'" << std::endl;
	std::cout << "Read from numfilter: '" << val << "'" << std::endl;
	std::cout << "Original: '" << str2 << "'" << std::endl;
	std::cout << "Written to numfilter: '";
	numfilter << str2;
	std::cout << "'" << std::endl;
	return 0;
}
