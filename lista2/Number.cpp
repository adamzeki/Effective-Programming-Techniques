#include "Number.h"

#include "consts.h"
#include<iostream>
#include<cmath>

Number::Number() {
    numTable = 0;
    numLength = 0;
    negative = false;
}

Number::Number(const Number& otherNum) {
    if(this != &otherNum) {
        negative = otherNum.negative;
        numLength = otherNum.numLength;
        numTable = new int[numLength];
        if(otherNum.numTable) {
            for(int i = 0; i < numLength; i++) {
                numTable[i] = otherNum.numTable[i];
            }
        }
        else {
            delete [] numTable;
            numTable = 0;
            numLength = 0;
            negative = false;
        }
    }
}

Number::~Number() {
    delete [] numTable;
}

Number& Number::operator=(const int number) {
    number >= 0 ? negative = false : negative = true;
    fillTable(number);
    return *this;
}

Number& Number::operator=(const std::string numberStr) {
    int it = 0;
    if(numberStr[0] == minus ) {
        negative = true;
        it++;
    }
    else {
        negative = false;
    }

    numLength = numberStr.length() - it;
    numTable = new int[numLength];
    for(int i = 0; i < numLength; i++) {
        if(numberStr[it] < 48 || numberStr[it] > 57) {
            std::cout << notANumberMsg << endLine;
            numTable[i] = 1;
        }
        else {
            numTable[i] = numberStr[it]-fortyEight;
        }
        it++;
    }
    return *this;
}

Number& Number::operator=(const Number& otherNum) {
    /*numTable = otherNum.numTable;*/ //for task 2
    if(this == &otherNum) {
        return *this;
    }
    negative = otherNum.negative;
    copyTable(otherNum.numTable, otherNum.numLength);
    return *this;
}

bool Number::operator>(const Number& otherNum) const {
    return comparator(otherNum, false) == 1;
}

bool Number::absGreater(const Number& otherNum) const {
    //if(comparator(otherNum, true) == 1)std::cout << toString() << ">" << otherNum.toString() << endLine;
    return comparator(otherNum, true) == 1;
}

bool Number::operator<(const Number& otherNum) const {
    return comparator(otherNum, false) == 2;
}

bool Number::absLess(const Number& otherNum) const {
    return comparator(otherNum, true) == 2;
}

bool Number::operator==(const Number& otherNum) const {
    return comparator(otherNum, false) == 0;
}

bool Number::absEq(const Number& otherNum) const {
    return comparator(otherNum, true) == 0;
}

bool Number::operator<=(const Number& otherNum) const {
    return !(*this > otherNum);
}

bool Number::absLEq(const Number& otherNum) const {
    return !(absGreater(otherNum));
}

bool Number::operator>=(const Number& otherNum) const {
    return !(*this < otherNum);
}

bool Number::absGEq(const Number& otherNum) const {
    return !(absLess(otherNum));
}

Number Number::operator+(const Number& otherNum) const { //ADD CASES FOR NEGATIVE NUMBERS
    Number result;
    std::pair<int*, int> resPair;
    if(negative && otherNum.negative) { //could a switch case be used instead of ifs?
        result.negative = true;
        resPair = rawAdd(otherNum);
    }
    else if(negative) { //zapetlenie, wywolujemy odejmowanie, odejmowanie dodawanie i tak w nieskonczonosc. Mozna zrobic kopie i ustawic ja na inny znak, ale moze da sie lepiej
        if(absGreater(otherNum)) { //*this > otherNum
            result.negative = true;
            resPair = rawSub(otherNum);
        }
        else {
            result.negative = false;
            resPair = otherNum.rawSub(*this);
        }
    }
    else if(otherNum.negative) {
        if(absLess(otherNum)) { //*this < otherNum
            result.negative = true;
            resPair = otherNum.rawSub(*this);
        }
        else {
            result.negative = false;
            resPair = rawSub(otherNum);
        }
    }
    else {
        result.negative = false;
        resPair = rawAdd(otherNum);
    }

    result = resPair;
    if(result.numLength == 1 && result.numTable[0] == 0) result.negative = false;
    return result;//does the pair destructor destroy table pointer within?
}

std::pair<int*, int> Number::rawAdd(const Number& otherNum) const{
    int maxLen = std::max(numLength, otherNum.numLength) + 1;
    int *resultTab = new int[maxLen];
    int it1 = numLength-1, it2 = otherNum.numLength-1, itResult = maxLen-1, carry = 0;
    while(it1 >=0 || it2 >= 0 || carry > 0) {
        int sum = carry;
        if(it1 >= 0) {
            sum += numTable[it1]; it1--;
        }
        if(it2 >= 0) {
            sum += otherNum.numTable[it2]; it2--;
        }
        resultTab[itResult] = sum%ten;
        carry = sum/ten;
        itResult--;
    }

    itResult = noLeadZeroIter(itResult, maxLen, resultTab);
    int *oldTab = resultTab;
    resultTab = new int[maxLen - (itResult + 1)];
    for(int i = 0; i < maxLen - itResult - 1; i++) {
        resultTab[i] = oldTab[i + itResult + 1];
    }

    delete [] oldTab;
    return std::make_pair(resultTab, maxLen - itResult - 1);
}

