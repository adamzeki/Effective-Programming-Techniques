#include<iostream>
#include"2DTableFuncs.h"
#include"stale1.h"
using namespace std;

/*int main() {
    int **pTable;
    alloc_2D_Table(&pTable, 3, 5);
    fill_2D_Table(pTable, 3, 5);
    print_2D_Table(pTable, 3, 5);
}*/

bool alloc_2D_Table(int ***ppTable, int sizeX, int sizeY) {
    if(sizeX <= 0 || sizeY <= 0 || ppTable == 0) {
        return false;
    }
    *ppTable = new int*[sizeX];
    for(int i = 0; i < sizeX; i++) {
        (*ppTable)[i] = new int[sizeY];
    }
    return true;
}

bool dealloc_2D_Table(int ***ppTable, int sizeX, int sizeY) {
    if(sizeX <= 0 || sizeY <= 0 || ppTable == 0) {
        return false;
    }
    for(int i = 0; i < sizeX; i++) {
        delete [] (*ppTable)[i];
    }
    delete [] (*ppTable);
    //ppTable = 0;
    return true;
}

void fill_2D_Table(int **pTable, int sizeX, int sizeY, int val) {
    for(int i = 0; i < sizeX; i++) {
        for(int j = 0; j < sizeY; j++) {
            pTable[i][j] = val;
        }
    }
}

void print_2D_Table(int **pTable, int sizeX, int sizeY) {
    for(int i = 0; i < sizeX; i++) {
        for(int j = 0; j < sizeY; j++) {
            cout <<pTable[i][j] << space;
        }
        cout << endl;
    }
}