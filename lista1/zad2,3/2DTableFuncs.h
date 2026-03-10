#ifndef INC_2DTABLEFUNCS_H
#define INC_2DTABLEFUNCS_H

bool alloc_2D_Table(int ***pTable, int sizeX, int sizeY);

void fill_2D_Table(int **pTable, int sizeX, int sizeY, int val);

void print_2D_Table(int **pTable, int sizeX, int sizeY);

bool dealloc_2D_Table(int ***pTable, int sizeX, int sizeY);

#endif //INC_2DTABLEFUNCS_H