Number Number::operator-(const Number& otherNum) const {//czy const Number* otherNum gwarantuje stalosc otherNum czy pointera?
    Number result;
    std::pair<int*, int> resPair;
    if(negative && !otherNum.negative) {
        result.negative = true;
        resPair = rawAdd(otherNum);
    }
    else if(!negative && otherNum.negative) {
        result.negative = false;
        resPair = rawAdd(otherNum);
    }
    else {
        const Number *a, *b; //we assume a>b
        if(absEq(otherNum)) { //*this == otherNum
            result.negative = false;
            a = this;
            b = &otherNum;
        }
        else if(absGreater(otherNum)) { //*this > otherNum
            if(negative) {
                result.negative = true;
            }
            else {
                result.negative = false;
            }
            a = this;
            b = &otherNum;
        }
        else {
            if(negative) {
                result.negative = false;
            }
            else {
                result.negative = true;
            }
            a = &otherNum;
            b = this;
        }
        resPair = a->rawSub(*b);

    }

    result = resPair;
    if(result.numLength == 1 && result.numTable[0] == 0) result.negative = false;
    return result;
}

std::pair<int*, int> Number::rawSub(const Number& otherNum) const {
    int maxLen = this->numLength;
    int* resultTable = new int[maxLen];
    int it1 = (this->numLength)-1, it2 = (otherNum.numLength)-1, itResult = maxLen-1;
    bool borrowing  = false;
    while(it1 >= 0) {
        int aVal = this->numTable[it1], bVal;
        if(it2 >= 0) {
            bVal = otherNum.numTable[it2];
        }
        else {
            bVal = 0;
        }

        if(aVal <= bVal) {
            if(borrowing) {
                resultTable[itResult] = aVal + nine - bVal;
            }
            else if(aVal == bVal) {
                resultTable[itResult] = 0;
            }
            else {
                resultTable[itResult] = aVal + ten - bVal;
                borrowing = true;
            }
        }
        else {
            if(borrowing) {
                aVal--;
                borrowing = false;
            }
            resultTable[itResult] = aVal - bVal;
        }
        itResult--; it1--; it2--;
    }

    itResult = noLeadZeroIter(itResult, maxLen, resultTable);

    int *oldTab = resultTable;
    resultTable = new int[maxLen - itResult - 1];
    for(int i = 0; i < maxLen - itResult - 1; i++) {
        resultTable[i] = oldTab[i + itResult + 1];
    }
    delete [] oldTab;

    return std::make_pair(resultTable, maxLen - itResult - 1);
}

Number Number::operator*(const Number& otherNum) const {
    Number result;
    if(negative == otherNum.negative) result.negative = false;
    else result.negative = true;

    const Number *a, *b; //a > b, so we minimize the number of rawAdd operations
    if(absGreater(otherNum)) { //*this > otherNum
        a = this;
        b = &otherNum;
    }
    else {
        a = &otherNum;
        b = this;
    }

    for(int it2 = 0; it2 < b->numLength; it2++) {
        result.pushBack(0);
        int tempNum[a->numLength+1];
        int carry = 0, it1 = a->numLength-1, multiplier = b->numTable[it2];
        while(it1 >= 0) {
            tempNum[it1+1] = (a->numTable[it1] * multiplier + carry)%ten;
            carry = (a->numTable[it1] * multiplier)/ten;
            it1--;
        }
        if(carry > 0) {
            tempNum[it1+1] = carry;
            it1--;
        }

        Number tempCNumber;
        tempCNumber.numLength = a->numLength - 1 - it1;
        tempCNumber.numTable = new int[tempCNumber.numLength];
        for(int i = 0; i < tempCNumber.numLength; i++) {
            tempCNumber.numTable[i] = tempNum[i + 2 + it1];
        }
        std::pair<int*, int> sumPair = result.rawAdd(tempCNumber);
        result = sumPair;
    }

    if(result.numLength == 1 && result.numTable[0] == 0) result.negative = false;
    return result;
}

std::pair<Number, Number> Number::operator/(const Number& otherNum) const {
    if(otherNum.numLength == 1 && otherNum.numTable[0] == 0) {
        std::cout << cantDivideMsg << toString() << byZeroMsg << endLine;
        Number zero;
        zero = 0;
        return std::make_pair(*this, zero);
    }
    Number result, rest;
    if(negative) {
        rest.negative = true;
    }
    else {
        rest.negative = false;
    }

    if(negative == otherNum.negative) {
        result.negative = false;
    }
    else {
        result.negative = true;
    }

    if(absLess(otherNum)) { //*this < otherNum
        result = 0;
        rest = *this;
        return std::make_pair(result, rest);
    }

    bool startSaving = false;
    for(int it1 = 0; it1 < this->numLength; it1++) {
        rest.pushBack(this->numTable[it1]);
        int divResult = 0;
        while(rest.absGEq(otherNum)) { //rest >= otherNum
            startSaving = true;
            rest = rest.rawSub(otherNum);
            divResult++;
        }
        if(startSaving) result.pushBack(divResult);
    }

    if(result.numLength == 1 && result.numTable[0] == 0) result.negative = false;
    if(rest.numLength == 1 && rest.numTable[0] == 0) rest.negative = false;
    return std::make_pair(result, rest);
}

