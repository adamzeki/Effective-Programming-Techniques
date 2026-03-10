#ifndef CNUMBER_H
#define CNUMBER_H

#include<iostream>
#include<utility>

class Number {
public:
    Number();
    Number(const Number& otherNum);
    ~Number();

    Number& operator=(const int number);
    Number& operator=(const std::string numberStr);
    Number& operator=(const Number& otherNum);
    Number operator+(const Number& otherNum) const;//oba consty zeby zagwarantowac brak ich modyfikacji
    Number operator-(const Number& otherNum) const;
    Number operator*(const Number& otherNum) const;
    std::pair<Number, Number> operator/(const Number& otherNum) const;

    bool operator>(const Number& otherNum) const;
    bool operator<(const Number& otherNum) const;
    bool operator==(const Number& otherNum) const;
    bool operator <=(const Number& otherNum) const;
    bool operator >=(const Number& otherNum) const;

    Number operator <<(const unsigned int shiftNum) const;

    Number operator<<(Number otherNum) const;

    friend std::ostream& operator<<(std::ostream& os, const Number & number);

    void printNum() const;
    std::string toString() const;

private:
    void copyTable(int *newTab, int newLen);
    void fillTable(int number);
    void pushBack(int digit);

    std::pair<int, int> revLen(int number);
    int comparator(const Number& otherNum, bool absolute) const;
    int noLeadZeroIter(int iter, int maxLen, int* resultTab) const;

    std::pair<int*, int> rawAdd(const Number& otherNum) const;
    std::pair<int*, int> rawSub(const Number& otherNum) const;

    void operator=(std::pair<int*, int> tabLenPair);

    bool absEq(const Number& otherNum) const;
    bool absLess(const Number& otherNum) const;
    bool absGreater(const Number& otherNum) const;
    bool absLEq(const Number& otherNum) const;
    bool absGEq(const Number& otherNum) const;

    int* numTable;
    int numLength;
    bool negative;
};



#endif //CNUMBER_H
