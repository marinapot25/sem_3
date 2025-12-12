#include <iostream>
#include <fstream>
#include <string>
#include <vector>

char decrypt_char(char c, int shift) {
    return (c - shift + 128) % 128;
}

std::string decrypt_string(const std::string& encrypted, int shift) {
    std::string result;
    for(char c: encrypted) {
        result += decrypt_char(c, shift);
    }
    return result;
}

int main() {
    std::ifstream file("1.bin", std::ios::binary);
    file.seekg(0, std::ios::end);
    size_t file_size = file.tellg();
    file.seekg(0, std::ios::beg);
    std::string encrypted(file_size, '\0');
    file.read(&encrypted[0], file_size);
    file.close();
    for(int shift = 31; shift < 40; shift++) {
        std::string decrypted = decrypt_string(encrypted, shift);
        std::cout << "Сдвиг " << shift << ":" << std::endl;
        std::cout.write(decrypted.c_str(), decrypted.size());
    }
    return 0;
}