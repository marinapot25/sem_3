#include <iostream>
#include <fstream>

int main() {
    std::ifstream file("input.txt");
    std::string s;
    while(getline(file, s)) {
        std::cout << s << std::endl;
    }
    file.close();
    return 0;
}