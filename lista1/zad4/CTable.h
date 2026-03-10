#ifndef CTABLE_H
#define CTABLE_H
#include <string>

class CTable {
public:
    CTable();
    CTable(std::string setName, int setLen);
    CTable(CTable &pcOther);
    ~CTable();

    void set_Name(std::string newName);
    bool set_New_Size(int newLen);
    CTable *pc_Clone();

    void test_Fill(int val);
    void test_Print();
private:
    std::string name;
    int *table;
    int tableLen;

    void copy_Table(CTable &pcOther);
};

#endif //CTABLE_H