void Number::operator=(std::pair<int*, int> tabLenPair) {
    numLength = tabLenPair.second;
    delete [] numTable;
    numTable = tabLenPair.first;
}

void Number::fillTable(int number) {
    std::pair<int, int> reLen = revLen(number);
    delete [] numTable;
    numTable = 0;
    numLength = reLen.second;
    numTable = new int[numLength];
    for(int i = 0; i < numLength; i++) {
        numTable[i] = std::abs(reLen.first%ten);
        reLen.first/=ten;
    }
}

void Number::copyTable(int *newTab, int newLen) {
    delete [] numTable;
    numTable = 0;
    numLength = newLen;
    numTable = new int [newLen];
    for(int i = 0; i < numLength; i++) {
        numTable[i] = newTab[i];
    }
}

void Number::pushBack(int digit) {
    if(digit < 0 || digit > nine) {
        std::cout << illegalPushBackMsg << endLine;
        return;
    }
    if(numLength == 1 && numTable[0] == 0) { //if *this is just 0, we dont want to create a leading 0
        numTable[0] = digit;
        return;
    }

    int *nTab = new int[numLength+1];
    for(int i=0; i<numLength; i++) {
        nTab[i] = numTable[i];
    }
    numLength+=1;
    nTab[numLength-1] = digit;
    delete [] numTable;
    numTable = nTab;
}

std::pair<int, int> Number::revLen(int number) {
    if(number == 0) {
        return std::make_pair(0, 1);
    }
    int rev = 0, len = 0;
    while(number != 0) {
        rev*=ten;
        rev+=number%ten;
        number/=ten;
        len++;
    }
    return std::make_pair(rev, len);
}

int Number::comparator(const Number& otherNum, bool absolute) const{
    //if(!absolute) std::cout << "Non-absolute value comparison " << toString() << " " << otherNum.toString() << endLine;
    if(numLength > otherNum.numLength) {
        if(negative && !absolute) return 2;
        return 1;
    }
    if(numLength < otherNum.numLength) {
        if(negative && !absolute) return 1;
        return 2;
    }
    for(int i = 0; i < numLength; i++) {
        if(numTable[i] > otherNum.numTable[i]) {
            if(negative && !absolute) return 2;
            return 1;
        }
        else if(numTable[i] < otherNum.numTable[i]) {
            if(negative && !absolute) return 1;
            return 2;
        }
    }
    if(!absolute && negative != otherNum.negative) {
        if(negative) return 2;
        return 1;
    }
    return 0;
}

int Number::noLeadZeroIter(int iter, int maxLen, int* resultTab) const{
    iter++; //moving to the first digit of result
    while(iter < maxLen-1 && resultTab[iter] == 0) { //getting rid of leading 0s
        iter++;
    }
    if(iter >= maxLen) iter--;
    iter--; //moving back to the index before the first digit of result
    return iter;
}

void Number::printNum() const{
    if(negative) {
        std::cout << minus;
    }
    for(int i = 0; i < numLength; i++) {
        std::cout << numTable[i];
    }
    std::cout << endLine;
}

std::string Number::toString() const{
    std::string retString;
    if(negative) {
        retString.push_back(minus);
    }
    for(int i = 0; i < numLength; i++) {
        retString.push_back(char(numTable[i] + fortyEight));
    }
    return retString;
}

Number Number::operator<<(const unsigned int shiftNum) const{
    Number result, two;
    result = *this;
    two = 2;
    for(int i = 0; i < shiftNum; i++) {
        result = result*two;
    }
    return result;
}

Number Number::operator<<(const Number otherNum) const {
    Number result, zeroNum, oneNum, lengthNum;
    result = *this;
    oneNum = 1;
    lengthNum = numLength;
    if(!(otherNum > zeroNum)) {
        return *this;
    }
    Number module = otherNum;
    if(module >= lengthNum) {
        module = (module/lengthNum).second;
    }
    while(!(module.numLength == 1 && module.numTable[0] == 0)) {
        int first = result.numTable[0];
        for(int i = 0; i < result.numLength-1; i++) {
            result.numTable[i] = result.numTable[i+1];
        }
        result.numTable[result.numLength-1] = first;
        module = module.rawSub(oneNum);
    }
    return result;
}

std::ostream& operator<<(std::ostream& os, const Number & number) {
    os << number.toString();
    return os;
}