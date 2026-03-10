#include"CTable.h"
#include<iostream>
#include<algorithm>
#include"stale4.h"
using namespace std;

CTable::CTable() {
    name = defaultName;
    cout << bezp << name << endl;
    tableLen = defLength;
    table = new int[tableLen];
}

CTable::CTable(string setName, int setLen) {
    if(setLen <= 0) {
        cout << setToDef << endl;
        setLen = defLength;
    }
    tableLen = setLen;
    name = setName;
    cout << parametr << name << endl;
    table = new int[tableLen];
}

CTable::CTable(CTable &pcOther) {
    name = pcOther.name + copySuff;
    copy_Table(pcOther);
    cout << kopiuj << name << endl;
}

CTable::~CTable() {
    cout << usuwam << name << endl;
    delete [] table;
}

void CTable::set_Name(string newName) {
    name = newName;
}

bool CTable::set_New_Size(int newLen) {
    if(newLen <= 0) {
        return false;
    }
    int *oldTable = table;
    table = new int[newLen];
    for(int i = 0; i < min(tableLen, newLen); i++) {
        table[i] = oldTable[i];
    }
    delete [] oldTable;
    tableLen = newLen;
    return true;
}

CTable* CTable::pc_Clone() {
    CTable *pClone = new CTable(name + cloneSuff, tableLen);
    (*pClone).copy_Table(*this);
    return pClone;
}

void CTable::copy_Table(CTable &pcOther) {
    delete [] table;
    tableLen = pcOther.tableLen;
    table = new int[pcOther.tableLen];
    for(int i = 0; i < tableLen; i++) {
        table[i] = pcOther.table[i];
    }
}

void CTable::test_Print() {
    cout << name + colonSpace;
    for(int i = 0; i < tableLen; i++) {
        cout << table[i] << commaSpace;
    }
    cout << endl;
}

void CTable::test_Fill(int val) {
    if(val < 0) {
        val = 0;
    }
    for(int i = 0; i < tableLen; i++) {
        table[i] = i+val;
    }
}