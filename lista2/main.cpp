#include <iostream>
#include"Number.h"
#include "consts.h"

int main() {
    Number n0, n1;
    n0 = "-10";
    n1 = 33;
    std::pair<Number, Number> divPair = n0/n1;
    std::cout << (n0+n1).toString() << endLine << (n0-n1).toString() << endLine << (n0*n1).toString() << endLine;
    std::cout << divPair.first.toString() << space << divPair.second.toString() << endLine;
    n0 = 123456;
    n1 = "305";
    std::cout << n0 << endLine;
    std::cout << (n0 << 2) << endLine;
    std::cout << (n0 << n1) << endLine;
    std::cout << "Happy Halloween! " << (n0 << n1 << 2) << endLine;
}