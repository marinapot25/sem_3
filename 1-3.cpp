#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>

class Table {
private:
    std::vector<std::vector<std::string>> data;
public:
    void read(const std::string& filename) {
        std::ifstream file(filename);
        int rows, cols;
        file >> rows >> cols;
        std::string s;
        getline(file, s);
        for(int i = 0; i < rows; i++) {
            getline(file, s);
            std::vector<std::string> row;
            std::string cell = "";
            for(char c: s) {
                if(c == ',') {
                    row.push_back(cell);
                    cell = "";
                } else {
                    cell += c;
                }
            }
            if(!cell.empty()) {
                row.push_back(cell);
            }
            data.push_back(row);
        }
    }
    void print() {
        for(const std::vector<std::string>& row: data) {
            for(int j = 0; j < row.size(); j++) {
                std::cout << std::setw(10) << row[j];
                if(j < row.size() - 1) {
                    std::cout << " ";
                }
            }
            std::cout << std::endl;
        }
    }
};

int main() {
    Table table;
    table.read("input.txt");
    table.print();
    return 0;
}