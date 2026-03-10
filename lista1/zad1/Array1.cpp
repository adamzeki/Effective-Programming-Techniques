#include "Array1.h"
#include "stale1.h"
#include <iostream>
using namespace std;

/*Array1::Array1() {
    pArray = 0;
    arraySize = 0;
}

void Array1::alloc_Array_Fill_34(int size) {
    if(size <= 0 || size > 100000000) {
        cout << "Incorrect array size" << '\n';
    }
    else if(pArray != 0) {
        cout << "You need to dealloc first" << '\n';
    }
    else {
        arraySize = size;
        pArray = new int[arraySize];
        for(int i = 0; i < arraySize; i++) {
            pArray[i] = cellValue;
        }
    }
}

void Array1::print_Array() {
    if(arraySize <=0) {
        cout << "Incorrect array size " << '\n';
    }
    else {
        for(int i = 0; i < arraySize; i++) {
            cout << pArray[i] << " ";
        }
    }
}

void Array1::dealloc_Array() {
    if(arraySize <= 0) {
        cout << "Incorrect array size" << '\n';
    }
    else {
        arraySize = 0;
        delete [] pArray;
        pArray = 0;
    }
}*/

void alloc_Table_Fill_34(int size) {
    if(size < 0 || size > 100000000) {
        cout << wrongSize << endl;
    }
    else {
        int *pTable = new int[size];
        for(int i = 0; i < size; i++) {
            pTable[i] = cellValue;
        }
        for(int i = 0; i < size; i++) {
            cout << pTable[i] << space;
        }
        cout << endl;
        delete [] pTable;
    }
}
