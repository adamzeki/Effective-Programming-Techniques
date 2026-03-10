#include"consts.h"

const std::map<std::string, int> fillArgNumbers() { //dlaczego na zolto???
    std::map<std::string, int> temp;
    temp[PLUS] = 2;
    temp[MINUS] = 2;
    temp[ASTERISK] = 2;
    temp[SLASH] = 2;
    temp[SIN] = 1;
    temp[COS] = 1;
    return temp;
}

const std::map<std::string, int> ARG_NUMBERS = fillArgNumbers();