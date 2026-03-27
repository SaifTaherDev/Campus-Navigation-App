#include <iostream>
#include "Vector.h"
#include "LevDist.h"

int main()
{
    std::string s1("xxxxxyyt"), s2("yyyyyz");

    std::cout << levDist(s1, s2);
    return 0;
}