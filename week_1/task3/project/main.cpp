#include "../src/my_math.cpp"
#include <iostream>

int main()
{
    AnswerHandler res = my_sin(3.14/2);
    std::cout << res.result << std::endl;
    return 0;
}