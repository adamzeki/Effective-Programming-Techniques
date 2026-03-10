#include "Procedures.h"
#include"CTable.h"
#include"stale4.h"
#include<iostream>
#include<cmath>

void mod_Tab(CTable *pcTab, int newSize) {
    (*pcTab).set_New_Size(newSize);
}

void mod_Tab(CTable cTab, int newSize) {
    cTab.set_New_Size(newSize);
}