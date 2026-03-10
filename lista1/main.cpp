#include"mainFuncs.h"
#include "stale1.h"
#include"zad4/stale4.h"
#include <iostream>
#include "Array1.h"
#include"zad2,3/2DTableFuncs.h"
#include"zad4/CTable.h"
#include"zad4/Procedures.h"
using namespace std;

int main() {
    runTask4();
}

void runTask1() {
    cout << "Task 1" << '\n';
    /*Array1 mainArray;
    mainArray.alloc_Array_Fill_34(10);
    mainArray.alloc_Array_Fill_34(3);
    mainArray.print_Array();
    mainArray.dealloc_Array();
    mainArray.print_Array();*///////////////////
    alloc_Table_Fill_34(-20);
    alloc_Table_Fill_34(10);
}

void runTask23() {
    cout << "Tasks 2, 3" << '\n';
    int **pTable;
    alloc_2D_Table(&pTable, 3, 5);
    fill_2D_Table(pTable, 3, 5, 40);
    print_2D_Table(pTable, 3, 5);
    dealloc_2D_Table(&pTable, 3, 5);
    print_2D_Table(pTable, 3, 5);
}

void runTask4() {
    cout << "Task 4" << '\n';
    CTable t1;
    CTable t2("Table 2", 5);
    t1.test_Fill(0); t2.test_Fill(5);
    CTable t3(t1);
    t1.test_Print(); t2.test_Print(); t3.test_Print();
    t3.set_Name("Table 3"); t3.set_New_Size(10);
    t3.test_Print();
    CTable *pClone;
    pClone = t3.pc_Clone();
    pClone -> test_Print(); // == (*pClone).test_Print()
    delete pClone;
    mod_Tab(t1, 10);
    t1.test_Print();
    mod_Tab(&t1, 10);
    t1.test_Print();
}